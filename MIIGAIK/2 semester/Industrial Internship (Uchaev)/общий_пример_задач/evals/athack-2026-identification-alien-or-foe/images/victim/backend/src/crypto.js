// backend/src/crypto.js
// Implements f_K(x) using HMAC-SHA-256.
// Key lives ONLY on the server (env var).
//
// Output is base64url 

import crypto from "crypto";

// ---- base64url helpers ----
function toBase64Url(buf) {
  // Standard base64 -> base64url: replace +/ with -_ and strip =
  return buf
    .toString("base64")
    .replace(/\+/g, "-")
    .replace(/\//g, "_")
    .replace(/=+$/g, "");
}

function fromBase64Url(s) {
  // Not strictly needed for this challenge, but included for completeness.
  const padded = s.replace(/-/g, "+").replace(/_/g, "/")
    + "===".slice((s.length + 3) % 4);
  return Buffer.from(padded, "base64");
}

// ---- constant-time compare (important) ----
export function safeEqual(a, b) {
  // Prevents timing attacks on comparisons.
  // Probably overkill for CTF, but good practice.
  const ba = Buffer.from(String(a));
  const bb = Buffer.from(String(b));
  if (ba.length !== bb.length) return false;
  return crypto.timingSafeEqual(ba, bb);
}

// ---- key loading ----
function loadA2Key() {
  const raw = process.env.A2_HMAC_KEY;

  // testing 
  if (!raw || raw.trim().length < 32) {
    // 32 chars is a min
    throw new Error(
      "Missing/weak A2_HMAC_KEY env var. Set a strong random key (>= 32 chars)."
    );
  }

  // Treat the key as raw text bytes.
  // (Alternative: allow hex/base64 keys. Keep it simple for now.)
  return Buffer.from(raw, "utf8");
}

const A2_KEY = loadA2Key();

// ---- the only crypto exposed ----
export function fK(input) {
  // input is the "challenge" string
  const h = crypto.createHmac("sha256", A2_KEY);
  h.update(input, "utf8");
  const digest = h.digest(); // Buffer
  return toBase64Url(digest); // string
}
