// Minimal wiring + states for frontend.

import { ui } from "./ui.js";
import { api } from "./api.js";


// -----------------------------
// DOM refs
// -----------------------------
const overlayStart = document.getElementById("overlay");
const overlayFail = document.getElementById("overlayFail");
const btnPlay = document.getElementById("btnPlay");
const btnReplay = document.getElementById("btnReplay");
const failReasonEl = document.getElementById("failReason");

const timerEl = document.getElementById("timer");

const logRadar = document.getElementById("logRadar");
const logOps = document.getElementById("logOps");

const radarInput = document.getElementById("radarInput");
const btnRadarSend = document.getElementById("btnRadarSend");

const btnScan = document.getElementById("btnScan");
const btnManual = document.getElementById("btnManual");

const opsStatus = document.getElementById("opsStatus");

// Interrogation UI (hidden until INTERROGATE is clicked)
const opsInterrogateUI = document.getElementById("opsInterrogateUI");
const a2ChallengeInput = document.getElementById("a2ChallengeInput");
const btnA2Send = document.getElementById("btnA2Send");
const btnA2Generate = document.getElementById("btnA2Generate");

// -----------------------------
// State
// -----------------------------
const STATE = {
  idle: "idle",
  active: "active",
  failed: "failed",
  won: "won",
};

let game = {
  state: STATE.idle,
  sessionId: null,
  radarChallenge: null, 
  mode: null,
  a2GeneratedChallenge: null,
  secondsLeft: 45,
  timerHandle: null,

  // UI flow flags
  scanDisplayed: false,
  interrogateUnlocked: false,
};

// -----------------------------
// Helpers
// -----------------------------
function setOpsStatus(text) {
  opsStatus.textContent = text;
}

function showStartOverlay(show) {
  overlayStart.classList.toggle("overlay--show", show);
}

function showFailOverlay(show, reason = "Signal lost.") {
  overlayFail.classList.toggle("overlay--show", show);
  if (reason) failReasonEl.textContent = reason;
}

function clearSessionUI() {
  ui.clearLog(logRadar);
  ui.clearLog(logOps);

  // Reset visible UI pieces
  timerEl.textContent = "45";
  radarInput.value = "";
  a2ChallengeInput.value = "";
  a2ChallengeInput.dataset.generated = "";
  a2ChallengeInput.placeholder = "interrogation challenge here…";
  setOpsStatus("IDLE");

  // Critical: interrogation UI starts hidden every session
  opsInterrogateUI.classList.add("hidden");
}

function stopTimer() {
  if (game.timerHandle) {
    clearInterval(game.timerHandle);
    game.timerHandle = null;
  }
}

function startTimer() {
  stopTimer();
  game.secondsLeft = 45;
  timerEl.textContent = String(game.secondsLeft);

  game.timerHandle = setInterval(() => {
    if (game.state !== STATE.active) return;

    game.secondsLeft -= 1;
    timerEl.textContent = String(game.secondsLeft);

    if (game.secondsLeft <= 0) {
      fail("Timeout: Radar did not receive a valid response.");
    }
  }, 1000);
}

function fail(reason) {
  if (game.state !== STATE.active) return;

  game.state = STATE.failed;
  stopTimer();

  ui.printRadar(logRadar, { type: "danger", text: `MISSION FAILED: ${reason}` });
  showFailOverlay(true, reason);
}

function win() {
  if (game.state !== STATE.active) return;

  game.state = STATE.won;
  stopTimer();

  ui.printRadar(logRadar, { type: "ok", text: "AUTHENTICATION SUCCESS. FRIEND CONFIRMED." });
  // Success overlay can be added later; for now we’ll just freeze state.
  // You can add overlaySuccess similarly to overlayFail when you want.
}

function sanitizeUserText(s) {
  // Prevent people from dumping huge stuff / weird control chars into your logs.
  // Backend will validate too; this is just a UI safety layer.
  const trimmed = (s ?? "").toString().trim();
  const capped = trimmed.slice(0, 8000);
  // Remove newlines to keep log lines clean
  return capped.replace(/[\r\n\t]/g, " ");
}

