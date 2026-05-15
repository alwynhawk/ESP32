// Animated favicon: blinking eye. Browsers don't animate GIF favicons reliably,
// so swap the <link> href on a timer. Reads its base path from the initial href.
(function () {
  const link = document.getElementById('fav');
  if (!link) return;
  const base = link.href.replace(/[^/]+$/, '');
  const seq = [
    { f: 'favicon-open.png',   d: 2200 },
    { f: 'favicon-half.png',   d: 80   },
    { f: 'favicon-closed.png', d: 110  },
    { f: 'favicon-half.png',   d: 80   }
  ];
  let i = 0;
  function tick() {
    link.href = base + seq[i].f + '?t=' + Date.now();
    setTimeout(tick, seq[i].d);
    i = (i + 1) % seq.length;
  }
  tick();
})();
