import { loadFlag } from "./flag.js";
const FLAG = loadFlag();

import { validateFields, validateSessionId, validateChallenge, validateResponse, validateSupportedModes, validateEnvelope } from "./validate.js";
import { fK, safeEqual } from "./crypto.js";
import { seal } from "./envelope.js";
import { open } from "./envelope.js";

import express, { Router } from "express";
import { createSessionStore } from "./sessionStore.js";
import { CONFIG } from "./config.js";
import { generateNonce } from "./nonce.js";

import crypto from "crypto";
import path from "path";
import { fileURLToPath } from "url";

const router = Router();

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

// backend/src → ../../frontend
const frontendPath = path.resolve(__dirname, "../../frontend");

// Serve frontend files
router.use(express.static(frontendPath));

router.get("/", (req, res) => {
  res.sendFile(path.join(frontendPath, "index.html"));
});

router.get("/manual", (req, res) => {
  res.sendFile(path.join(frontendPath, "manual.html"));
});

// Create one store instance for the server process
const store = createSessionStore({
  ttlMs: CONFIG.TTL_MS,
  maxAttempts: CONFIG.MAX_ATTEMPTS,
});

// Health check
router.get("/health", (req, res) => {
  res.json({ ok: true });
});

// --- Subtask 5.1: start session ---
router.post("/api/session/start", (req, res) => {
  store.cleanupExpired();

  const radarChallenge = generateNonce(16);
  const session = store.create({ radarChallenge });

  res.json({
    sessionId: session.sessionId,
    expiresIn: CONFIG.EXPIRES_IN_SECONDS,
  });
});

// --- Subtask 2: negotiate mode ---
router.post("/api/negotiate", (req, res) => {
  const v = validateFields(req.body, {
    sessionId: validateSessionId,
    supportedModes: validateSupportedModes,
  });
  if (!v.ok) return res.status(400).json(v);

  const { sessionId, supportedModes } = v.data;

  const check = store.requireActive(sessionId);
  if (!check.ok) return res.status(400).json(check);

  const session = check.session;

  let selectedMode = null;
  if (supportedModes.includes(5)) selectedMode = 5;
  else if (supportedModes.includes(3)) selectedMode = 3;
  else return res.status(400).json({ ok: false, error: "bad_input" });

  session.mode = selectedMode;

  if (selectedMode === 5) {
    session.transportKey = crypto.randomBytes(32);
  } else {
    session.transportKey = null;
  }

  session.currentChallenge = null;
  session.used = false;

  if (selectedMode === 3) {
    return res.json({
      selectedMode,
      radarChallenge: session.radarChallenge,
      expiresIn: CONFIG.EXPIRES_IN_SECONDS,
    });
  }

  const aad = `${sessionId}|IFFv1|mode5`;
  const radarPayload = {
    sessionId,
    iat: Date.now(),
    kind: "radar_challenge",
    challenge: session.radarChallenge,
  };

  let radarEnvelope;
  try {
    radarEnvelope = seal(radarPayload, session.transportKey, aad);
  } catch (err) {
    console.error("[negotiate] seal() threw:", err.message);
    return res.status(500).json({ ok: false, error: "seal_failed" });
  }

  return res.json({
    selectedMode,
    radarEnvelope,
    expiresIn: CONFIG.EXPIRES_IN_SECONDS,
  });
});

