// frontend/ui.js
// Pure UI helpers for terminal rendering.
// No game logic. No crypto. No state.

function el(tag, className, text) {
  const n = document.createElement(tag);
  if (className) n.className = className;
  if (text != null) n.textContent = text;
  return n;
}

function scrollToBottom(logEl) {
  logEl.scrollTop = logEl.scrollHeight;
}

function clearLog(logEl) {
  logEl.innerHTML = "";
}

function printLine(logEl, { type = "base", text = "", value = null }) {
  const p = el("p", "logline");

  if (type === "muted") p.classList.add("logline--muted");
  if (type === "danger") p.classList.add("logline--danger");
  if (type === "ok") p.classList.add("logline--ok");

  if (text) {
    p.appendChild(document.createTextNode(text));
  }

  if (value != null) {
    const span = el("span", "value mono", value);
    p.appendChild(span);
  }

  logEl.appendChild(p);
  scrollToBottom(logEl);
}

function printWithOptions(logEl, { text, options }) {
  const p = el("p", "logline");
  p.appendChild(document.createTextNode(text));

  options.forEach((opt) => {
    const optEl = el("span", "option", `[${opt.label}]`);
    if (opt.danger) optEl.classList.add("option--danger");

    // Terminal-style: option is clickable once
    optEl.addEventListener("click", opt.onClick, { once: true });

    p.appendChild(optEl);
  });

  logEl.appendChild(p);
  scrollToBottom(logEl);
}

export const ui = {
  clearLog,
  printRadar: (logEl, payload) => printLine(logEl, payload),
  printOps: (logEl, payload) => printLine(logEl, payload),
  printOpsWithOptions: (logEl, payload) => printWithOptions(logEl, payload),
};