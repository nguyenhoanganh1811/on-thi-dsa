/* =========================================================
   Hero: cảnh rừng mùa xuân kiểu tranh vẽ, phủ "bụi điểm ảnh"
   - Vẽ một lần vào canvas ẩn (base), sau đó rải hàng chục nghìn
     ô vuông nhỏ lấy màu từ chính base -> hiệu ứng painterly/dither.
   - Canvas sau: base + hạt bay chậm. Canvas trước (đè lên chữ):
     hạt thưa, làm chữ như đang tan vào cảnh.
   ========================================================= */
(function () {
  const back = document.querySelector('.hero__canvas--back');
  const front = document.querySelector('.hero__canvas--front');
  if (!back || !front) return;

  const reduce = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  let W = 0, H = 0, DPR = 1, base = null, data = null, motes = [], frontMotes = [], raf = 0, visible = true;

  // Bộ sinh số giả ngẫu nhiên có seed -> cảnh giống nhau mỗi lần tải
  function rng(seed) {
    return function () {
      seed |= 0; seed = (seed + 0x6d2b79f5) | 0;
      let t = Math.imul(seed ^ (seed >>> 15), 1 | seed);
      t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
      return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
    };
  }

  function radial(ctx, x, y, r, stops) {
    const g = ctx.createRadialGradient(x, y, 0, x, y, r);
    stops.forEach(([o, c]) => g.addColorStop(o, c));
    ctx.fillStyle = g;
    ctx.fillRect(0, 0, ctx.canvas.width, ctx.canvas.height);
  }

  function paintBase(w, h) {
    const c = document.createElement('canvas');
    c.width = w; c.height = h;
    const ctx = c.getContext('2d');
    const R = rng(20261211);
    const S = Math.min(w, h);

    // 1. Bầu trời: lavender -> tím xám -> xanh rêu -> gần đen
    const sky = ctx.createLinearGradient(0, 0, 0, h);
    sky.addColorStop(0, '#bfa6bd');
    sky.addColorStop(0.28, '#a596b4');
    sky.addColorStop(0.5, '#7f7a9c');
    sky.addColorStop(0.62, '#4d6650');
    sky.addColorStop(0.72, '#1f5228');
    sky.addColorStop(0.86, '#0a3019');
    sky.addColorStop(1, '#041a0e');
    ctx.fillStyle = sky; ctx.fillRect(0, 0, w, h);

    // 2. Mảng tím đậm bên trái, quầng hồng sáng phía trên-giữa phải
    radial(ctx, w * 0.04, h * 0.48, S * 0.85, [[0, 'rgba(62,58,98,.9)'], [0.5, 'rgba(84,78,118,.55)'], [1, 'rgba(84,78,118,0)']]);
    radial(ctx, w * 0.95, h * 0.55, S * 0.55, [[0, 'rgba(110,92,150,.6)'], [1, 'rgba(110,92,150,0)']]);
    radial(ctx, w * 0.6, h * 0.3, S * 0.62, [[0, 'rgba(255,226,240,.95)'], [0.35, 'rgba(236,184,214,.6)'], [1, 'rgba(236,184,214,0)']]);
    radial(ctx, w * 0.42, h * 0.08, S * 0.5, [[0, 'rgba(226,196,220,.7)'], [1, 'rgba(226,196,220,0)']]);

    // 3. Tia sáng xiên từ trên xuống
    ctx.save();
    ctx.globalCompositeOperation = 'screen';
    const ox = w * 0.62, oy = -h * 0.15;
    for (let i = 0; i < 9; i++) {
      const a = Math.PI * (0.38 + i * 0.045 + R() * 0.02);
      const spread = 0.012 + R() * 0.02;
      const len = h * 1.3;
      const g = ctx.createLinearGradient(ox, oy, ox + Math.cos(a) * len, oy + Math.sin(a) * len);
      g.addColorStop(0, 'rgba(255,235,245,0)');
      g.addColorStop(0.35, `rgba(255,225,240,${0.08 + R() * 0.08})`);
      g.addColorStop(1, 'rgba(255,225,240,0)');
      ctx.fillStyle = g;
      ctx.beginPath();
      ctx.moveTo(ox, oy);
      ctx.lineTo(ox + Math.cos(a - spread) * len, oy + Math.sin(a - spread) * len);
      ctx.lineTo(ox + Math.cos(a + spread) * len, oy + Math.sin(a + spread) * len);
      ctx.closePath(); ctx.fill();
    }
    ctx.restore();

    // 4. Gò cỏ xanh
    const groundY = h * 0.6;
    ctx.save();
    const grass = ctx.createLinearGradient(0, groundY, 0, h * 0.82);
    grass.addColorStop(0, 'rgba(70,128,62,.95)');
    grass.addColorStop(0.45, 'rgba(34,92,40,.95)');
    grass.addColorStop(1, 'rgba(8,46,22,0)');
    ctx.fillStyle = grass;
    ctx.beginPath();
    ctx.moveTo(0, groundY + h * 0.03);
    ctx.bezierCurveTo(w * 0.25, groundY - h * 0.02, w * 0.55, groundY - h * 0.03, w, groundY + h * 0.02);
    ctx.lineTo(w, h); ctx.lineTo(0, h); ctx.closePath(); ctx.fill();
    ctx.restore();
    // cỏ loang lổ: mảng sáng/tối + cụm hoa hồng phía phải
    for (let i = 0; i < 2600; i++) {
      const x = R() * w, y = groundY - h * 0.03 + Math.pow(R(), 1.4) * h * 0.2;
      const s = 2 + R() * S * 0.012;
      const p = R();
      const right = x / w;
      ctx.fillStyle = p < 0.08 + right * 0.18 ? `rgba(${200 + R() * 40 | 0},${120 + R() * 50 | 0},${150 + R() * 40 | 0},${0.35 + R() * 0.35})`
        : p < 0.55 ? `rgba(${90 + R() * 60 | 0},${150 + R() * 50 | 0},${60 + R() * 30 | 0},${0.25 + R() * 0.35})`
          : `rgba(${14 + R() * 20 | 0},${50 + R() * 30 | 0},${24 + R() * 16 | 0},${0.35 + R() * 0.35})`;
      ctx.fillRect(x, y, s, s * 0.7);
    }

    // 5. Thân cây + tán lá (chấm màu)
    const trees = [
      { x: 0.16, top: 0.3, wd: 0.012 }, { x: 0.33, top: 0.22, wd: 0.016 },
      { x: 0.45, top: 0.26, wd: 0.022 }, { x: 0.51, top: 0.3, wd: 0.016 },
      { x: 0.97, top: 0.3, wd: 0.02 }, { x: 0.74, top: 0.44, wd: 0.008 }
    ];
    trees.forEach((t) => {
      const tx = t.x * w, tw = Math.max(3, t.wd * w), ty = t.top * h;
      const bottom = groundY + h * 0.02;
      const g = ctx.createLinearGradient(0, ty, 0, bottom);
      g.addColorStop(0, 'rgba(36,70,46,.25)');
      g.addColorStop(0.4, 'rgba(24,58,34,.85)');
      g.addColorStop(1, 'rgba(14,40,22,.95)');
      ctx.fillStyle = g;
      ctx.beginPath();
      ctx.moveTo(tx - tw * 0.35, ty);
      ctx.quadraticCurveTo(tx - tw * 0.8, (ty + bottom) / 2, tx - tw * 0.6, bottom);
      ctx.lineTo(tx + tw * 0.7, bottom);
      ctx.quadraticCurveTo(tx + tw * 0.5, (ty + bottom) / 2, tx + tw * 0.35, ty);
      ctx.closePath(); ctx.fill();
      // dây leo / lá bám thân: dày ở giữa, tỏa rộng, mờ dần ra ngoài
      const spread = Math.max(tw * 3.5, S * 0.035);
      for (let i = 0; i < 1400; i++) {
        const yy = ty - (bottom - ty) * 0.15 + Math.pow(R(), 0.8) * (bottom - ty) * 1.1;
        const off = (R() + R() + R() - 1.5) / 1.5; // gần phân phối chuẩn
        const xx = tx + off * spread * (0.7 + 0.5 * Math.sin(yy * 0.05));
        const s = 1 + R() * S * 0.0065;
        const p = R();
        ctx.fillStyle = p < 0.14 ? `rgba(238,${150 + R() * 40 | 0},196,${0.55 + R() * 0.35})`
          : p < 0.3 ? `rgba(${20 + R() * 20 | 0},${50 + R() * 30 | 0},${30 + R() * 20 | 0},.85)`
            : `rgba(${50 + R() * 80 | 0},${110 + R() * 90 | 0},${40 + R() * 40 | 0},${0.45 + R() * 0.4})`;
        ctx.fillRect(xx, yy, s, s * (1 + R()));
      }
    });

    // 6. Tán hoa/lá lơ lửng phía trên (cụm điểm)
    const clusters = [[0.35, 0.24, 0.22], [0.55, 0.2, 0.2], [0.12, 0.28, 0.16], [0.85, 0.3, 0.2], [0.68, 0.42, 0.16], [0.46, 0.4, 0.2], [0.8, 0.56, 0.14]];
    clusters.forEach(([cx, cy, cr]) => {
      for (let i = 0; i < 1500; i++) {
        const ang = R() * Math.PI * 2, rr = Math.pow(R(), 0.7) * cr * S;
        const x = cx * w + Math.cos(ang) * rr * 1.3, y = cy * h + Math.sin(ang) * rr * 0.8;
        const s = 1 + R() * S * 0.005;
        const p = R();
        ctx.fillStyle = p < 0.45 ? `rgba(240,${150 + R() * 60 | 0},${190 + R() * 40 | 0},${0.25 + R() * 0.4})`
          : p < 0.8 ? `rgba(${70 + R() * 60 | 0},${120 + R() * 60 | 0},${70 + R() * 30 | 0},${0.25 + R() * 0.4})`
            : `rgba(200,${110 + R() * 50 | 0},90,${0.3})`;
        ctx.fillRect(x, y, s, s);
      }
    });

    // 6b. Làm mềm toàn cảnh (sương mù) trước khi phủ hạt
    if ('filter' in ctx) {
      const soft = document.createElement('canvas');
      soft.width = w; soft.height = h;
      soft.getContext('2d').drawImage(c, 0, 0);
      ctx.save();
      ctx.filter = `blur(${Math.round(S * 0.012)}px)`;
      ctx.globalAlpha = 0.6;
      ctx.drawImage(soft, 0, 0);
      ctx.restore();
    }

    // 7. Rải "điểm ảnh" lấy màu tại chỗ, lệch nhẹ -> hiệu ứng dither
    const img = ctx.getImageData(0, 0, w, h).data;
    const n = Math.round((w * h) / 34);
    for (let i = 0; i < n; i++) {
      const x = R() * w, y = R() * h;
      const sx = Math.min(w - 1, Math.max(0, (x + (R() - 0.5) * S * 0.05) | 0));
      const sy = Math.min(h - 1, Math.max(0, (y + (R() - 0.5) * S * 0.05) | 0));
      const k = (sy * w + sx) * 4;
      const j = (R() - 0.5) * 36;
      const s = 1 + R() * S * 0.0055;
      ctx.fillStyle = `rgba(${img[k] + j | 0},${img[k + 1] + j | 0},${img[k + 2] + j | 0},${0.55 + R() * 0.45})`;
      ctx.fillRect(x, y, s, s);
    }
    // điểm nhấn hồng / xanh non
    for (let i = 0; i < n * 0.07; i++) {
      const x = R() * w, y = R() * h * 0.8;
      const s = 1 + R() * S * 0.0055;
      ctx.fillStyle = R() < 0.6 ? `rgba(246,${150 + R() * 50 | 0},200,${0.4 + R() * 0.4})` : `rgba(150,${200 + R() * 40 | 0},110,${0.4 + R() * 0.4})`;
      ctx.fillRect(x, y, s, s);
    }
    return c;
  }

  function makeMotes(count, R, region) {
    const arr = [];
    for (let i = 0; i < count; i++) {
      const x = R() * W, y = (region[0] + R() * (region[1] - region[0])) * H;
      const k = (((y | 0) * W + (x | 0)) * 4);
      const pink = R() < 0.35;
      arr.push({
        x, y, s: (1 + R() * 3) * DPR,
        vx: (R() - 0.3) * 0.12 * DPR, vy: (-0.04 - R() * 0.1) * DPR,
        ph: R() * Math.PI * 2,
        c: pink ? `rgba(245,${170 + R() * 50 | 0},210,` : `rgba(${data[k]},${data[k + 1]},${data[k + 2]},`,
        a: 0.5 + R() * 0.5
      });
    }
    return arr;
  }

  function resize() {
    const r = back.getBoundingClientRect();
    DPR = Math.min(window.devicePixelRatio || 1, 2);
    W = Math.max(1, Math.round(r.width * DPR));
    H = Math.max(1, Math.round(r.height * DPR));
    [back, front].forEach((c) => { c.width = W; c.height = H; });
    base = paintBase(W, H);
    data = base.getContext('2d').getImageData(0, 0, W, H).data;
    const R = rng(7);
    const area = (W * H) / (DPR * DPR);
    motes = makeMotes(Math.round(area / 900), R, [0, 0.85]);
    frontMotes = makeMotes(Math.round(area / 700), R, [0.15, 0.6]);
    draw(0);
  }

  function drawMotes(ctx, list, t) {
    for (const m of list) {
      const x = ((m.x + m.vx * t * 0.06 + Math.sin(t * 0.0006 + m.ph) * 6 * DPR) % W + W) % W;
      const y = ((m.y + m.vy * t * 0.06) % H + H) % H;
      const a = m.a * (0.6 + 0.4 * Math.sin(t * 0.0012 + m.ph));
      ctx.fillStyle = m.c + a.toFixed(2) + ')';
      ctx.fillRect(x, y, m.s, m.s);
    }
  }

  function draw(t) {
    const b = back.getContext('2d');
    b.drawImage(base, 0, 0);
    drawMotes(b, motes, t);
    const f = front.getContext('2d');
    f.clearRect(0, 0, W, H);
    drawMotes(f, frontMotes, t);
  }

  function loop(t) {
    if (visible) draw(t);
    raf = requestAnimationFrame(loop);
  }

  let to = 0, lastW = window.innerWidth;
  window.addEventListener('resize', () => {
    // bỏ qua resize chỉ do thanh địa chỉ mobile co giãn chiều cao
    if (Math.abs(window.innerWidth - lastW) < 2 && Math.abs(back.getBoundingClientRect().height * DPR - H) < 140) return;
    lastW = window.innerWidth;
    clearTimeout(to); to = setTimeout(resize, 150);
  });

  new IntersectionObserver((es) => { visible = es[0].isIntersecting; }).observe(back);

  resize();
  if (!reduce) raf = requestAnimationFrame(loop);

  // Parallax nhẹ cho chữ khi cuộn
  const title = document.querySelector('.hero__title');
  if (title && !reduce) {
    window.addEventListener('scroll', () => {
      const y = Math.min(window.scrollY, window.innerHeight);
      title.style.transform = `translate(-50%, calc(-50% + ${y * 0.25}px))`;
      title.style.opacity = String(1 - y / (window.innerHeight * 0.8));
    }, { passive: true });
  }
})();
