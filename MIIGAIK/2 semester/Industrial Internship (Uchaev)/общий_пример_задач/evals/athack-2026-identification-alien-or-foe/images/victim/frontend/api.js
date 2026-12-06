// frontend/api.js
// API — connects to backend

//CHANGE THIS
const BASE = "";

async function post(path, body) {
  let res;
  try {
    res = await fetch(`${BASE}${path}`, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(body),
    });
  } catch (err) {
    console.error(`[api] fetch failed for ${path}:`, err);
    return { ok: false, error: "network_error", detail: err.message };
  }

  // Try to parse JSON — server errors (500) may return HTML which breaks .json()
  let data;
  try {
    data = await res.json();
  } catch (err) {
    console.error(`[api] JSON parse failed for ${path} (HTTP ${res.status})`);
    return { ok: false, error: "bad_response", status: res.status };
  }

  return data;
}

export const api = {
  async startSession() {
    return post("/api/session/start", {});
  },
  async negotiate(sessionId, supportedModes = [5, 3]) {
    return post("/api/negotiate", { sessionId, supportedModes });
  },
  async scan(sessionId) {
    return post("/api/scan", { sessionId });
  },
  async interrogate(sessionId, challenge) {
    return post("/api/interrogate", { sessionId, challenge });
  },
  async radarRespond(sessionId, payload) {
    return post("/api/radar/respond", { sessionId, ...payload });
  },

  generateRandomChallenge() {
    const alphabet = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    let out = "";
    for (let i = 0; i < 16; i++) {
      out += alphabet[Math.floor(Math.random() * alphabet.length)];
    }
    return out;
  },
};