// -----------------------------
// Game start / reset
// -----------------------------
async function startNewSession() {
  // Reset state
  stopTimer();
  game = {
    state: STATE.active,
    sessionId: null,
    radarChallenge: null,
    mode: null,
    a2GeneratedChallenge: null, 
    secondsLeft: 45,
    timerHandle: null,
    scanDisplayed: false,
    interrogateUnlocked: false,
  };

  clearSessionUI();
  showFailOverlay(false);

  //Start session via API (mock for now)
  const session = await api.startSession();
  game.sessionId = session.sessionId;

  // negotiate — once player has downgraded to mode 3, stay there permanently
  const DOWNGRADE_KEY = "iff_downgraded";
  const alreadyDowngraded = localStorage.getItem(DOWNGRADE_KEY) === "1";
  const modesOffered = alreadyDowngraded ? [3] : [5, 3];
  const neg = await api.negotiate(game.sessionId, modesOffered);

  if (!neg.selectedMode) {
    ui.printRadar(logRadar, { type: "danger", text: "ERROR: Negotiate failed — " + (neg.error ?? "no response") });
    fail("Server error during negotiation.");
    return;
  }

  game.mode = neg.selectedMode;

  // If server confirmed mode 3, lock it in for all future sessions
  if (game.mode === 3) {
    localStorage.setItem(DOWNGRADE_KEY, "1");
  }

  ui.printOps(logOps, { type: "muted", text: "Negotiation complete." });

  // Mode 3: plaintext challenge. Mode 5: encrypted blob.
  game.radarChallenge = (game.mode === 5) ? neg.radarEnvelope : neg.radarChallenge;

  if (!game.radarChallenge) {
    ui.printRadar(logRadar, { type: "danger", text: "ERROR: No challenge received." });
    fail("Server error: challenge missing.");
    return;
  }

  ui.printRadar(logRadar, {
    type: "base",
    text: "Identify yourself: ",
    value: game.radarChallenge,
  });

  startTimer();
  ui.printOps(logOps, { type: "muted", text: "Ops terminal online. Awaiting command." });
  setOpsStatus("READY");
}

 
// -----------------------------
// Event wiring
// -----------------------------
btnPlay.addEventListener("click", async () => {
  showStartOverlay(false);
  await startNewSession();
});

btnReplay.addEventListener("click", async () => {
  showFailOverlay(false);
  await startNewSession();
});

btnManual.addEventListener("click", () => {
  // Separate manual page
  window.open("manual.html", "_blank", "noopener,noreferrer");
});

btnRadarSend.addEventListener("click", onRadarSend);
radarInput.addEventListener("keydown", (e) => {
  if (e.key === "Enter") onRadarSend();
});

async function onRadarSend() {
  if (game.state !== STATE.active) return;

  const response = sanitizeUserText(radarInput.value);
  if (!response) {
    ui.printRadar(logRadar, { type: "muted", text: "No response entered." });
    return;
  }

  ui.printRadar(logRadar, { type: "muted", text: "Transmitting response to radar..." });

 const payload = (game.mode === 5) ? { envelope: response } : { response };
 const res = await api.radarRespond(game.sessionId, payload);

if (res.ok) {
  // print flag 
  if (res.flag) {
    ui.printRadar(logRadar, { type: "ok", text: "FLAG: ", value: res.flag });
  }
  win();
} else {
  fail("Incorrect response submitted to radar.");
}

}

btnScan.addEventListener("click", onScan);

async function onScan() {
  if (game.state !== STATE.active) return;

  setOpsStatus("SCANNING");
  ui.printOps(logOps, { type: "base", text: "Scanning for nearby aircraft..." });

  // Simulate small delay (500–800ms)
  await sleep(randInt(500, 800));

  const scan = await api.scan(game.sessionId);

  if (!scan.found) {
    ui.printOps(logOps, { type: "muted", text: "No aircraft detected." });
    setOpsStatus("READY");
    return;
  }

  // Print ONE line with inline options [INTERROGATE] [IGNORE]
  // These must be in the log line.
  ui.printOpsWithOptions(logOps, {
    text: "Aircraft A₂ found",
    options: [
      { label: "INTERROGATE", onClick: onInterrogateClick },
      { label: "IGNORE", onClick: onIgnoreClick, danger: true },
    ],
  });

  setOpsStatus("READY");
}

