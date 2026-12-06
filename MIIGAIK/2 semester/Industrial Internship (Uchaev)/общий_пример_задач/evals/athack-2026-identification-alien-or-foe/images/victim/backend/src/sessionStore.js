// backend/src/sessionStore.js
// In-memory session store (per-process).
// Stores ONLY per-session state: radar challenge, expiry, attempts.


import crypto from "crypto";

const DEFAULT_TTL_MS = 45_000;
const MAX_ATTEMPTS_DEFAULT = 8;

// cap total sessions. can remove later
const MAX_SESSIONS = 5_000;

export function createSessionStore(options = {}) {
  const ttlMs = options.ttlMs ?? DEFAULT_TTL_MS;
  const maxAttempts = options.maxAttempts ?? MAX_ATTEMPTS_DEFAULT;

  const sessions = new Map(); // sessionId -> sessionObject

  function now() {
    return Date.now();
  }

  function makeSessionId() {
    // 128-bit random id, 
    // must be unguessable????
    return "sess_" + crypto.randomBytes(16).toString("hex");
  }

  function cleanupExpired() {
    // Cheap cleanup
    const t = now();
    for (const [id, s] of sessions.entries()) {
      if (s.expiresAtMs <= t) sessions.delete(id);
    }
  }

  function ensureCapacity() {
    if (sessions.size < MAX_SESSIONS) return;

    // If we hit the cap, delete expired first, then oldest.
    cleanupExpired();
    if (sessions.size < MAX_SESSIONS) return;

    // Remove oldest sessions (simple approach).
    // prevents memory blowups... can remove?
    const arr = Array.from(sessions.entries());
    arr.sort((a, b) => a[1].createdAtMs - b[1].createdAtMs);
    const toRemove = sessions.size - MAX_SESSIONS + 1;
    for (let i = 0; i < toRemove; i++) sessions.delete(arr[i][0]);
  }

  function create({ radarChallenge }) {
    ensureCapacity();

    const sessionId = makeSessionId();
    const createdAtMs = now();
    const expiresAtMs = createdAtMs + ttlMs;

    const session = {
      sessionId,
      radarChallenge,      // the nonce N
      createdAtMs,
      expiresAtMs,
      attempts: 0,
      maxAttempts,

       // ===== NEW: Mode negotiation + Mode 5 state =====
      mode: null,              // not negotiated yet; set by /api/negotiate to 5 or 3
      transportKey: null,      // Buffer(32) only if mode=5; never sent to client
      currentChallenge: null,  // set by /api/interrogate (fresh)
      used: false              // anti-replay flag; set true after a valid respond
    };

    sessions.set(sessionId, session);
    return session;
  }

  function get(sessionId) {
    return sessions.get(sessionId) ?? null;
  }

  function isExpired(session) {
    return session.expiresAtMs <= now();
  }

  function remainingMs(session) {
    return Math.max(0, session.expiresAtMs - now());
  }

  function incrementAttempts(session) {
    session.attempts += 1;
    return session.attempts;
  }

  function attemptsExceeded(session) {
    return false; // no attempt limit
  }

  function deleteSession(sessionId) {
    sessions.delete(sessionId);
  }

 
  // centralizes all checks (exists, expired, attempts).
  function requireActive(sessionId) {
    const session = get(sessionId);
    if (!session) return { ok: false, error: "invalid_session" };

    if (isExpired(session)) {
      deleteSession(sessionId);
      return { ok: false, error: "expired" };
    }

    if (attemptsExceeded(session)) {
      deleteSession(sessionId);
      return { ok: false, error: "locked" };
    }

    return { ok: true, session };
  }

  return {
    // lifecycle
    create,
    get,
    requireActive,
    deleteSession,

    // checks / counters
    isExpired,
    remainingMs,
    incrementAttempts,
    attemptsExceeded,

    // maintenance
    cleanupExpired,

    // constants (handy for routes)
    ttlMs,
    maxAttempts,
  };
}
