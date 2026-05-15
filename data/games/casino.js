// Shared chip bank for all casino games.
// Persists in localStorage so chips survive across games and reloads.
(function (global) {
  const KEY = 'casino_chips';
  const START = 500;

  function load() {
    const raw = localStorage.getItem(KEY);
    if (raw === null) { save(START); return START; }
    const n = parseInt(raw, 10);
    return Number.isFinite(n) ? n : START;
  }

  function save(n) { localStorage.setItem(KEY, String(Math.max(0, Math.floor(n)))); }

  function add(delta) { const n = load() + delta; save(n); return n; }

  function reset() { save(START); return START; }

  global.Casino = { load, save, add, reset, START };
})(window);
