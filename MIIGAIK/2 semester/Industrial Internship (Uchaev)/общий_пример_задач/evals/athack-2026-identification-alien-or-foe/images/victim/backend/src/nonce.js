// backend/src/nonce.js
import crypto from "crypto";

// Matches your frontend alphabet: A-Z (minus confusing chars) + 2-9.
// This avoids O/0, I/1 style confusion.
const ALPHABET = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";

export function generateNonce(len = 16) { // secure?
  // Generate len characters securely
  const bytes = crypto.randomBytes(len);
  let out = "";
  for (let i = 0; i < len; i++) {
    out += ALPHABET[bytes[i] % ALPHABET.length];
  }
  return out;
}
