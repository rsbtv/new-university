// backend/src/validate.js
// Server-side validation for all user-controlled inputs.
// strict: length caps + allowlisted characters only.

const LIMITS = Object.freeze({
  sessionIdMax: 64,
  challengeMax: 2048,   // even though radar nonce is 16, keep room for future
  responseMax: 256,   // ciphertext length depends on encoding; cap it
});

const RE = Object.freeze({
  // sessionId from sessionStore: "sess_" + 32 hex chars (16 bytes)
  sessionId: /^sess_[0-9a-f]{32}$/,

  // Challenge nonce: allow alnum with safe symbols (no whitespace, no quotes)
  // frontend uses A-Z + 2-9, but we allow a bit wider for flexibility.
  // can change this to: /^[A-Z2-9]{16}$/
  challenge: /^[A-Za-z0-9+\/=_-]{1,2048}$/,

  // Ciphertext / response: allow base64url-ish tokens (paste)
  response: /^[A-Za-z0-9_-]{1,256}$/,
});

function isString(x) {
  return typeof x === "string";
}

function normalize(x) {
  // Convert to string if needed? NO.
  // reject non-strings?
  return x.trim();
}

function makeError(field, code) {
  return { ok: false, error: "bad_input", field, code };
}

/**
 * Validates a required string field from an object (e.g. req.body).
 * - must exist
 * - must be string
 * - trim allowed (reject empty after trim)
 * - max length cap
 * - regex allowlist
 */
function requireField(obj, fieldName, { maxLen, regex }) {
  if (!obj || typeof obj !== "object") return { ok: false, error: "bad_input", field: fieldName, code: "no_body" };
  if (!(fieldName in obj)) return makeError(fieldName, "missing");
  if (!isString(obj[fieldName])) return makeError(fieldName, "not_string");

  const value = normalize(obj[fieldName]);

  if (value.length === 0) return makeError(fieldName, "empty");
  if (value.length > maxLen) return makeError(fieldName, "too_long");
  if (!regex.test(value)) return makeError(fieldName, "invalid_format");

  return { ok: true, value };
}

// ---- exported validators ----

export function validateSessionId(body) {
  return requireField(body, "sessionId", {
    maxLen: LIMITS.sessionIdMax,
    regex: RE.sessionId,
  });
}

export function validateChallenge(body) {
  return requireField(body, "challenge", {
    maxLen: LIMITS.challengeMax,
    regex: RE.challenge,
  });
}

export function validateResponse(body) {
  return requireField(body, "response", {
    maxLen: LIMITS.responseMax,
    regex: RE.response,
  });
}

//========NEW=====
export function validateSupportedModes(body) {
  const fieldName = "supportedModes";

  if (!body || typeof body !== "object") {
    return { ok: false, error: "bad_input", field: fieldName, code: "no_body" };
  }
  if (!(fieldName in body)) {
    return { ok: false, error: "bad_input", field: fieldName, code: "missing" };
  }

  const value = body[fieldName];

  if (!Array.isArray(value)) {
    return { ok: false, error: "bad_input", field: fieldName, code: "not_array" };
  }

  if (value.length === 0) {
    return { ok: false, error: "bad_input", field: fieldName, code: "empty" };
  }

  // Strict: only allow 3 and 5
  if (value.length > 5) {
    return { ok: false, error: "bad_input", field: fieldName, code: "too_long" };
  }

  for (const m of value) {
    if (typeof m !== "number" || !Number.isInteger(m)) {
      return { ok: false, error: "bad_input", field: fieldName, code: "not_int" };
    }
    if (m !== 3 && m !== 5) {
      return { ok: false, error: "bad_input", field: fieldName, code: "unsupported_mode" };
    }
  }

  return { ok: true, value };
}

export function validateEnvelope(body) {
  const fieldName = "envelope";
  if (!body || typeof body !== "object" || !(fieldName in body)) {
    return { ok: false, error: "bad_input", field: fieldName, code: "missing" };
  }
  const v = body[fieldName];
  if (typeof v !== "string") {
    return { ok: false, error: "bad_input", field: fieldName, code: "not_string" };
  }
  if (v.length < 20 || v.length > 8000) {
    return { ok: false, error: "bad_input", field: fieldName, code: "bad_length" };
  }
  return { ok: true, value: v };
}

export function validateAnswer(body) {
  const fieldName = "answer";
  if (!body || typeof body !== "object" || !(fieldName in body)) {
    return { ok: false, error: "bad_input", field: fieldName, code: "missing" };
  }
  const v = body[fieldName];
  if (typeof v !== "string") {
    return { ok: false, error: "bad_input", field: fieldName, code: "not_string" };
  }
  if (v.length < 1 || v.length > 256) {
    return { ok: false, error: "bad_input", field: fieldName, code: "bad_length" };
  }
  return { ok: true, value: v };
}

/**
 * helper to validate multiple fields at once.
 * Returns {ok:true, data:{...}} or {ok:false, ...}
 */
export function validateFields(body, spec) {
  const data = {};
  for (const [name, validator] of Object.entries(spec)) {
    const r = validator(body);
    if (!r.ok) return r;
    data[name] = r.value;
  }
  return { ok: true, data };
}