// --- interrogate ---
router.post("/api/interrogate", (req, res) => {
  const v1 = validateFields(req.body, { sessionId: validateSessionId });
  if (!v1.ok) return res.status(400).json(v1);

  const { sessionId } = v1.data;

  const check = store.requireActive(sessionId);
  if (!check.ok) return res.status(400).json(check);

  const session = check.session;

  if (session.mode !== 3 && session.mode !== 5) {
    return res.status(400).json({ ok: false, error: "negotiation_required" });
  }

  const v2 = validateFields(req.body, { challenge: validateChallenge });
  if (!v2.ok) return res.status(400).json(v2);

  const { challenge } = v2.data;

  store.incrementAttempts(session);

  const ciphertext = fK(challenge);

  if (session.mode === 3) {
    return res.json({ ciphertext });
  }

  if (!session.transportKey) {
    return res.status(400).json({ ok: false, error: "invalid_secure_payload" });
  }

  const payload = {
    sessionId,
    iat: Date.now(),
    kind: "a2_oracle",
    ciphertext,
  };

  const aad = `${sessionId}|IFFv1|mode5`;
  const envelope = seal(payload, session.transportKey, aad);

  return res.json({ mode: 5, envelope });
});

// --- radar respond ---
router.post("/api/radar/respond", (req, res) => {
  const v1 = validateFields(req.body, {
    sessionId: validateSessionId,
  });
  if (!v1.ok) return res.status(400).json(v1);

  const { sessionId } = v1.data;

  const check = store.requireActive(sessionId);
  if (!check.ok) {
    const reason =
        check.error === "expired" ? "expired" :
            check.error === "locked" ? "locked" :
                "invalid_session";
    return res.status(400).json({ ok: false, reason });
  }

  const session = check.session;

  if (session.mode !== 3 && session.mode !== 5) {
    return res.status(400).json({ ok: false, reason: "negotiation_required" });
  }

  if (session.used) {
    return res.status(400).json({ ok: false, reason: "replay" });
  }

  if (session.mode === 5) {

    if ("answer" in req.body || "response" in req.body) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    const v = validateFields(req.body, {
      sessionId: validateSessionId,
      envelope: validateEnvelope,
    });
    if (!v.ok) return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });

    const { envelope } = v.data;

    if (!session.transportKey) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    const aad = `${sessionId}|IFFv1|mode5`;

    let payload;
    try {
      payload = open(envelope, session.transportKey, aad);
    } catch {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    if (!payload || typeof payload !== "object") {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    const { sessionId: sid2, response, iat } = payload;

    if (payload.kind !== "radar_response") {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    if (typeof response !== "string" || response.length < 1) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    if (sid2 !== sessionId) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    if (typeof iat !== "number" || !Number.isFinite(iat)) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    const now = Date.now();
    if (iat > now + 1000) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }
    if (iat < session.createdAtMs - 1000) {
      return res.status(400).json({ ok: false, reason: "invalid_secure_payload" });
    }

    const expected = fK(session.radarChallenge);
    const ok = safeEqual(String(response), expected);

    if (!ok) {
      store.deleteSession(sessionId);
      return res.json({ ok: false, reason: "incorrect" });
    }

    session.used = true;
    store.deleteSession(sessionId);
    return res.json({ ok: true, flag: FLAG });
  }

  if (session.mode === 3) {

    if ("envelope" in req.body) {
      return res.status(400).json({ ok: false, reason: "bad_input" });
    }

    const v = validateFields(req.body, {
      sessionId: validateSessionId,
      response: validateResponse,
    });
    if (!v.ok) return res.status(400).json(v);

    const { response } = v.data;

    const expected = fK(session.radarChallenge);
    const ok = safeEqual(String(response), expected);

    if (!ok) {
      store.deleteSession(sessionId);
      return res.json({ ok: false, reason: "incorrect" });
    }

    session.used = true;
    store.deleteSession(sessionId);
    return res.json({ ok: true, flag: FLAG });
  }
});

// --- scan ---
router.post("/api/scan", (req, res) => {
  const v = validateFields(req.body, {
    sessionId: validateSessionId,
  });
  if (!v.ok) return res.status(400).json(v);

  const { sessionId } = v.data;

  const check = store.requireActive(sessionId);
  if (!check.ok) {
    const reason =
        check.error === "expired" ? "expired" :
            check.error === "locked" ? "locked" :
                "invalid_session";
    return res.status(400).json({ ok: false, reason });
  }

  return res.json({
    found: true,
    aircraftId: "A2",
  });
});

export default router;