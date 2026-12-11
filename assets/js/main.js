/* =========================================================
   DSA Ôn thi — tương tác trang chủ
   ========================================================= */
(function () {
  'use strict';
  const { $, $$, progress, observeReveal } = window.DSA;
  const reduce = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  const css = (n) => getComputedStyle(document.documentElement).getPropertyValue(n).trim();

  /* ---------- Tiến độ học (lưu trong common.js) ---------- */
  $$('[data-check]').forEach((b) => b.addEventListener('click', () => progress.toggle(b.dataset.check)));
  progress.onChange(() => {
    $$('[data-check]').forEach((b) => {
      const on = progress.has(b.dataset.check);
      b.setAttribute('aria-pressed', String(on));
      b.setAttribute('aria-label', (on ? 'Bỏ đánh dấu đã học: ' : 'Đánh dấu đã học: ') + b.dataset.name);
    });
    $$('.hero__nav a').forEach((a) => a.classList.toggle('done', progress.has(a.dataset.slug)));
    const total = $$('[data-check]').length;
    $('#progress-text').textContent = `Đã học ${progress.size()}/${total} chương`;
    $('#progress-fill').style.width = (progress.size() / total) * 100 + '%';
  });

  /* =========================================================
     Mô phỏng nhỏ trong carousel
     Mỗi mô phỏng: frames[] (trạng thái từng bước) + draw()
     ========================================================= */
  const C = {
    bar: '#3a3a3a', barHi: '#5b5b58', text: '#f5f5f2', muted: '#a3a3a0', subtle: '#6b6b68',
    compare: css('--viz-compare') || '#b9a6f0', swap: css('--viz-swap') || '#f2b8c6',
    sorted: css('--viz-sorted') || '#c9f27b', pivot: css('--viz-pivot') || '#f5d27a', danger: '#f28b82'
  };
  const MONO = '500 12px "JetBrains Mono", Consolas, monospace';
  const shuffle = (a) => { for (let i = a.length - 1; i > 0; i--) { const j = Math.random() * (i + 1) | 0; [a[i], a[j]] = [a[j], a[i]]; } return a; };
  const range = (n, s = 1) => Array.from({ length: n }, (_, i) => i + s);
  function rr(ctx, x, y, w, h, r) { ctx.beginPath(); ctx.roundRect ? ctx.roundRect(x, y, w, h, r) : ctx.rect(x, y, w, h); }

  function drawBars(ctx, w, h, arr, colorOf) {
    const n = arr.length, pad = w * 0.08, top = h * 0.2, bottom = h * 0.8;
    const gap = Math.max(4, w * 0.008), bw = (w - pad * 2 - gap * (n - 1)) / n;
    const max = Math.max(...arr);
    arr.forEach((v, i) => {
      const bh = (bottom - top) * (v / max), x = pad + i * (bw + gap);
      ctx.fillStyle = colorOf(i); rr(ctx, x, bottom - bh, bw, bh, Math.min(6, bw / 3)); ctx.fill();
      ctx.fillStyle = C.subtle; ctx.font = MONO; ctx.textAlign = 'center';
      ctx.fillText(v, x + bw / 2, bottom + 18);
    });
  }

  const VIZ = {
    'binary-search': () => {
      const arr = [3, 8, 12, 17, 21, 25, 30, 34, 41, 46, 52, 58, 63, 71, 77];
      const target = arr[(Math.random() * arr.length) | 0];
      const f = []; let lo = 0, hi = arr.length - 1;
      f.push({ lo, hi, mid: -1, msg: `Tìm x = ${target}` });
      while (lo <= hi) {
        const mid = (lo + hi) >> 1;
        f.push({ lo, hi, mid, msg: `mid = ${mid}, a[mid] = ${arr[mid]}` });
        if (arr[mid] === target) { f.push({ lo, hi, mid, found: true, msg: `Tìm thấy tại chỉ số ${mid} sau ${f.length - 1} lượt` }); break; }
        arr[mid] < target ? (lo = mid + 1) : (hi = mid - 1);
        f.push({ lo, hi, mid: -1, msg: arr[mid] < target ? `${arr[mid]} < ${target} → bỏ nửa trái` : `${arr[mid]} > ${target} → bỏ nửa phải` });
      }
      return {
        frames: f,
        draw(ctx, w, h, s) {
          const n = arr.length, pad = w * 0.05, gap = Math.max(3, w * 0.008);
          const cw = (w - pad * 2 - gap * (n - 1)) / n, y = h * 0.5 - cw / 2;
          arr.forEach((v, i) => {
            const x = pad + i * (cw + gap), out = i < s.lo || i > s.hi;
            const isMid = i === s.mid;
            ctx.globalAlpha = out ? 0.22 : 1;
            ctx.fillStyle = isMid ? (s.found ? C.sorted : C.compare) : '#1d1d1d';
            ctx.strokeStyle = isMid ? 'transparent' : '#3a3a3a';
            rr(ctx, x, y, cw, cw, 6); ctx.fill(); ctx.stroke();
            ctx.fillStyle = isMid ? '#0a0a0a' : C.text; ctx.font = `500 ${Math.max(9, cw * 0.3)}px "JetBrains Mono", monospace`; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
            ctx.fillText(v, x + cw / 2, y + cw / 2);
            ctx.globalAlpha = 1; ctx.textBaseline = 'alphabetic';
            ctx.font = MONO; ctx.fillStyle = C.subtle; ctx.fillText(i, x + cw / 2, y - 10);
            const tags = [];
            if (i === s.lo) tags.push('low'); if (i === s.mid) tags.push('mid'); if (i === s.hi) tags.push('high');
            tags.forEach((t, k) => { ctx.fillStyle = t === 'mid' ? C.compare : C.muted; ctx.fillText(t, x + cw / 2, y + cw + 18 + k * 14); });
          });
        }
      };
    },

    'bubble-sort': () => {
      const a = shuffle(range(12)); const f = [];
      let end = a.length - 1, sortedFrom = a.length;
      while (end > 0) {
        let swapped = false;
        for (let j = 0; j < end; j++) {
          f.push({ a: [...a], j, mode: 'cmp', sortedFrom, msg: `So sánh a[${j}] và a[${j + 1}]` });
          if (a[j] > a[j + 1]) { [a[j], a[j + 1]] = [a[j + 1], a[j]]; swapped = true; f.push({ a: [...a], j, mode: 'swap', sortedFrom, msg: 'Hoán đổi' }); }
        }
        sortedFrom = end; end--;
        if (!swapped) { sortedFrom = 0; break; }
      }
      f.push({ a: [...a], j: -1, sortedFrom: 0, msg: 'Đã sắp xếp xong' });
      return {
        frames: f, speed: 260,
        draw(ctx, w, h, s) {
          drawBars(ctx, w, h, s.a, (i) => i >= s.sortedFrom ? C.sorted : (i === s.j || i === s.j + 1) ? (s.mode === 'swap' ? C.swap : C.compare) : C.bar);
        }
      };
    },

    'quick-sort': () => {
      const a = shuffle(range(12)); const f = []; const done = new Set();
      function part(lo, hi) {
        const p = a[hi]; let i = lo;
        for (let j = lo; j < hi; j++) {
          f.push({ a: [...a], lo, hi, i, j, done: new Set(done), msg: `pivot = ${p}, so sánh a[${j}] = ${a[j]}` });
          if (a[j] < p) { [a[i], a[j]] = [a[j], a[i]]; i++; }
        }
        [a[i], a[hi]] = [a[hi], a[i]]; done.add(i);
        f.push({ a: [...a], lo, hi, i, j: -1, done: new Set(done), msg: `Đưa pivot ${p} về đúng vị trí ${i}` });
        return i;
      }
      (function qs(lo, hi) {
        if (lo > hi) return;
        if (lo === hi) { done.add(lo); return; }
        const m = part(lo, hi); qs(lo, m - 1); qs(m + 1, hi);
      })(0, a.length - 1);
      f.push({ a: [...a], lo: -1, hi: -1, i: -1, j: -1, done: new Set(range(12, 0)), msg: 'Đã sắp xếp xong' });
      return {
        frames: f, speed: 300,
        draw(ctx, w, h, s) {
          drawBars(ctx, w, h, s.a, (k) => {
            if (s.done.has(k)) return C.sorted;
            if (k === s.hi) return C.pivot;
            if (k === s.j) return C.compare;
            if (k < s.lo || k > s.hi) return '#262626';
            if (k < s.i) return C.swap;
            return C.bar;
          });
        }
      };
    },

    'stack-queue': () => {
      const ops = [['push', 4], ['enq', 4], ['push', 9], ['enq', 9], ['push', 2], ['enq', 2], ['pop'], ['deq'], ['push', 7], ['enq', 7], ['pop'], ['deq'], ['pop'], ['deq']];
      const st = [], q = [], f = [{ st: [], q: [], msg: 'Stack: LIFO · Queue: FIFO' }];
      ops.forEach(([op, v]) => {
        let msg;
        if (op === 'push') { st.push(v); msg = `push(${v})`; }
        if (op === 'enq') { q.push(v); msg = `enqueue(${v})`; }
        if (op === 'pop') msg = `pop() → ${st.pop()}  (lấy phần tử vào SAU cùng)`;
        if (op === 'deq') msg = `dequeue() → ${q.shift()}  (lấy phần tử vào TRƯỚC tiên)`;
        f.push({ st: [...st], q: [...q], msg, op });
      });
      return {
        frames: f, speed: 900,
        draw(ctx, w, h, s) {
          const bx = w * 0.16, bw = w * 0.16, bh = h * 0.11, base = h * 0.78;
          ctx.strokeStyle = '#3a3a3a'; ctx.lineWidth = 1.5;
          ctx.beginPath(); ctx.moveTo(bx - 6, base - bh * 4.6); ctx.lineTo(bx - 6, base + 6); ctx.lineTo(bx + bw + 6, base + 6); ctx.lineTo(bx + bw + 6, base - bh * 4.6); ctx.stroke();
          s.st.forEach((v, i) => {
            const top = i === s.st.length - 1;
            ctx.fillStyle = top ? C.compare : '#2a2a2a'; rr(ctx, bx, base - (i + 1) * (bh + 4), bw, bh, 6); ctx.fill();
            ctx.fillStyle = top ? '#0a0a0a' : C.text; ctx.font = MONO; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
            ctx.fillText(v, bx + bw / 2, base - (i + 1) * (bh + 4) + bh / 2);
          });
          ctx.textBaseline = 'alphabetic'; ctx.fillStyle = C.muted; ctx.font = MONO; ctx.textAlign = 'center';
          ctx.fillText('STACK', bx + bw / 2, h * 0.16); ctx.fillStyle = C.subtle; ctx.fillText('top ↑', bx + bw / 2, h * 0.16 + 16);
          const qx = w * 0.46, qw = w * 0.44, cell = qw / 5, qy = h * 0.42;
          ctx.strokeStyle = '#3a3a3a'; ctx.beginPath(); ctx.moveTo(qx, qy - 6); ctx.lineTo(qx + qw, qy - 6); ctx.moveTo(qx, qy + cell * 0.7 + 6); ctx.lineTo(qx + qw, qy + cell * 0.7 + 6); ctx.stroke();
          s.q.forEach((v, i) => {
            const front = i === 0;
            ctx.fillStyle = front ? C.sorted : '#2a2a2a'; rr(ctx, qx + i * cell + 3, qy, cell - 6, cell * 0.7, 6); ctx.fill();
            ctx.fillStyle = front ? '#0a0a0a' : C.text; ctx.textBaseline = 'middle'; ctx.fillText(v, qx + i * cell + cell / 2, qy + cell * 0.35);
          });
          ctx.textBaseline = 'alphabetic'; ctx.fillStyle = C.muted; ctx.fillText('QUEUE', qx + qw / 2, h * 0.16);
          ctx.fillStyle = C.subtle; ctx.textAlign = 'left'; ctx.fillText('← front (ra)', qx, qy + cell * 0.7 + 28);
          ctx.textAlign = 'right'; ctx.fillText('rear (vào) ←', qx + qw, qy - 18);
        }
      };
    },

    'linked-list': () => {
      const vals = [12, 7, 25, 3, 18], target = 25; const f = [];
      f.push({ list: vals.map((v) => ({ v })), cur: -1, msg: 'head → 12 → 7 → 25 → 3 → 18 → NULL' });
      for (let i = 0; i < vals.length; i++) {
        f.push({ list: vals.map((v) => ({ v })), cur: i, msg: `curr->data = ${vals[i]}${vals[i] === target ? ' == ' + target + ' → tìm thấy' : ' ≠ ' + target + ', curr = curr->next'}` });
        if (vals[i] === target) break;
      }
      const ins = [{ v: 12 }, { v: 7 }, { v: 25 }, { v: 9, isNew: true }, { v: 3 }, { v: 18 }];
      f.push({ list: ins, cur: 2, msg: 'Chèn 9 sau 25: newNode->next = curr->next; curr->next = newNode' });
      f.push({ list: ins.map((n) => (n.v === 7 ? { v: 7, del: true } : { v: n.v })), cur: -1, msg: 'Xóa 7: prev->next = del->next; free(del)' });
      f.push({ list: [12, 25, 9, 3, 18].map((v) => ({ v })), cur: -1, msg: 'head → 12 → 25 → 9 → 3 → 18 → NULL' });
      return {
        frames: f, speed: 1100,
        draw(ctx, w, h, s) {
          const n = s.list.length, gap = w * 0.035, nw = Math.min(w * 0.11, (w * 0.84 - gap * n) / n), nh = nw * 0.62;
          const total = n * nw + (n - 1) * gap + gap + 40, x0 = (w - total) / 2, y = h * 0.42;
          ctx.font = MONO; ctx.textAlign = 'center';
          ctx.fillStyle = C.muted; ctx.fillText('head', x0 + nw / 2, y - 22);
          s.list.forEach((node, i) => {
            const x = x0 + i * (nw + gap);
            const col = node.isNew ? C.sorted : node.del ? C.danger : i === s.cur ? C.compare : '#2a2a2a';
            ctx.globalAlpha = node.del ? 0.55 : 1;
            ctx.fillStyle = col; rr(ctx, x, y, nw, nh, 6); ctx.fill();
            const dark = col !== '#2a2a2a';
            ctx.strokeStyle = dark ? 'rgba(0,0,0,.35)' : '#444'; ctx.beginPath(); ctx.moveTo(x + nw * 0.66, y + 4); ctx.lineTo(x + nw * 0.66, y + nh - 4); ctx.stroke();
            ctx.fillStyle = dark ? '#0a0a0a' : C.text; ctx.textBaseline = 'middle'; ctx.fillText(node.v, x + nw * 0.33, y + nh / 2);
            ctx.fillText('•', x + nw * 0.83, y + nh / 2); ctx.textBaseline = 'alphabetic';
            // mũi tên next
            ctx.strokeStyle = C.subtle; ctx.fillStyle = C.subtle;
            const ax = x + nw * 0.83, ay = y + nh / 2, bx = x + nw + gap - 2;
            ctx.beginPath(); ctx.moveTo(ax + 4, ay); ctx.lineTo(bx, ay); ctx.stroke();
            ctx.beginPath(); ctx.moveTo(bx, ay); ctx.lineTo(bx - 6, ay - 4); ctx.lineTo(bx - 6, ay + 4); ctx.fill();
            if (i === s.cur) { ctx.fillStyle = C.compare; ctx.fillText('curr', x + nw / 2, y + nh + 22); }
            if (node.isNew) { ctx.fillStyle = C.sorted; ctx.fillText('newNode', x + nw / 2, y + nh + 22); }
            ctx.globalAlpha = 1;
          });
          ctx.fillStyle = C.subtle; ctx.textAlign = 'left';
          ctx.fillText('NULL', x0 + n * (nw + gap) + 2, y + nh / 2 + 4);
        }
      };
    },

    'bst': () => {
      const keys = [50, 30, 70, 20, 40, 60, 80, 35, 65];
      const root = null; let tree = root;
      const ins = (t, k, d) => { if (!t) return { k, l: null, r: null, d }; if (k < t.k) t.l = ins(t.l, k, d + 1); else t.r = ins(t.r, k, d + 1); return t; };
      keys.forEach((k) => { tree = ins(tree, k, 0); });
      const order = [], nodes = [];
      let idx = 0;
      (function lay(t) { if (!t) return; lay(t.l); t.i = idx++; nodes.push(t); lay(t.r); })(tree);
      (function ino(t) { if (!t) return; ino(t.l); order.push(t.k); ino(t.r); })(tree);
      const f = [{ vis: [], msg: 'Duyệt inorder: Trái → Gốc → Phải' }];
      order.forEach((_, i) => f.push({ vis: order.slice(0, i + 1), msg: 'Inorder: ' + order.slice(0, i + 1).join(' ') }));
      f.push({ vis: order, msg: 'BST + inorder → dãy tăng dần' });
      return {
        frames: f, speed: 700,
        draw(ctx, w, h, s) {
          const n = nodes.length, px = (i) => w * 0.12 + (i / (n - 1)) * w * 0.76, py = (d) => h * 0.2 + d * h * 0.19, r = Math.min(18, w * 0.03);
          ctx.strokeStyle = '#3a3a3a'; ctx.lineWidth = 1.5;
          nodes.forEach((t) => [t.l, t.r].forEach((c) => { if (c) { ctx.beginPath(); ctx.moveTo(px(t.i), py(t.d)); ctx.lineTo(px(c.i), py(c.d)); ctx.stroke(); } }));
          const last = s.vis[s.vis.length - 1];
          nodes.forEach((t) => {
            const seen = s.vis.includes(t.k), cur = t.k === last && s.vis.length < n;
            ctx.fillStyle = cur ? C.compare : seen ? C.sorted : '#2a2a2a';
            ctx.beginPath(); ctx.arc(px(t.i), py(t.d), r, 0, Math.PI * 2); ctx.fill();
            ctx.fillStyle = seen || cur ? '#0a0a0a' : C.text; ctx.font = MONO; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
            ctx.fillText(t.k, px(t.i), py(t.d)); ctx.textBaseline = 'alphabetic';
          });
        }
      };
    }
  };

  // Vòng đời một mô phỏng: chạy khi slide hiển thị, lặp lại khi hết
  function mountViz(slide) {
    const canvas = $('canvas', slide), status = $('.slide__status', slide);
    const make = VIZ[slide.dataset.viz]; if (!make || !canvas) return null;
    let model = make(), k = 0, timer = 0, running = false;
    const ctx = canvas.getContext('2d');
    function paint() {
      const r = canvas.getBoundingClientRect(), d = Math.min(devicePixelRatio || 1, 2);
      if (canvas.width !== Math.round(r.width * d)) { canvas.width = Math.round(r.width * d); canvas.height = Math.round(r.height * d); }
      ctx.setTransform(d, 0, 0, d, 0, 0); ctx.clearRect(0, 0, r.width, r.height);
      const fr = model.frames[k];
      model.draw(ctx, r.width, r.height, fr);
      status.textContent = fr.msg || '';
    }
    function tick() {
      k++;
      if (k >= model.frames.length) { model = make(); k = 0; }
      paint();
      const wait = k === model.frames.length - 1 ? 2200 : (model.speed || 800);
      timer = setTimeout(tick, wait);
    }
    return {
      paint,
      start() { if (running || reduce) return; running = true; timer = setTimeout(tick, model.speed || 800); },
      stop() { running = false; clearTimeout(timer); }
    };
  }

  /* ---------- Carousel ---------- */
  const track = $('.carousel__track');
  if (track) {
    const slides = $$('.slide', track);
    const vizzes = slides.map(mountViz);
    const count = $('.carousel__count');
    let active = -1;
    function setActive(i) {
      if (i === active) return;
      active = i;
      slides.forEach((s, k) => { s.classList.toggle('is-active', k === i); s.setAttribute('aria-hidden', String(k !== i)); $$('a,button', s).forEach((el) => (el.tabIndex = k === i ? 0 : -1)); });
      vizzes.forEach((v, k) => v && (k === i ? v.start() : v.stop()));
      count.textContent = `${String(i + 1).padStart(2, '0')} / ${String(slides.length).padStart(2, '0')}`;
    }
    function nearest() {
      const mid = track.scrollLeft + track.clientWidth / 2;
      let best = 0, bd = Infinity;
      slides.forEach((s, k) => { const d = Math.abs(s.offsetLeft + s.offsetWidth / 2 - mid); if (d < bd) { bd = d; best = k; } });
      return best;
    }
    const go = (i) => {
      const s = slides[(i + slides.length) % slides.length];
      track.scrollTo({ left: s.offsetLeft - (track.clientWidth - s.offsetWidth) / 2, behavior: reduce ? 'auto' : 'smooth' });
    };
    let st = 0;
    track.addEventListener('scroll', () => { cancelAnimationFrame(st); st = requestAnimationFrame(() => setActive(nearest())); }, { passive: true });
    $('#car-prev').addEventListener('click', () => go(active - 1));
    $('#car-next').addEventListener('click', () => go(active + 1));
    track.addEventListener('keydown', (e) => { if (e.key === 'ArrowRight') go(active + 1); if (e.key === 'ArrowLeft') go(active - 1); });
    slides.forEach((s, k) => s.addEventListener('click', (e) => { if (k !== active) { e.preventDefault(); go(k); } }));
    const paintAll = () => vizzes.forEach((v) => v && v.paint());
    window.addEventListener('resize', () => { paintAll(); go(active); });
    document.fonts && document.fonts.ready.then(paintAll);
    paintAll();
    setActive(0);
    requestAnimationFrame(() => { track.scrollLeft = 0; go(0); });
    // tạm dừng khi carousel ra khỏi màn hình
    new IntersectionObserver((es) => vizzes.forEach((v, k) => v && (es[0].isIntersecting && k === active ? v.start() : v.stop()))).observe(track);
  }

  /* =========================================================
     Demo tìm kiếm nhị phân từng bước
     ========================================================= */
  const demo = $('#bs-demo');
  if (demo) {
    const A = [3, 8, 12, 17, 21, 25, 30, 34, 41, 46, 52, 58, 63, 71, 77, 89];
    const arrEl = $('.array', demo), input = $('#bs-target'), msg = $('.demo__msg', demo);
    const lines = $$('.code .ln', demo);
    arrEl.innerHTML = A.map((v, i) => `<div class="cell"><span class="cell__idx">${i}</span><span class="cell__box">${v}</span><span class="cell__ptr"></span></div>`).join('');
    const cells = $$('.cell', arrEl);
    let steps = [], k = 0, playTimer = 0;

    function build(x) {
      const s = []; let low = 0, high = A.length - 1, cmp = 0;
      s.push({ line: 1, low, high, mid: -1, cmp, msg: `Khởi tạo low = 0, high = n − 1 = ${high}.` });
      for (;;) {
        if (!(low <= high)) { s.push({ line: 2, low, high, mid: -1, cmp, msg: `low (${low}) > high (${high}) → vùng tìm kiếm rỗng, thoát vòng lặp.` }); break; }
        s.push({ line: 2, low, high, mid: -1, cmp, msg: `low (${low}) ≤ high (${high}) → tiếp tục tìm.` });
        const mid = low + ((high - low) >> 1);
        s.push({ line: 3, low, high, mid, cmp, msg: `mid = ${low} + (${high} − ${low}) / 2 = ${mid}; a[mid] = ${A[mid]}.` });
        cmp++;
        if (A[mid] === x) { s.push({ line: 4, low, high, mid, cmp, found: true, msg: `a[${mid}] = ${A[mid]} == ${x} → trả về ${mid}. Tìm thấy sau ${cmp} lượt!` }); return s; }
        s.push({ line: 4, low, high, mid, cmp, msg: `a[${mid}] = ${A[mid]} ≠ ${x}.` });
        if (A[mid] < x) { low = mid + 1; s.push({ line: 5, low, high, mid: -1, cmp, msg: `${A[mid]} < ${x} → x nằm bên phải, low = mid + 1 = ${low}.` }); }
        else { high = mid - 1; s.push({ line: 6, low, high, mid: -1, cmp, msg: `${A[mid]} > ${x} → x nằm bên trái, high = mid − 1 = ${high}.` }); }
      }
      s.push({ line: 8, low, high, mid: -1, cmp, notFound: true, msg: `Không có ${x} trong mảng → trả về −1 (sau ${cmp} lượt so sánh).` });
      return s;
    }
    function render() {
      const s = steps[k];
      cells.forEach((c, i) => {
        c.classList.toggle('is-out', i < s.low || i > s.high);
        c.classList.toggle('is-mid', i === s.mid && !s.found);
        c.classList.toggle('is-found', i === s.mid && !!s.found);
        const t = []; if (i === s.low) t.push('low'); if (i === s.mid) t.push('mid'); if (i === s.high) t.push('high');
        $('.cell__ptr', c).textContent = t.join('·');
      });
      lines.forEach((l, i) => l.classList.toggle('is-active', i === s.line));
      $('#bs-low').textContent = s.low; $('#bs-high').textContent = s.high;
      $('#bs-mid').textContent = s.mid < 0 ? '—' : s.mid; $('#bs-cmp').textContent = s.cmp;
      $('#bs-step').textContent = `${k + 1}/${steps.length}`;
      msg.textContent = s.msg;
      msg.style.color = s.found ? C.sorted : s.notFound ? C.danger : '';
      $('#bs-prev').disabled = k === 0; $('#bs-next').disabled = k === steps.length - 1;
    }
    function reset() {
      stop();
      const x = parseInt(input.value, 10);
      steps = build(Number.isFinite(x) ? x : 0); k = 0; render();
    }
    function stop() { clearInterval(playTimer); playTimer = 0; $('#bs-play').textContent = 'Chạy tự động'; }
    $('#bs-next').addEventListener('click', () => { stop(); if (k < steps.length - 1) { k++; render(); } });
    $('#bs-prev').addEventListener('click', () => { stop(); if (k > 0) { k--; render(); } });
    $('#bs-reset').addEventListener('click', reset);
    $('#bs-play').addEventListener('click', () => {
      if (playTimer) return stop();
      if (k === steps.length - 1) { k = 0; render(); }
      $('#bs-play').textContent = 'Tạm dừng';
      playTimer = setInterval(() => { if (k >= steps.length - 1) return stop(); k++; render(); }, 900);
    });
    $('#bs-random').addEventListener('click', () => {
      input.value = Math.random() < 0.8 ? A[(Math.random() * A.length) | 0] : [5, 40, 60, 95][(Math.random() * 4) | 0];
      reset();
    });
    input.addEventListener('change', reset);
    input.addEventListener('keydown', (e) => { if (e.key === 'Enter') reset(); });
    reset();
  }

  /* ---------- Tabs dùng chung (bảng Big O, lộ trình) ---------- */
  $$('[role="tablist"]').forEach((list) => {
    const tabs = $$('[role="tab"]', list);
    const select = (t) => {
      tabs.forEach((x) => { const on = x === t; x.setAttribute('aria-selected', String(on)); x.tabIndex = on ? 0 : -1; $('#' + x.getAttribute('aria-controls')).hidden = !on; });
    };
    tabs.forEach((t, i) => {
      t.addEventListener('click', () => select(t));
      t.addEventListener('keydown', (e) => {
        const d = e.key === 'ArrowRight' ? 1 : e.key === 'ArrowLeft' ? -1 : 0;
        if (d) { const n = tabs[(i + d + tabs.length) % tabs.length]; select(n); n.focus(); }
      });
    });
  });

  /* ---------- Quiz nhanh ---------- */
  const QUIZ = [
    { q: 'Khi kích thước mảng có thứ tự tăng gấp đôi, tìm kiếm nhị phân cần thêm tối đa bao nhiêu lượt so sánh?',
      o: ['Gấp đôi số lượt', 'Thêm đúng 1 lượt', 'Không đổi', 'Bình phương số lượt'], a: 1,
      e: 'Mỗi lượt loại bỏ một nửa mảng, nên gấp đôi n chỉ cần thêm 1 lượt — đó là bản chất của O(log n).' },
    { q: 'Stack hoạt động theo nguyên tắc nào?',
      o: ['FIFO — vào trước ra trước', 'LIFO — vào sau ra trước', 'Ưu tiên phần tử nhỏ nhất', 'Truy cập ngẫu nhiên theo chỉ số'], a: 1,
      e: 'Stack chỉ thao tác ở đỉnh (top): push đặt lên đỉnh, pop lấy từ đỉnh → Last In, First Out.' },
    { q: 'Độ phức tạp thời gian trường hợp xấu nhất của Quick sort là?',
      o: ['O(n log n)', 'O(log n)', 'O(n²)', 'O(n)'], a: 2,
      e: 'Khi pivot luôn là phần tử lớn nhất/nhỏ nhất (ví dụ mảng đã sắp xếp và chọn pivot ở cuối), mỗi lần phân hoạch chỉ bớt 1 phần tử → O(n²).' },
    { q: 'Chèn một node mới vào ĐẦU danh sách liên kết đơn (đã có con trỏ head) tốn bao nhiêu bước?',
      o: ['O(1)', 'O(log n)', 'O(n)', 'O(n²)'], a: 0,
      e: 'Chỉ cần newNode->next = head; head = newNode; — không phụ thuộc số phần tử.' },
    { q: 'Duyệt inorder (Trái → Gốc → Phải) trên cây nhị phân tìm kiếm cho ra kết quả gì?',
      o: ['Thứ tự chèn ban đầu', 'Dãy giảm dần', 'Dãy tăng dần', 'Theo từng tầng'], a: 2,
      e: 'Mọi khóa ở cây con trái nhỏ hơn gốc, cây con phải lớn hơn gốc → inorder liệt kê theo thứ tự tăng dần.' },
    { q: 'Hàm đệ quy thiếu điều kiện dừng (base case) sẽ dẫn đến điều gì?',
      o: ['Trả về 0', 'Trình biên dịch báo lỗi cú pháp', 'Gọi vô hạn → tràn stack (stack overflow)', 'Chạy đúng nhưng chậm hơn'], a: 2,
      e: 'Mỗi lời gọi chiếm một khung trên call stack; không có điểm dừng thì stack bị đầy và chương trình bị dừng.' }
  ];
  const quiz = $('.quiz');
  if (quiz) {
    let right = 0, answered = 0;
    quiz.innerHTML = QUIZ.map((x, i) => `
      <div class="q reveal" role="group" aria-labelledby="q${i}">
        <span class="q__n">Câu ${String(i + 1).padStart(2, '0')}</span>
        <p class="q__text" id="q${i}">${x.q}</p>
        <div class="q__opts">${x.o.map((o, j) => `<button class="opt" type="button" data-q="${i}" data-o="${j}">${String.fromCharCode(65 + j)}. ${o}</button>`).join('')}</div>
        <p class="q__explain" aria-live="polite"></p>
      </div>`).join('');
    observeReveal(quiz);
    quiz.addEventListener('click', (e) => {
      const b = e.target.closest('.opt'); if (!b || b.disabled) return;
      const qi = +b.dataset.q, oi = +b.dataset.o, card = b.closest('.q'), item = QUIZ[qi];
      $$('.opt', card).forEach((o) => { o.disabled = true; if (+o.dataset.o === item.a) o.classList.add('is-right'); });
      if (oi !== item.a) b.classList.add('is-wrong'); else right++;
      answered++;
      card.classList.add('is-answered');
      $('.q__explain', card).textContent = (oi === item.a ? 'Chính xác. ' : 'Chưa đúng. ') + item.e;
      $('#quiz-score').textContent = `Đúng ${right}/${answered} câu đã trả lời`;
    });
  }
})();
