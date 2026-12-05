// backend/src/envelope.js
// AES-256-GCM "secure envelope" helpers for Mode 5.
// Produces: base64(iv | ciphertext | tag)
// AAD binds the ciphertext to session + protocol context, so tampering fails.

//=============NEW=================================

import crypto from "crypto";

const IV_LEN = 12;   // recommended for GCM
const TAG_LEN = 16;  // default tag size for Node GCM

export function seal(payloadObj, key, aad) {
  // payloadObj -> JSON bytes
  const plaintext = Buffer.from(JSON.stringify(payloadObj), "utf8");

  const iv = crypto.randomBytes(IV_LEN);
  const cipher = crypto.createCipheriv("aes-256-gcm", key, iv);

  // Bind context (sessionId + "IFFv1" + "mode5") so attackers can't swap blobs
  if (aad) cipher.setAAD(Buffer.from(String(aad), "utf8"));

  const ciphertext = Buffer.concat([cipher.update(plaintext), cipher.final()]);
  const tag = cipher.getAuthTag(); // TAG_LEN bytes

  // Pack iv|ciphertext|tag into one buffer, then base64 it
  const out = Buffer.concat([iv, ciphertext, tag]);
  return out.toString("base64");
}

export function open(envelopeString, key, aad) {
  // Decode base64 -> bytes
  const data = Buffer.from(String(envelopeString), "base64");

  // Must be at least IV + TAG
  if (data.length < IV_LEN + TAG_LEN) {
    throw new Error("invalid_secure_payload");
  }

  const iv = data.subarray(0, IV_LEN);
  const tag = data.subarray(data.length - TAG_LEN);
  const ciphertext = data.subarray(IV_LEN, data.length - TAG_LEN);

  const decipher = crypto.createDecipheriv("aes-256-gcm", key, iv);
  if (aad) decipher.setAAD(Buffer.from(String(aad), "utf8"));
  decipher.setAuthTag(tag);

  let plaintext;
  try {
    plaintext = Buffer.concat([decipher.update(ciphertext), decipher.final()]);
  } catch {
    // Auth failed (tampered, wrong key, wrong AAD, etc.)
    throw new Error("invalid_secure_payload");
  }

  // JSON parse payload
  try {
    return JSON.parse(plaintext.toString("utf8"));
  } catch {
    throw new Error("invalid_secure_payload");
  }
}