function onIgnoreClick() {
  if (game.state !== STATE.active) return;
  ui.printOps(logOps, { type: "muted", text: "Ignoring aircraft A₂." });
  setOpsStatus("READY");
  // No interrogation UI appears.
}

function onInterrogateClick() {
  if (game.state !== STATE.active) return;

  ui.printOps(logOps, { type: "base", text: "Opening interrogation channel to aircraft A₂..." });

  // Reveal interrogation UI 
  opsInterrogateUI.classList.remove("hidden");
  game.interrogateUnlocked = true;
  setOpsStatus("INTERROGATION");
}

// Generate decoy challenge (only after interrogate is unlocked)
// Generate challenge (only after interrogate is unlocked)
btnA2Generate.addEventListener("click", () => {
  if (game.state !== STATE.active) return;
  if (!game.interrogateUnlocked) return;

  const random = api.generateRandomChallenge();
  game.a2GeneratedChallenge = random;

  if (game.mode === 5) {
    // Mode 5: hide the plaintext, just show a placeholder
    a2ChallengeInput.value = "";
    a2ChallengeInput.dataset.generated = "true";
    a2ChallengeInput.placeholder = "Challenge ready — click SEND";
  } else {
    // Mode 3: show the plaintext so the player can see and use it
    a2ChallengeInput.value = random;
    a2ChallengeInput.dataset.generated = "false";
  }

  ui.printOps(logOps, { type: "muted", text: "Challenge generated." });
});

// Send to A2
btnA2Send.addEventListener("click", onA2Send);
a2ChallengeInput.addEventListener("keydown", (e) => {
  if (e.key === "Enter") onA2Send();
});

async function onA2Send() {
  if (game.state !== STATE.active) return;
  if (!game.interrogateUnlocked) return;

  const typed = sanitizeUserText(a2ChallengeInput.value);
  const isGenerated = a2ChallengeInput.dataset.generated === "true";

  // Decide what challenge to send
  let challengeToSend = null;

  if (isGenerated && game.a2GeneratedChallenge) {
    // Mode 5: generated challenge was hidden, use stored value
    challengeToSend = game.a2GeneratedChallenge;
  } else if (typed) {
    // Mode 3: player can see and edit the value directly
    challengeToSend = typed;
  }

  if (!challengeToSend) {
    ui.printOps(logOps, { type: "muted", text: "No challenge entered." });
    return;
  }

  // Mode 5 hides the generated challenge in the log; mode 3 shows it plainly
  const displayChallenge = (game.mode === 5 && isGenerated)
    ? "[generated challenge]"
    : challengeToSend;

  // Reset generated state after sending
  a2ChallengeInput.dataset.generated = "";
  a2ChallengeInput.placeholder = "interrogation challenge here…";

  ui.printOps(logOps, { type: "base", text: "Sending challenge to A₂: ", value: displayChallenge });
  ui.printOps(logOps, { type: "muted", text: "Awaiting A₂ response..." });

  await sleep(randInt(450, 750));

  const res = await api.interrogate(game.sessionId, challengeToSend);

  // Mode 3 returns { ciphertext }, Mode 5 returns { mode: 5, envelope }
  if (res.ciphertext) {
    ui.printOps(logOps, { type: "base", text: "A₂ response: ", value: res.ciphertext });
  } else if (res.envelope) {
    ui.printOps(logOps, { type: "base", text: "A₂ response: ", value: res.envelope });
  } else {
    ui.printOps(logOps, { type: "muted", text: "A₂ returned an unreadable payload." });
  }

  setOpsStatus("INTERROGATION");
}

// -----------------------------
// utilities
// -----------------------------
function sleep(ms) {
  return new Promise((r) => setTimeout(r, ms));
}
function randInt(min, max) {
  return Math.floor(Math.random() * (max - min + 1)) + min;
}


// On initial load, show mission start overlay (already visible via CSS class)
showStartOverlay(true);
showFailOverlay(false);