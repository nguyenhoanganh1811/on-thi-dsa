/* =========================================================
   Trang chương: code C, mục lục, stepper chạy tay, quiz,
   máy tính số bước, đánh dấu đã học
   Cần common.js chạy trước (window.DSA)
   ========================================================= */
(function () {
  'use strict';
  const { $, $$, progress } = window.DSA;
  const reduce = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  const esc = (s) => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');

  /* =========================================================
     1. Tô màu code C / pseudocode + đánh số dòng + nút Copy
     ========================================================= */
  const C_RE = /(\/\*[\s\S]*?\*\/|\/\/[^\n]*)|("(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|(^[ \t]*#[a-z]+[^\n]*)|\b(\d+(?:\.\d+)?f?)\b|\b(int|float|double|char|void|long|short|unsigned|const|struct|bool|size_t)\b|\b(if|else|while|for|do|return|break|continue|switch|case|default|sizeof|typedef|NULL)\b|\b([A-Za-z_]\w*)(?=\s*\()/gm;
  const P_RE = /(#[^\n]*)|("(?:[^"\n])*")|\b(\d+)\b|\b(def|while|if|elsif|else|end|return|do|nil|for|to)\b/gm;
  const C_CLS = [null, 'tok-c', 'tok-s', 'tok-p', 'tok-n', 'tok-t', 'tok-k', 'tok-f'];
  const P_CLS = [null, 'tok-c', 'tok-s', 'tok-n', 'tok-k'];

  function highlight(src, re, cls) {
    // Trả về mảng dòng HTML; token nhiều dòng (comment khối) được tách theo dòng
    const lines = [''];
    const push = (text, c) => {
      text.split('\n').forEach((part, i) => {
        if (i > 0) lines.push('');
        if (part) lines[lines.length - 1] += c ? `<span class="${c}">${esc(part)}</span>` : esc(part);
      });
    };
    let last = 0, m;
    re.lastIndex = 0;
    while ((m = re.exec(src))) {
      if (m.index > last) push(src.slice(last, m.index));
      const g = m.findIndex((v, i) => i > 0 && v !== undefined);
      push(m[0], cls[g]);
      last = re.lastIndex;
      if (m[0].length === 0) re.lastIndex++;
    }
    push(src.slice(last));
    return lines;
  }

  $$('.codeblock').forEach((block) => {
    const pre = $('pre', block), code = $('code', pre);
    const raw = code.textContent.replace(/^\n/, '').replace(/\s+$/, '');
    const lang = pre.dataset.lang || 'c';
    const lines = lang === 'c' ? highlight(raw, C_RE, C_CLS) : lang === 'pseudo' ? highlight(raw, P_RE, P_CLS) : raw.split('\n').map(esc);
    const hl = new Set((pre.dataset.hl || '').split(',').filter(Boolean).flatMap((r) => {
      const [a, b] = r.split('-').map(Number); return b ? Array.from({ length: b - a + 1 }, (_, i) => a + i) : [a];
    }));
    code.innerHTML = lines.map((l, i) => `<span class="ln${hl.has(i + 1) ? ' hl' : ''}" data-n="${i + 1}">${l || ' '}</span>`).join('');
    const bar = $('.codeblock__bar', block);
    if (bar) {
      const btn = document.createElement('button');
      btn.type = 'button'; btn.className = 'copy-btn'; btn.textContent = 'Copy';
      btn.addEventListener('click', async () => {
        try { await navigator.clipboard.writeText(raw); btn.textContent = 'Đã copy ✓'; }
        catch {
          const ta = document.createElement('textarea'); ta.value = raw; document.body.appendChild(ta); ta.select();
          document.execCommand('copy'); ta.remove(); btn.textContent = 'Đã copy ✓';
        }
        setTimeout(() => (btn.textContent = 'Copy'), 1600);
      });
      bar.appendChild(btn);
    }
  });

  /* =========================================================
     2. Mục lục (TOC) tự sinh + scroll spy
     ========================================================= */
  const article = $('.article');
  const tocEl = $('.lesson__toc ol'), tocMobile = $('.toc-mobile ol');
  if (article) {
    const heads = $$('.article > section[id]').map((s) => ({ el: s, id: s.id, text: $('h2', s).dataset.toc || $('h2', s).textContent.replace(/^\s*\d+\s*/, ''), sub: false }));
    const items = [];
    heads.forEach((h) => {
      items.push(h);
      $$('h3[id]', h.el).forEach((h3) => items.push({ el: h3, id: h3.id, text: h3.dataset.toc || h3.textContent, sub: true }));
    });
    const clean = (t) => t.replace(/\s+/g, ' ').trim();
    if (tocEl) tocEl.innerHTML = items.map((i) => `<li><a href="#${i.id}"${i.sub ? ' class="sub"' : ''}>${esc(clean(i.text))}</a></li>`).join('');
    if (tocMobile) tocMobile.innerHTML = heads.map((i) => `<li><a href="#${i.id}">${esc(clean(i.text))}</a></li>`).join('');
    const links = tocEl ? $$('a', tocEl) : [];
    const spy = () => {
      const y = 140; let cur = items[0];
      items.forEach((i) => { if (i.el.getBoundingClientRect().top - y < 0) cur = i; });
      links.forEach((a) => a.classList.toggle('is-active', a.getAttribute('href') === '#' + cur.id));
    };
    let t = 0;
    window.addEventListener('scroll', () => { cancelAnimationFrame(t); t = requestAnimationFrame(spy); }, { passive: true });
    spy();
  }

  /* =========================================================
     3. Stepper chạy tay
     Mỗi kiểu trả về danh sách bước:
     { vals:[], cls:{i:'mid'}, ptr:{i:'label'}, vars:[[tên,giá trị]], msg }
     ========================================================= */
  const BUILD = {
    // Chèn vào mảng có thứ tự (thuật toán INSERT của slide)
    insert(A, value) {
      const n = A.length, s = [];
      const vals0 = [...A, null];
      s.push({ vals: [...vals0], cls: { [n]: 'empty' }, ptr: {}, vars: [['n', n], ['value', value]], msg: `Mảng có ${n} phần tử, còn 1 ô trống ở cuối. Cần chèn value = ${value}.` });
      let i = 0;
      while (i < n && A[i] < value) {
        s.push({ vals: [...vals0], cls: { [i]: 'cur', [n]: 'empty' }, ptr: { [i]: 'i' }, vars: [['i', i], ['array[i]', A[i]]], msg: `Bước 1: array[${i}] = ${A[i]} < ${value} → i++` });
        i++;
      }
      if (i < n) s.push({ vals: [...vals0], cls: { [i]: 'mid', [n]: 'empty' }, ptr: { [i]: 'i' }, vars: [['i', i], ['array[i]', A[i]]], msg: `Bước 2: array[${i}] = ${A[i]} ≥ ${value} → vị trí chèn là i = ${i}.` });
      else s.push({ vals: [...vals0], cls: { [n]: 'mid' }, ptr: { [n]: 'i' }, vars: [['i', i]], msg: `Đã duyệt hết mảng mà không có phần tử ≥ ${value} → chèn vào cuối (i = n = ${n}).` });
      const v = [...vals0];
      for (let j = n; j > i; j--) {
        v[j] = v[j - 1];
        const cls = { [j]: 'shift' };
        s.push({ vals: [...v], cls, ptr: { [j]: 'j' }, vars: [['j', j], ['i', i]], msg: `Dời phải: array[${j}] = array[${j - 1}] (= ${v[j]}). Dời từ cuối về để không ghi đè.` });
      }
      v[i] = value;
      s.push({ vals: [...v], cls: { [i]: 'new' }, ptr: { [i]: 'i' }, vars: [['n', n + 1]], msg: `Gán array[${i}] = ${value}, tăng n lên ${n + 1}. Mảng vẫn giữ thứ tự tăng dần.`, end: true });
      return s;
    },

    // Linear search cải tiến trên mảng có thứ tự
    linear(A, value) {
      const s = [];
      let cmp = 0;
      s.push({ vals: A, cls: {}, ptr: {}, vars: [['value', value], ['so sánh', 0]], msg: `Tìm value = ${value}, duyệt từ i = 0.` });
      for (let i = 0; i < A.length; i++) {
        cmp++;
        if (A[i] === value) { s.push({ vals: A, cls: { [i]: 'found' }, ptr: { [i]: 'i' }, vars: [['i', i], ['so sánh', cmp]], msg: `array[${i}] = ${A[i]} == ${value} → trả về ${i}.`, end: true }); return s; }
        if (A[i] > value) {
          const cls = {}; for (let k = i + 1; k < A.length; k++) cls[k] = 'out'; cls[i] = 'mid';
          s.push({ vals: A, cls, ptr: { [i]: 'i' }, vars: [['i', i], ['so sánh', cmp]], msg: `array[${i}] = ${A[i]} > ${value} → phía sau chỉ toàn số lớn hơn, dừng sớm và trả về −1.`, end: true });
          return s;
        }
        s.push({ vals: A, cls: { [i]: 'cur' }, ptr: { [i]: 'i' }, vars: [['i', i], ['so sánh', cmp]], msg: `array[${i}] = ${A[i]} < ${value} → i++` });
      }
      s.push({ vals: A, cls: {}, ptr: {}, vars: [['so sánh', cmp]], msg: `Đã duyệt hết mảng → trả về −1.`, end: true });
      return s;
    },

    // Binary search, đặt tên biến theo slide
    binary(A, value) {
      const s = [];
      let lo = 0, hi = A.length - 1, cmp = 0;
      const outside = (l, h) => { const c = {}; A.forEach((_, k) => { if (k < l || k > h) c[k] = 'out'; }); return c; };
      const ptrs = (l, h, m) => {
        const p = {}; const add = (k, t) => { if (k >= 0 && k < A.length) p[k] = p[k] ? p[k] + '·' + t : t; };
        add(l, 'lower'); if (m !== undefined) add(m, 'mid'); add(h, 'upper'); return p;
      };
      s.push({ vals: A, cls: {}, ptr: ptrs(lo, hi), vars: [['lowerBound', lo], ['upperBound', hi], ['midPoint', '—'], ['so sánh', 0]], msg: `n = ${A.length}, value = ${value}. Khởi tạo lowerBound = 0, upperBound = n − 1 = ${hi}.` });
      while (lo <= hi) {
        const mid = Math.floor((lo + hi) / 2);
        cmp++;
        const cls = outside(lo, hi);
        if (A[mid] === value) {
          cls[mid] = 'found';
          s.push({ vals: A, cls, ptr: ptrs(lo, hi, mid), vars: [['lowerBound', lo], ['upperBound', hi], ['midPoint', mid], ['so sánh', cmp]], msg: `midPoint = (${lo} + ${hi}) / 2 = ${mid}. array[${mid}] = ${A[mid]} == ${value} → return ${mid}.`, end: true });
          return s;
        }
        cls[mid] = 'mid';
        if (value < A[mid]) {
          s.push({ vals: A, cls, ptr: ptrs(lo, hi, mid), vars: [['lowerBound', lo], ['upperBound', hi], ['midPoint', mid], ['so sánh', cmp]], msg: `midPoint = (${lo} + ${hi}) / 2 = ${mid}. ${value} < array[${mid}] = ${A[mid]} → bỏ nửa phải: upperBound = ${mid - 1}.` });
          hi = mid - 1;
        } else {
          s.push({ vals: A, cls, ptr: ptrs(lo, hi, mid), vars: [['lowerBound', lo], ['upperBound', hi], ['midPoint', mid], ['so sánh', cmp]], msg: `midPoint = (${lo} + ${hi}) / 2 = ${mid}. ${value} > array[${mid}] = ${A[mid]} → bỏ nửa trái: lowerBound = ${mid + 1}.` });
          lo = mid + 1;
        }
      }
      s.push({ vals: A, cls: outside(lo, hi), ptr: ptrs(lo, hi), vars: [['lowerBound', lo], ['upperBound', hi], ['so sánh', cmp]], msg: `lowerBound (${lo}) > upperBound (${hi}) → vùng tìm kiếm rỗng, ${value} không có trong mảng → return −1.`, end: true });
      return s;
    },

    // Linear search trên mảng thường (không có thứ tự) — DSA01
    search(A, value) {
      const s = [];
      s.push({ vals: A, cls: {}, ptr: {}, vars: [['key', value], ['so sánh', 0]], msg: `Tìm key = ${value}. Tạo biến chạy i = 0, so sánh a[i] với key.` });
      for (let i = 0; i < A.length; i++) {
        const done = {}; for (let k = 0; k < i; k++) done[k] = 'out';
        if (A[i] === value) {
          done[i] = 'found';
          s.push({ vals: A, cls: done, ptr: { [i]: 'i' }, vars: [['i', i], ['so sánh', i + 1]], msg: `a[${i}] = ${A[i]} == key → tìm thấy, trả về i = ${i}.`, end: true });
          return s;
        }
        done[i] = 'cur';
        s.push({ vals: A, cls: done, ptr: { [i]: 'i' }, vars: [['i', i], ['so sánh', i + 1]], msg: `a[${i}] = ${A[i]} ≠ ${value} → tăng i lên ${i + 1}.` });
      }
      const all = {}; A.forEach((_, k) => { all[k] = 'out'; });
      s.push({ vals: A, cls: all, ptr: {}, vars: [['i', A.length], ['so sánh', A.length]], msg: `i = n = ${A.length}: đã so sánh hết ${A.length} phần tử mà không thấy → trả về −1 ("Not found!").`, end: true });
      return s;
    },

    // Chèn value tại chỉ số index (mảng thường) — DSA01
    insertAt(A, value, p) {
      const n = A.length, s = [];
      const idx = Math.max(0, Math.min(n, Math.trunc(p.index ?? n)));
      const v = [...A, null];
      s.push({ vals: [...v], cls: { [n]: 'empty' }, ptr: { [idx]: 'index' }, vars: [['n', n], ['value', value], ['index', idx]], msg: `Mở rộng mảng từ ${n} lên ${n + 1} phần tử: thêm ô a[${n}] ở cuối.` + (idx !== (p.index ?? n) ? ` (index được đưa về khoảng 0..${n}.)` : '') });
      if (idx === n) s.push({ vals: [...v], cls: { [n]: 'mid' }, ptr: { [n]: 'index' }, vars: [['index', idx]], msg: `index = n → chèn vào cuối, không cần dời phần tử nào.` });
      for (let j = n; j > idx; j--) {
        v[j] = v[j - 1];
        s.push({ vals: [...v], cls: { [j]: 'shift', [j - 1]: 'cur' }, ptr: { [j]: 'j' }, vars: [['j', j], ['index', idx]], msg: `a[${j}] = a[${j - 1}] (= ${v[j]}). Ô a[${j - 1}] vẫn giữ giá trị cũ cho tới khi bị gán đè.` });
      }
      v[idx] = value;
      s.push({ vals: [...v], cls: { [idx]: 'new' }, ptr: { [idx]: 'index' }, vars: [['n', n + 1], ['số lần dời', n - idx]], msg: `Gán a[${idx}] = ${value}, n = ${n + 1}. Đã dời ${n - idx} phần tử.`, end: true });
      return s;
    },

    // Xóa phần tử tại chỉ số index (mảng thường) — DSA01
    deleteAt(A, _v, p) {
      const n = A.length, s = [];
      if (!n) return [{ vals: [], cls: {}, ptr: {}, vars: [], msg: 'Mảng rỗng, không có gì để xóa.', end: true }];
      const idx = Math.max(0, Math.min(n - 1, Math.trunc(p.index ?? 0)));
      const v = [...A];
      s.push({ vals: [...v], cls: { [idx]: 'mid' }, ptr: { [idx]: 'index' }, vars: [['n', n], ['index', idx], ['a[index]', A[idx]]], msg: `Cần xóa a[${idx}] = ${A[idx]}. Ý tưởng: gán đè các phần tử phía sau lùi về 1 ô, rồi giảm n.` });
      for (let j = idx; j < n - 1; j++) {
        v[j] = v[j + 1];
        s.push({ vals: [...v], cls: { [j]: 'shift', [j + 1]: 'cur' }, ptr: { [j]: 'j' }, vars: [['j', j], ['n', n]], msg: `a[${j}] = a[${j + 1}] (= ${v[j]}).` });
      }
      s.push({ vals: [...v], cls: { [n - 1]: 'out' }, ptr: { [n - 1]: 'n−1' }, vars: [['n', n]], msg: `Ô cuối a[${n - 1}] giờ là giá trị dư (bị trùng). Chỉ cần giảm n là nó "biến mất".` });
      s.push({ vals: v.slice(0, n - 1), cls: {}, ptr: {}, vars: [['n', n - 1], ['số lần dời', n - 1 - idx]], msg: `Giảm n từ ${n} xuống ${n - 1}. Đã dời ${n - 1 - idx} phần tử.`, end: true });
      return s;
    }
  };
  // Bubble sort có cờ dừng sớm (DSA04): mỗi lượt đẩy phần tử lớn nhất về cuối
  BUILD.bubble = (A0) => {
    const a = [...A0], n = a.length, s = [];
    let comps = 0, swaps = 0, end = n - 1;      // a[end+1..n-1] đã đúng chỗ
    const done = (c = {}) => { for (let k = end + 1; k < n; k++) c[k] = c[k] || 'found'; return c; };
    s.push({ vals: [...a], cls: {}, ptr: {}, vars: [['n', n], ['so sánh', 0], ['hoán đổi', 0]], msg: `Mảng chưa sắp xếp. Mỗi lượt so sánh từng cặp kề nhau từ trái sang, cặp nào ngược thứ tự thì hoán đổi.` });
    for (let pass = 1; end > 0; pass++) {
      let swapped = false;
      for (let j = 0; j < end; j++) {
        comps++;
        if (a[j] > a[j + 1]) {
          s.push({ vals: [...a], cls: done({ [j]: 'cur', [j + 1]: 'cur' }), ptr: { [j]: 'j', [j + 1]: 'j+1' }, vars: [['lượt', pass], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Lượt ${pass}: ${a[j]} > ${a[j + 1]} → sai thứ tự, cần hoán đổi.` });
          [a[j], a[j + 1]] = [a[j + 1], a[j]]; swaps++; swapped = true;
          s.push({ vals: [...a], cls: done({ [j]: 'shift', [j + 1]: 'shift' }), ptr: { [j]: 'j', [j + 1]: 'j+1' }, vars: [['lượt', pass], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Đã hoán đổi → ${a[j]}, ${a[j + 1]}.` });
        } else {
          s.push({ vals: [...a], cls: done({ [j]: 'cur', [j + 1]: 'cur' }), ptr: { [j]: 'j', [j + 1]: 'j+1' }, vars: [['lượt', pass], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Lượt ${pass}: ${a[j]} ≤ ${a[j + 1]} → đúng thứ tự, giữ nguyên.` });
        }
      }
      end--;
      if (!swapped) {
        const all = {}; a.forEach((_, k) => { all[k] = 'found'; });
        s.push({ vals: [...a], cls: all, ptr: {}, vars: [['lượt', pass], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Lượt ${pass} không có hoán đổi nào → mảng đã sắp xếp, dừng sớm.`, end: true });
        return s;
      }
      s.push({ vals: [...a], cls: done(), ptr: {}, vars: [['lượt', pass], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Hết lượt ${pass}: ${a[end + 1]} đã "nổi" về đúng vị trí cuối. Lượt sau bớt 1 cặp.` });
    }
    const all = {}; a.forEach((_, k) => { all[k] = 'found'; });
    s.push({ vals: [...a], cls: all, ptr: {}, vars: [['so sánh', comps], ['hoán đổi', swaps]], msg: `Xong: ${comps} phép so sánh, ${swaps} lần hoán đổi.`, end: true });
    return s;
  };

  // Selection sort (DSA05): mỗi lượt tìm phần tử nhỏ nhất của phần chưa sắp xếp, đưa về vị trí i
  BUILD.selection = (A0) => {
    const a = [...A0], n = a.length, s = [];
    let comps = 0, swaps = 0;
    const done = (i, c = {}) => { for (let k = 0; k < i; k++) c[k] = c[k] || 'found'; return c; };
    s.push({ vals: [...a], cls: {}, ptr: {}, vars: [['n', n], ['so sánh', 0], ['hoán đổi', 0]], msg: `Mảng chưa sắp xếp. Lượt i: tìm phần tử nhỏ nhất trong a[i..n−1] rồi đổi nó về vị trí i.` });
    for (let i = 0; i < n - 1; i++) {
      let min = i;
      s.push({ vals: [...a], cls: done(i, { [i]: 'mid' }), ptr: { [i]: 'i·min' }, vars: [['i', i], ['minIndex', min], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Lượt ${i + 1}: tạm coi a[${i}] = ${a[i]} là nhỏ nhất (minIndex = ${i}).` });
      for (let j = i + 1; j < n; j++) {
        comps++;
        const better = a[j] < a[min];
        const ptr = { [i]: 'i', [min]: min === i ? 'i·min' : 'min', [j]: 'j' };
        s.push({ vals: [...a], cls: done(i, { [min]: 'mid', [j]: 'cur' }), ptr, vars: [['i', i], ['j', j], ['minIndex', better ? j : min], ['so sánh', comps], ['hoán đổi', swaps]], msg: better ? `a[${j}] = ${a[j]} < a[${min}] = ${a[min]} → minIndex = ${j}.` : `a[${j}] = ${a[j]} ≥ a[${min}] = ${a[min]} → giữ minIndex = ${min}.` });
        if (better) min = j;
      }
      if (min !== i) {
        [a[i], a[min]] = [a[min], a[i]]; swaps++;
        s.push({ vals: [...a], cls: done(i, { [i]: 'shift', [min]: 'shift' }), ptr: { [i]: 'i', [min]: 'min' }, vars: [['i', i], ['minIndex', min], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Hết lượt ${i + 1}: hoán đổi a[${i}] và a[${min}] → ${a[i]} về đúng vị trí ${i}.` });
      } else {
        s.push({ vals: [...a], cls: done(i, { [i]: 'found' }), ptr: { [i]: 'i·min' }, vars: [['i', i], ['minIndex', min], ['so sánh', comps], ['hoán đổi', swaps]], msg: `Hết lượt ${i + 1}: minIndex == i → ${a[i]} đã đúng chỗ, không cần hoán đổi.` });
      }
    }
    const all = {}; a.forEach((_, k) => { all[k] = 'found'; });
    s.push({ vals: [...a], cls: all, ptr: {}, vars: [['so sánh', comps], ['hoán đổi', swaps]], msg: `Xong sau ${Math.max(n - 1, 0)} lượt: ${comps} phép so sánh, ${swaps} lần hoán đổi. Phần tử cuối tự đúng chỗ.`, end: true });
    return s;
  };

  // Insertion sort (DSA05): rút key = a[i], dời các phần tử lớn hơn sang phải, chèn key vào khoảng trống
  BUILD.insertion = (A0) => {
    const a = [...A0], n = a.length, s = [];
    let comps = 0, shifts = 0;
    const sortedPart = (i, c = {}) => { for (let k = 0; k <= i && k < n; k++) c[k] = c[k] || 'found'; return c; };
    s.push({ vals: [...a], cls: sortedPart(0), ptr: {}, vars: [['n', n], ['so sánh', 0], ['dời', 0]], msg: `Phần đã sắp xếp ban đầu chỉ có a[0] = ${a[0]} (xanh). Lần lượt chèn a[1], a[2], … vào phần này.` });
    for (let i = 1; i < n; i++) {
      const key = a[i];
      const v = [...a]; v[i] = null;
      s.push({ vals: [...v], cls: sortedPart(i - 1, { [i]: 'empty' }), ptr: { [i]: 'i' }, vars: [['i', i], ['key', key], ['so sánh', comps], ['dời', shifts]], msg: `Bước ${i}: rút key = a[${i}] = ${key} ra, để lại một ô trống.` });
      let j = i - 1;
      while (j >= 0) {
        comps++;
        if (a[j] > key) {
          a[j + 1] = a[j]; shifts++;
          const w = [...a]; w[j] = null;
          s.push({ vals: [...w], cls: sortedPart(i, { [j + 1]: 'shift', [j]: 'empty' }), ptr: { [j]: 'j' }, vars: [['i', i], ['key', key], ['j', j], ['so sánh', comps], ['dời', shifts]], msg: `a[${j}] = ${a[j + 1]} > key = ${key} → dời sang phải: a[${j + 1}] = a[${j}]. j-- .` });
          j--;
        } else {
          const w = [...a]; w[j + 1] = null;
          s.push({ vals: [...w], cls: sortedPart(i, { [j]: 'cur', [j + 1]: 'empty' }), ptr: { [j]: 'j' }, vars: [['i', i], ['key', key], ['j', j], ['so sánh', comps], ['dời', shifts]], msg: `a[${j}] = ${a[j]} ≤ key = ${key} → dừng, khoảng trống ở vị trí ${j + 1}.` });
          break;
        }
      }
      if (j < 0) {
        const w = [...a]; w[0] = null;
        s.push({ vals: [...w], cls: sortedPart(i, { 0: 'empty' }), ptr: { 0: 'j+1' }, vars: [['i', i], ['key', key], ['j', -1], ['so sánh', comps], ['dời', shifts]], msg: `j = −1: key nhỏ hơn mọi phần tử đã xếp → chèn vào đầu mảng.` });
      }
      a[j + 1] = key;
      s.push({ vals: [...a], cls: sortedPart(i, { [j + 1]: 'new' }), ptr: { [j + 1]: 'key' }, vars: [['i', i], ['so sánh', comps], ['dời', shifts]], msg: `Gán a[${j + 1}] = ${key}. Sau bước ${i}: ${a.join(' ')}` });
    }
    const all = {}; a.forEach((_, k) => { all[k] = 'found'; });
    s.push({ vals: [...a], cls: all, ptr: {}, vars: [['so sánh', comps], ['dời', shifts]], msg: `Xong: ${comps} phép so sánh, ${shifts} lần dời.`, end: true });
    return s;
  };

  /* Stack / Queue / Circular queue (DSA06): chạy một chuỗi lệnh trên mảng cố định MAX ô.
     ops = [{op:'push'|'pop'|'peek'|'put'|'get'|'front', v}] — lấy từ ô "lệnh" (data-ops). */
  const parseOps = (text) => {
    const out = [];
    const re = /(push|put|enqueue)\s*\(?\s*(-?\d+)\s*\)?|(pop|get|dequeue|peek|top|front)\b/gi;
    let m;
    while ((m = re.exec(text)) && out.length < 40) {
      if (m[1]) out.push({ op: /push/i.test(m[1]) ? 'push' : 'put', v: Number(m[2]) });
      else { const o = m[3].toLowerCase(); out.push({ op: o === 'dequeue' ? 'get' : o === 'top' ? 'peek' : o }); }
    }
    return out;
  };
  const opName = (o) => (o.v === undefined ? o.op : `${o.op}(${o.v})`);

  BUILD.stack = (A, _v, p) => {
    const MAX = p.max, a = Array(MAX).fill(null), s = [];
    let top = -1;
    const snap = (cls, msg, end) => s.push({ vals: [...a], cls: Object.assign(Object.fromEntries(a.map((x, i) => [i, x === null ? 'empty' : 'found'])), cls), ptr: top >= 0 ? { [top]: 'top' } : {}, vars: [['MAX', MAX], ['top', top], ['số phần tử', top + 1]], msg, end });
    snap({}, `Stack rỗng: top = −1. Mảng có MAX = ${MAX} ô. Lệnh: ${p.ops.map(opName).join(', ') || '(chưa có)'}.`);
    p.ops.forEach((o, k) => {
      const t = `Lệnh ${k + 1}/${p.ops.length} — ${opName(o)}: `;
      if (o.op === 'push') {
        if (top === MAX - 1) return snap({}, t + `top = MAX − 1 = ${MAX - 1} → isFull → "Stack is full", không thêm.`);
        a[++top] = o.v; snap({ [top]: 'new' }, t + `tăng top lên ${top}, gán a[${top}] = ${o.v}.`);
      } else if (o.op === 'pop') {
        if (top === -1) return snap({}, t + `top = −1 → isEmpty → không có gì để lấy.`);
        const v = a[top]; a[top] = null; top--;
        s.push({ vals: [...a], cls: Object.assign(Object.fromEntries(a.map((x, i) => [i, x === null ? 'empty' : 'found'])), { [top + 1]: 'shift' }), ptr: top >= 0 ? { [top]: 'top' } : {}, vars: [['MAX', MAX], ['top', top], ['trả về', v]], msg: t + `trả về a[${top + 1}] = ${v}, giảm top còn ${top}.` });
      } else if (o.op === 'peek') {
        snap(top >= 0 ? { [top]: 'mid' } : {}, t + (top >= 0 ? `xem a[top] = ${a[top]}, stack không đổi.` : 'stack rỗng, không có đỉnh.'));
      } else snap({}, t + 'stack chỉ có push / pop / peek — bỏ qua.');
    });
    snap({}, `Xong. Stack từ đáy lên đỉnh: ${a.slice(0, top + 1).join(' ') || '(rỗng)'}.`, true);
    return s;
  };

  // Queue thường (slide Bài 2): head = 0, tail = −1; put tăng tail, get tăng head — ô đã get không dùng lại được
  BUILD.queue = (A, _v, p) => {
    const MAX = p.max, a = Array(MAX).fill(null), s = [];
    let head = 0, tail = -1;
    const ptr = () => { const r = {}; if (head <= tail) { r[head] = 'head'; r[tail] = head === tail ? 'head·tail' : 'tail'; } else { if (tail >= 0) r[tail] = 'tail'; if (head < MAX) r[head] = (r[head] ? r[head] + '·' : '') + 'head'; } return r; };
    const base = () => Object.fromEntries(a.map((x, i) => [i, x === null ? 'empty' : 'found']));
    const snap = (cls, msg, extra = [], end) => s.push({ vals: [...a], cls: Object.assign(base(), cls), ptr: ptr(), vars: [['MAX', MAX], ['head', head], ['tail', tail], ['số phần tử', tail - head + 1], ...extra], msg, end });
    snap({}, `Queue rỗng: head = 0, tail = −1. Lệnh: ${p.ops.map(opName).join(', ') || '(chưa có)'}.`);
    p.ops.forEach((o, k) => {
      const t = `Lệnh ${k + 1}/${p.ops.length} — ${opName(o)}: `;
      if (o.op === 'put') {
        if (tail === MAX - 1) return snap({}, t + `tail = MAX − 1 → isFull → "Queue is full"` + (head > 0 ? ` — dù vẫn còn ${head} ô trống ở đầu mảng! Đây là lý do cần queue vòng.` : '.'));
        a[++tail] = o.v; snap({ [tail]: 'new' }, t + `tăng tail lên ${tail}, gán a[${tail}] = ${o.v}.`);
      } else if (o.op === 'get') {
        if (head > tail) return snap({}, t + `head > tail → isEmpty → không có gì để lấy.`);
        const v = a[head]; a[head] = null; head++;
        snap({ [head - 1]: 'shift' }, t + `trả về a[${head - 1}] = ${v}, tăng head lên ${head}.`, [['trả về', v]]);
      } else if (o.op === 'front') {
        snap(head <= tail ? { [head]: 'mid' } : {}, t + (head <= tail ? `xem a[head] = ${a[head]}, queue không đổi.` : 'queue rỗng.'));
      } else snap({}, t + 'queue chỉ có put / get / front — bỏ qua.');
    });
    snap({}, `Xong. Queue từ đầu đến cuối: ${a.slice(head, tail + 1).join(' ') || '(rỗng)'}.`, [], true);
    return s;
  };

  // Circular queue (slide Bài 3): tail = (tail + 1) % MAX, head = (head + 1) % MAX, đếm count để phân biệt rỗng / đầy
  BUILD.cqueue = (A, _v, p) => {
    const MAX = p.max, a = Array(MAX).fill(null), s = [];
    let head = 0, tail = -1, count = 0;
    const ptr = () => { const r = {}; if (tail >= 0) r[tail] = 'tail'; r[head] = r[head] ? 'head·tail' : 'head'; return r; };
    const base = () => Object.fromEntries(a.map((x, i) => [i, x === null ? 'empty' : 'found']));
    const snap = (cls, msg, extra = [], end) => s.push({ vals: [...a], cls: Object.assign(base(), cls), ptr: ptr(), vars: [['MAX', MAX], ['head', head], ['tail', tail], ['count', count], ...extra], msg, end });
    snap({}, `Queue vòng rỗng: head = 0, tail = −1, count = 0. Lệnh: ${p.ops.map(opName).join(', ') || '(chưa có)'}.`);
    p.ops.forEach((o, k) => {
      const t = `Lệnh ${k + 1}/${p.ops.length} — ${opName(o)}: `;
      if (o.op === 'put') {
        if (count === MAX) return snap({}, t + `count = MAX = ${MAX} → isFull → "Queue is full", không thêm.`);
        const old = tail; tail = (tail + 1) % MAX; a[tail] = o.v; count++;
        snap({ [tail]: 'new' }, t + (old === MAX - 1 ? `tail = (${old} + 1) % ${MAX} = 0 → QUAY VÒNG về đầu mảng. ` : `tail = ${tail}. `) + `Gán a[${tail}] = ${o.v}.`);
      } else if (o.op === 'get') {
        if (count === 0) return snap({}, t + `count = 0 → isEmpty → không có gì để lấy.`);
        const v = a[head], old = head; a[head] = null; head = (head + 1) % MAX; count--;
        snap({ [old]: 'shift' }, t + `trả về a[${old}] = ${v}. head = (${old} + 1) % ${MAX} = ${head}` + (old === MAX - 1 ? ' → quay vòng.' : '.'), [['trả về', v]]);
      } else if (o.op === 'front') {
        snap(count ? { [head]: 'mid' } : {}, t + (count ? `xem a[head] = ${a[head]}, queue không đổi.` : 'queue rỗng.'));
      } else snap({}, t + 'queue chỉ có put / get / front — bỏ qua.');
    });
    const items = []; for (let k = 0; k < count; k++) items.push(a[(head + k) % MAX]);
    snap({}, `Xong. Queue từ đầu đến cuối: ${items.join(' ') || '(rỗng)'} (head = ${head}, tail = ${tail}).`, [], true);
    return s;
  };

  /* Đệ quy (DSA07): mỗi ô là một khung (frame) trên call stack, ô bên phải cùng là đỉnh.
     fact: factorial(number) của slide; fib: F(n) của homework 01.3 (F(1) = F(2) = 1). */
  const callStackSnap = (s, frames, cls, msg, vars, end) => {
    const c = {}; frames.forEach((_, i) => { c[i] = 'cur'; });
    s.push({ vals: [...frames], cls: Object.assign(c, cls), ptr: frames.length ? { [frames.length - 1]: 'đỉnh' } : {}, vars, msg, end });
  };
  BUILD.fact = (A, value) => {
    const n = Math.min(Math.max(Math.round(value) || 1, 1), 12), s = [], frames = ['main'];
    let calls = 0, maxDepth = 0;
    const v = () => [['n', n], ['số lời gọi', calls], ['độ sâu', frames.length - 1], ['sâu nhất', maxDepth]];
    callStackSnap(s, frames, {}, `main gọi factorial(${n}). Mỗi lời gọi tạo một khung mới trên call stack.`, v());
    const call = (k) => {
      calls++; frames.push(`fact(${k})`); maxDepth = Math.max(maxDepth, frames.length - 1);
      const top = frames.length - 1;
      if (k === 1) {
        callStackSnap(s, frames, { [top]: 'mid' }, `factorial(1): number == 1 → BASE CASE, trả về 1, không gọi tiếp.`, v());
        frames[top] = 'fact(1)=1'; callStackSnap(s, frames, { [top]: 'found' }, `factorial(1) = 1. Khung bị xóa khỏi call stack, quay về khung bên dưới.`, v());
        frames.pop(); return 1;
      }
      callStackSnap(s, frames, { [top]: 'new' }, `factorial(${k}): ${k} ≠ 1 → cần factorial(${k - 1}) * ${k}. Khung này TẠM DỪNG, chờ kết quả.`, v());
      const r = call(k - 1) * k;
      frames[top] = `fact(${k})=${r}`;
      callStackSnap(s, frames, { [top]: 'found' }, `factorial(${k - 1}) trả về ${r / k} → factorial(${k}) = ${r / k} * ${k} = ${r}. Xóa khung.`, v());
      frames.pop(); return r;
    };
    const r = call(n);
    s.value = n;
    callStackSnap(s, frames, { 0: 'found' }, `Xong: factorial(${n}) = ${r}. ${calls} lời gọi, call stack sâu nhất ${maxDepth} khung → thời gian O(n), bộ nhớ O(n).`, v(), true);
    return s;
  };
  BUILD.fib = (A, value) => {
    const n = Math.min(Math.max(Math.round(value) || 1, 1), 7), s = [], frames = ['main'], times = {};
    let calls = 0;
    const v = () => [['n', n], ['số lời gọi', calls], ['độ sâu', frames.length - 1]];
    callStackSnap(s, frames, {}, `main gọi F(${n}). Để ý số lời gọi tăng nhanh thế nào.`, v());
    const call = (k) => {
      calls++; times[k] = (times[k] || 0) + 1; frames.push(`F(${k})`);
      const top = frames.length - 1;
      if (k <= 2) {
        frames[top] = `F(${k})=1`;
        callStackSnap(s, frames, { [top]: 'mid' }, `F(${k}): n == ${k} → BASE CASE, trả về 1.` + (times[k] > 1 ? ` (lần thứ ${times[k]} tính F(${k}))` : ''), v());
        frames.pop(); return 1;
      }
      callStackSnap(s, frames, { [top]: 'new' }, `F(${k}) = F(${k - 1}) + F(${k - 2}). Gọi F(${k - 1}) trước.` + (times[k] > 1 ? ` Đây là lần thứ ${times[k]} phải tính F(${k})!` : ''), v());
      const a = call(k - 1);
      callStackSnap(s, frames, { [top]: 'cur' }, `F(${k - 1}) = ${a}. Giờ gọi F(${k - 2}).`, v());
      const b = call(k - 2);
      frames[top] = `F(${k})=${a + b}`;
      callStackSnap(s, frames, { [top]: 'found' }, `F(${k}) = ${a} + ${b} = ${a + b}. Xóa khung.`, v());
      frames.pop(); return a + b;
    };
    const r = call(n);
    const rep = Object.keys(times).filter((k) => times[k] > 1).map((k) => `F(${k}) × ${times[k]}`).join(', ');
    s.value = n;
    callStackSnap(s, frames, { 0: 'found' }, `Xong: F(${n}) = ${r} sau ${calls} lời gọi.` + (rep ? ` Tính lặp lại: ${rep}.` : ''), v(), true);
    return s;
  };

  /* Quick sort (DSA08): partition hai con trỏ theo 5 bước của slide, pivot = phần tử cuối đoạn.
     partition = chỉ một lần phân hoạch cả mảng; quick = toàn bộ quick sort đệ quy. */
  const quickSteps = (A0, once) => {
    const a = [...A0], n = a.length, s = [], done = new Set();
    let comps = 0, swaps = 0, calls = 0;
    const cls = (lo, hi, extra) => {
      const c = {};
      for (let k = 0; k < n; k++) c[k] = done.has(k) ? 'found' : (k < lo || k > hi ? 'out' : '');
      return Object.assign(c, extra);
    };
    const v = (extra = []) => [...extra, ['so sánh', comps], ['hoán đổi', swaps], ['lần partition', calls]];
    s.push({ vals: [...a], cls: cls(0, n - 1, {}), ptr: {}, vars: v(), msg: once ? `Phân hoạch cả mảng một lần, pivot = phần tử cuối a[${n - 1}] = ${a[n - 1]}.` : 'Quick sort: phân hoạch, rồi gọi đệ quy cho mảng con bên trái và bên phải pivot.' });
    const part = (lo, hi) => {
      calls++;
      const pivot = hi; let left = lo, right = hi - 1;
      const P = (l, r) => { const p = { [pivot]: 'pivot' }; if (r >= lo) p[r] = 'right'; p[l] = l === r ? 'left·right' : (l === pivot ? 'left·pivot' : 'left'); return p; };
      s.push({ vals: [...a], cls: cls(lo, hi, { [pivot]: 'pivot' }), ptr: P(left, right), vars: v([['left', left], ['right', right], ['pivot', a[pivot]]]), msg: `Partition đoạn [${lo}..${hi}]: pivot = a[${pivot}] = ${a[pivot]}; left = ${left}, right = ${right}.` });
      for (;;) {
        while ((comps++, a[left] < a[pivot])) left++;
        s.push({ vals: [...a], cls: cls(lo, hi, { [pivot]: 'pivot', [left]: left === pivot ? 'pivot' : 'cur' }), ptr: P(left, right), vars: v([['left', left], ['right', right], ['pivot', a[pivot]]]), msg: `Bước 1: left dừng ở ${left} vì a[${left}] = ${a[left]} ≥ pivot ${a[pivot]}.` });
        while (right > left && (comps++, a[right] > a[pivot])) right--;
        s.push({ vals: [...a], cls: cls(lo, hi, { [pivot]: 'pivot', [left]: left === pivot ? 'pivot' : 'cur', ...(right > left ? { [right]: 'mid' } : {}) }), ptr: P(left, right), vars: v([['left', left], ['right', right], ['pivot', a[pivot]]]), msg: right > left ? `Bước 2: right dừng ở ${right} vì a[${right}] = ${a[right]} ≤ pivot.` : `Bước 2: right đã gặp left (right = ${right}) — dừng.` });
        if (left >= right) break;
        [a[left], a[right]] = [a[right], a[left]]; swaps++;
        s.push({ vals: [...a], cls: cls(lo, hi, { [pivot]: 'pivot', [left]: 'shift', [right]: 'shift' }), ptr: P(left, right), vars: v([['left', left], ['right', right], ['pivot', a[pivot]]]), msg: `Bước 3: left < right → đổi a[${left}] và a[${right}]. Tăng left, quay lại bước 1.` });
        left++;
      }
      if (left !== pivot) { [a[left], a[pivot]] = [a[pivot], a[left]]; swaps++; }
      done.add(left);
      s.push({ vals: [...a], cls: cls(lo, hi, { [left]: 'pivot' }), ptr: { [left]: 'pivot' }, vars: v([['trả về', left]]), msg: `Bước 5: left ≥ right → đổi a[${left}] với pivot. Pivot ${a[left]} đã đúng vị trí ${left}: bên trái ≤ ${a[left]}, bên phải ≥ ${a[left]}.` });
      return left;
    };
    const qs = (lo, hi) => {
      if (hi - lo <= 0) { if (hi === lo) done.add(lo); return; }
      const p = part(lo, hi);
      if (!once) { qs(lo, p - 1); qs(p + 1, hi); }
    };
    if (once) { if (n > 1) part(0, n - 1); } else qs(0, n - 1);
    const all = {}; a.forEach((_, k) => { all[k] = once ? (done.has(k) ? 'pivot' : '') : 'found'; });
    s.push({ vals: [...a], cls: all, ptr: {}, vars: v(), msg: once ? `Xong một lần partition: ${a.join(' ')}.` : `Xong: ${a.join(' ')} — ${calls} lần partition, ${comps} so sánh, ${swaps} hoán đổi.`, end: true });
    return s;
  };
  BUILD.partition = (A) => quickSteps(A, true);
  BUILD.quick = (A) => quickSteps(A, false);

  /* Danh sách liên kết đơn (DSA09): mỗi bước vẽ các node theo thứ tự từ HEAD.
     Bước có dạng { nodes:[{v, addr, next, cls, ptr}], side:{...node rời, label}, vars, msg }.
     Lệnh (data-ops): insertHead x, insertTail x, insertAt k x, deleteHead, deleteTail, deleteAt k, search x
     — vị trí k đếm từ 1 như Homework 01 của slide. */
  const parseLL = (text) => {
    const out = [];
    // tách theo dấu phẩy / chấm phẩy nằm ngoài ngoặc: "insertAt(2, 9), deleteHead"
    text.split(/[;,\n]+(?![^()]*\))/).forEach((part) => {
      const m = part.trim().match(/^(insertHead|insertTail|insertAt|deleteHead|deleteTail|deleteAt|search)\s*\(?\s*(-?\d+)?\s*[,\s]?\s*(-?\d+)?\s*\)?$/i);
      if (!m || out.length >= 20) return;
      const op = ['insertHead', 'insertTail', 'insertAt', 'deleteHead', 'deleteTail', 'deleteAt', 'search'].find((o) => o.toLowerCase() === m[1].toLowerCase());
      out.push({ op, a: m[2] === undefined ? undefined : Number(m[2]), b: m[3] === undefined ? undefined : Number(m[3]) });
    });
    return out;
  };
  const llName = (o) => o.op + (o.a === undefined ? '' : '(' + o.a + (o.b === undefined ? '' : ', ' + o.b) + ')');
  BUILD.ll = (A, _v, p) => {
    const s = [];
    let nextId = 0;
    const mkAddr = () => '0x' + (0x12e1 + (nextId++) * 0x3a7).toString(16);
    let list = A.slice(0, 10).map((v) => ({ v, addr: mkAddr() }));
    const view = (marks = {}, ptrs = {}) => list.map((n, i) => ({
      v: n.v, addr: n.addr,
      next: i + 1 < list.length ? list[i + 1].addr : 'NULL',
      cls: marks[i] || '',
      ptr: [i === 0 ? 'HEAD' : '', i === list.length - 1 ? 'TAIL' : '', ptrs[i] || ''].filter(Boolean).join('·')
    }));
    let steps = 0;
    const snap = (msg, opt = {}) => {
      const nodes = opt.nodes || view(opt.marks, opt.ptrs);
      if (opt.nextOverride) Object.entries(opt.nextOverride).forEach(([i, t]) => { if (nodes[i]) nodes[i].next = t; });
      s.push({ nodes, side: opt.side || null, vars: [['số node', list.length], ['head', list.length ? list[0].addr : 'NULL'], ['bước duyệt', steps], ...(opt.vars || [])], msg, end: opt.end });
    };
    snap(`Danh sách ban đầu có ${list.length} node${list.length ? ', HEAD = ' + list[0].v + ', TAIL = ' + list[list.length - 1].v : ' (head = NULL)'}. Lệnh: ${p.ops.map(llName).join(', ') || '(chưa có)'}.`);
    const walk = (t, upto, label, side) => {       // duyệt cur từ head tới node upto (chỉ số); side = node mới đang chờ
      for (let i = 0; i <= upto; i++) {
        steps++;
        snap(t + `cur = ${i === 0 ? 'head' : 'cur->next'} → node ${list[i].v} (${list[i].addr}).` + (i === upto && label ? ' ' + label : ''), { marks: { [i]: 'cur' }, ptrs: { [i]: 'cur' }, side });
      }
    };
    p.ops.forEach((o, k) => {
      const t = `Lệnh ${k + 1}/${p.ops.length} — ${llName(o)}: `;
      const n = list.length;
      if (o.op === 'insertHead' || o.op === 'insertTail' || o.op === 'insertAt') {
        const value = o.op === 'insertAt' ? o.b : o.a;
        if (value === undefined) return snap(t + 'thiếu giá trị cần chèn — bỏ qua.');
        let pos = o.op === 'insertHead' ? 1 : o.op === 'insertTail' ? n + 1 : o.a;
        if (pos < 1 || pos > n + 1) return snap(t + `vị trí k = ${pos} không hợp lệ (chỉ được 1..${n + 1}) — bỏ qua.`);
        const node = { v: value, addr: mkAddr() };
        snap(t + `Bước 1: malloc một node mới (${node.addr}) mang data = ${value}, next = NULL.`, { side: { v: value, addr: node.addr, next: 'NULL', cls: 'new', label: 'node mới' } });
        if (pos === 1) {
          snap(t + `Bước 2: node mới->next = head (${n ? list[0].addr : 'NULL'}).`, { side: { v: value, addr: node.addr, next: n ? list[0].addr : 'NULL', cls: 'new', label: 'node mới' }, marks: n ? { 0: 'mid' } : {} });
          list.unshift(node);
          snap(t + `Bước 3: head = node mới. Không cần duyệt → O(1).`, { marks: { 0: 'new' } });
          return;
        }
        if (pos === n + 1) {
          walk(t, n - 1, 'cur->next == NULL → đây là TAIL.', { v: value, addr: node.addr, next: 'NULL', cls: 'new', label: 'node mới' });
          snap(t + `Bước 2: TAIL->next = node mới (${node.addr}).`, { side: { v: value, addr: node.addr, next: 'NULL', cls: 'new', label: 'node mới' }, marks: { [n - 1]: 'mid' }, nextOverride: { [n - 1]: node.addr } });
          list.push(node);
          snap(t + `Bước 3: node mới trở thành TAIL. Phải duyệt ${n} node → O(n).`, { marks: { [n]: 'new' } });
          return;
        }
        walk(t, pos - 2, `Dừng ở node thứ ${pos - 1} — node đứng TRƯỚC vị trí chèn.`, { v: value, addr: node.addr, next: 'NULL', cls: 'new', label: 'node mới' });
        const after = list[pos - 1];
        snap(t + `Bước 2: node mới->next = cur->next (${after.addr}, node ${after.v}).`, { side: { v: value, addr: node.addr, next: after.addr, cls: 'new', label: 'node mới' }, marks: { [pos - 2]: 'cur', [pos - 1]: 'mid' }, ptrs: { [pos - 2]: 'cur' } });
        snap(t + `Bước 3: cur->next = node mới. (Làm ngược thứ tự bước 2–3 sẽ mất phần sau danh sách!)`, { side: { v: value, addr: node.addr, next: after.addr, cls: 'new', label: 'node mới' }, marks: { [pos - 2]: 'cur' }, ptrs: { [pos - 2]: 'cur' }, nextOverride: { [pos - 2]: node.addr } });
        list.splice(pos - 1, 0, node);
        snap(t + `Xong: ${value} là node thứ ${pos}.`, { marks: { [pos - 1]: 'new' } });
      } else if (o.op === 'deleteHead' || o.op === 'deleteTail' || o.op === 'deleteAt') {
        if (!n) return snap(t + 'danh sách rỗng (head == NULL) — không có gì để xóa.');
        const pos = o.op === 'deleteHead' ? 1 : o.op === 'deleteTail' ? n : o.a;
        if (pos === undefined || pos < 1 || pos > n) return snap(t + `vị trí k = ${pos} không hợp lệ (chỉ được 1..${n}) — bỏ qua.`);
        const victim = list[pos - 1];
        if (pos === 1) {
          snap(t + `Bước 1: head = head->next (${n > 1 ? list[1].addr : 'NULL'}). Giữ lại con trỏ tới node ${victim.v} để còn free.`, { marks: { 0: 'out' }, ptrs: { 0: 'temp' } });
          list.shift();
          snap(t + `Bước 2: free(node ${victim.v}). O(1).`, { side: { v: victim.v, addr: victim.addr, next: '—', cls: 'out', label: 'đã free' } });
          return;
        }
        walk(t, pos - 2, `Dừng ở node thứ ${pos - 1} — node đứng TRƯỚC node cần xóa.`);
        const after = pos < n ? list[pos].addr : 'NULL';
        snap(t + (pos === n ? `Bước 1: node trước TAIL->next = NULL, nó trở thành TAIL mới.` : `Bước 1: cur->next = node cần xóa->next (${after}).`), { marks: { [pos - 2]: 'cur', [pos - 1]: 'out' }, ptrs: { [pos - 2]: 'cur' }, nextOverride: { [pos - 2]: after } });
        list.splice(pos - 1, 1);
        snap(t + `Bước 2: free(node ${victim.v}). Đã duyệt ${pos - 1} node → O(n).`, { side: { v: victim.v, addr: victim.addr, next: '—', cls: 'out', label: 'đã free' } });
      } else if (o.op === 'search') {
        if (o.a === undefined) return snap(t + 'thiếu giá trị cần tìm — bỏ qua.');
        for (let i = 0; i < n; i++) {
          steps++;
          if (list[i].v === o.a) return snap(t + `node ${i + 1}: data == ${o.a} → tìm thấy ở vị trí ${i + 1}.`, { marks: { [i]: 'found' }, ptrs: { [i]: 'cur' } });
          snap(t + `node ${i + 1}: data = ${list[i].v} ≠ ${o.a} → cur = cur->next.`, { marks: { [i]: 'cur' }, ptrs: { [i]: 'cur' } });
        }
        snap(t + `cur == NULL → không tìm thấy ${o.a}.`);
      }
    });
    snap(`Xong. Danh sách: ${list.length ? list.map((x) => x.v).join(' → ') + ' → NULL' : 'rỗng (head = NULL)'}. Tổng số bước duyệt: ${steps}.`, { end: true });
    return s;
  };

  /* Cây nhị phân tìm kiếm (DSA10): mỗi bước vẽ cả cây bằng SVG.
     Bước có dạng { tree:{nodes:[{v,x,y,cls,lab}], edges:[{x1,y1,x2,y2,hot}], w, h}, vars, msg }.
     data-array = dãy chèn ban đầu (theo luật BST, bỏ số trùng).
     Lệnh (data-ops): insert x, search x, delete x (5 trường hợp của Practice 4), preorder / inorder / postorder / levelorder. */
  const parseBT = (text) => {
    const out = [];
    text.split(/[;,\n]+/).forEach((part) => {
      const m = part.trim().match(/^(insert|search|delete|inorder|preorder|postorder|levelorder|lnr|nlr|lrn)\s*\(?\s*(-?\d+)?\s*\)?$/i);
      if (!m || out.length >= 15) return;
      let op = m[1].toLowerCase();
      op = { lnr: 'inorder', nlr: 'preorder', lrn: 'postorder' }[op] || op;
      if (['insert', 'search', 'delete'].includes(op) && m[2] === undefined) return;
      out.push({ op, a: m[2] === undefined ? undefined : Number(m[2]) });
    });
    return out;
  };
  const btName = (o) => o.op + (o.a === undefined ? '' : '(' + o.a + ')');
  BUILD.bst = (A, _v, p) => {
    const s = [];
    let nid = 0, root = null, steps = 0;
    const mk = (v) => ({ v, l: null, r: null, id: nid++ });
    const count = (n) => (n ? 1 + count(n.l) + count(n.r) : 0);
    const height = (n) => (n ? 1 + Math.max(height(n.l), height(n.r)) : -1);
    const lnr = (n, o = []) => { if (n) { lnr(n.l, o); o.push(n.v); lnr(n.r, o); } return o; };
    const ins0 = (v) => {
      if (!root) { root = mk(v); return; }
      for (let c = root; ;) {
        if (v === c.v) return;
        const k = v < c.v ? 'l' : 'r';
        if (!c[k]) { c[k] = mk(v); return; }
        c = c[k];
      }
    };
    A.slice(0, 20).forEach(ins0);
    const layout = (marks = {}, labs = {}, hot = new Set()) => {
      const pos = new Map(), nodes = [], edges = [];
      let i = 0, maxD = 0;
      const place = (n, d) => { if (!n) return; place(n.l, d + 1); pos.set(n.id, { x: 30 + i * 46, y: 26 + d * 64 }); i++; maxD = Math.max(maxD, d); place(n.r, d + 1); };
      place(root, 0);
      const emit = (n) => {
        if (!n) return;
        const P = pos.get(n.id);
        [n.l, n.r].forEach((c) => { if (c) { const C = pos.get(c.id); edges.push({ x1: P.x, y1: P.y, x2: C.x, y2: C.y, hot: hot.has(c.id) }); } });
        nodes.push({ v: n.v, x: P.x, y: P.y, cls: marks[n.id] || '', lab: labs[n.id] || '' });
        emit(n.l); emit(n.r);
      };
      emit(root);
      return { nodes, edges, w: Math.max(60 + (i - 1) * 46, 140), h: 70 + maxD * 64 };
    };
    const snap = (msg, o = {}) => s.push({
      tree: layout(o.marks, o.labs, o.hot),
      vars: [['số nút', count(root)], ['chiều cao', height(root) < 0 ? '—' : height(root)], ['bước', steps], ...(o.vars || [])],
      msg, end: o.end
    });
    snap(`Cây BST dựng bằng cách chèn lần lượt ${A.slice(0, 20).join(', ') || '(rỗng)'}. Lệnh: ${p.ops.map(btName).join(', ') || '(chưa có)'}.`);
    const cmp = (x, v) => (x < v ? `${x} < ${v}` : `${x} > ${v}`);
    p.ops.forEach((o, k) => {
      const t = `Lệnh ${k + 1}/${p.ops.length} — ${btName(o)}: `;
      const x = o.a;
      if (o.op === 'insert' || o.op === 'search') {
        const isIns = o.op === 'insert';
        if (!root) {
          if (isIns) { root = mk(x); steps++; snap(t + `cây rỗng (root == NULL) → nút ${x} trở thành gốc.`, { marks: { [root.id]: 'new' } }); }
          else snap(t + 'cây rỗng → search trả về NULL.');
          return;
        }
        const hot = new Set([root.id]);
        for (let c = root, d = 1; ; d++) {
          steps++;
          if (x === c.v) {
            snap(t + (isIns ? `${x} == ${c.v} → đã có trong cây, không chèn trùng.` : `${x} == ${c.v} → tìm thấy sau ${d} lần so sánh, trả về địa chỉ nút này.`), { marks: { [c.id]: 'found' }, labs: { [c.id]: 'curr' }, hot });
            return;
          }
          const key = x < c.v ? 'l' : 'r', dir = key === 'l' ? 'trái' : 'phải';
          if (!c[key]) {
            if (!isIns) { snap(t + `${cmp(x, c.v)} nhưng con ${dir} = NULL → không tìm thấy, search trả về NULL. Đã so sánh ${d} lần.`, { marks: { [c.id]: 'cur' }, labs: { [c.id]: 'curr' }, hot }); return; }
            snap(t + `${cmp(x, c.v)} và con ${dir} = NULL → gắn nút mới vào chỗ trống này.`, { marks: { [c.id]: 'cur' }, labs: { [c.id]: 'curr' }, hot });
            c[key] = mk(x); hot.add(c[key].id);
            snap(t + `Đã chèn ${x} làm con ${dir} của ${c.v}. Đi qua ${d} nút → O(h).`, { marks: { [c[key].id]: 'new' }, labs: { [c[key].id]: 'mới' }, hot });
            return;
          }
          snap(t + `${cmp(x, c.v)} → đi sang ${dir}.`, { marks: { [c.id]: 'cur' }, labs: { [c.id]: 'curr' }, hot });
          c = c[key]; hot.add(c.id);
        }
      }
      if (o.op === 'delete') {
        let curr = root, prev = null;
        const hot = new Set();
        while (true) {
          if (!curr) { snap(t + `case 1: curr == NULL → không tìm thấy ${x}, cây giữ nguyên.`, { hot }); return; }
          hot.add(curr.id); steps++;
          const labs = { [curr.id]: 'curr' }; if (prev) labs[prev.id] = 'prev';
          if (curr.v === x) { snap(t + `curr->data == ${x} → tìm thấy. Xét xem thuộc trường hợp nào.`, { marks: { [curr.id]: 'out' }, labs, hot }); break; }
          snap(t + `${cmp(x, curr.v)} → prev = curr, curr = curr->${x < curr.v ? 'left' : 'right'}.`, { marks: { [curr.id]: 'cur' }, labs, hot });
          prev = curr; curr = x < curr.v ? curr.l : curr.r;
        }
        const side = !prev ? 'root' : prev.l === curr ? `prev->left (${prev.v})` : `prev->right (${prev.v})`;
        const relink = (child) => { if (!prev) root = child; else if (prev.l === curr) prev.l = child; else prev.r = child; };
        const labs = { [curr.id]: 'curr' }; if (prev) labs[prev.id] = 'prev';
        if (!curr.l && !curr.r) {
          relink(null);
          snap(t + `case 2: ${x} là lá (không có con) → ${side} = NULL rồi free(curr).`, prev ? { marks: { [prev.id]: 'cur' }, labs: { [prev.id]: 'prev' } } : {});
        } else if (!curr.l || !curr.r) {
          const ch = curr.l || curr.r;
          snap(t + `case 3: ${x} chỉ có 1 con (${ch.v}) → cho ${side} trỏ thẳng tới ${ch.v}.`, { marks: { [curr.id]: 'out', [ch.id]: 'mid' }, labs });
          relink(ch);
          snap(t + `Đã nối ${prev ? prev.v : 'root'} → ${ch.v} và free(curr). Cả nhánh ${ch.v} đi lên một tầng.`, { marks: { [ch.id]: 'new' } });
        } else if (!curr.r.l && !curr.r.r) {
          const r = curr.r;
          snap(t + `case 4: ${x} có 2 con, con phải ${r.v} là lá → chép ${r.v} lên curr rồi xóa lá ${r.v}.`, { marks: { [curr.id]: 'out', [r.id]: 'mid' }, labs });
          curr.v = r.v; curr.r = null;
          snap(t + `curr->data = ${r.v}, curr->right = NULL, free(lá). Cây vẫn đúng luật BST.`, { marks: { [curr.id]: 'new' } });
        } else {
          snap(t + `case 5: ${x} có 2 con và curr->right (${curr.r.v}) không phải lá → tìm nút NHỎ NHẤT của cây con phải: sang phải 1 lần rồi đi trái tới cùng.`, { marks: { [curr.id]: 'out', [curr.r.id]: 'cur' }, labs });
          let sp = curr, sc = curr.r;
          while (sc.l) { steps++; sp = sc; sc = sc.l; snap(t + `đi trái: ${sp.v} → ${sc.v}.`, { marks: { [curr.id]: 'out', [sc.id]: 'cur' }, labs: { [curr.id]: 'curr', [sc.id]: 's' } }); }
          snap(t + `${sc.v} là nút nhỏ nhất bên phải (không có con trái) → chép ${sc.v} lên curr.`, { marks: { [curr.id]: 'out', [sc.id]: 'mid' }, labs: { [curr.id]: 'curr', [sc.id]: 's' } });
          curr.v = sc.v;
          if (sp === curr) sp.r = sc.r; else sp.l = sc.r;
          snap(t + `Gỡ nút ${sc.v} cũ (nối cha của nó với con phải ${sc.r ? sc.r.v : 'NULL'}) rồi free. Cây vẫn đúng luật BST.`, { marks: { [curr.id]: 'new' } });
        }
        return;
      }
      // Các cách duyệt cây
      const names = { preorder: 'NLR (preorder)', inorder: 'LNR (inorder)', postorder: 'LRN (postorder)', levelorder: 'theo tầng (level order)' };
      if (!root) { snap(t + 'cây rỗng → không in gì.'); return; }
      const outv = [], done = {}, ids = [];
      if (o.op === 'levelorder') {
        const q = [root];
        while (q.length) { const n = q.shift(); ids.push([n, q.map((z) => z.v).concat([n.l, n.r].filter(Boolean).map((z) => z.v))]); if (n.l) q.push(n.l); if (n.r) q.push(n.r); }
      } else {
        const go = (n) => { if (!n) return; if (o.op === 'preorder') ids.push([n]); go(n.l); if (o.op === 'inorder') ids.push([n]); go(n.r); if (o.op === 'postorder') ids.push([n]); };
        go(root);
      }
      ids.forEach(([n, q]) => {
        steps++; outv.push(n.v);
        snap(t + `in ${n.v}.` + (o.op === 'levelorder' ? ` Hàng đợi sau khi thêm con: [${q.join(', ')}].` : ''), { marks: { ...done, [n.id]: 'cur' }, labs: { [n.id]: 'in' }, vars: [['đã in', outv.join(' ')]] });
        done[n.id] = 'visit';
      });
      snap(t + `Kết quả duyệt ${names[o.op]}: ${outv.join(' ')}.`, { marks: done, vars: [['đã in', outv.join(' ')]] });
    });
    snap(`Xong. Duyệt LNR (tăng dần): ${lnr(root).join(' ') || '(cây rỗng)'}. Tổng số bước: ${steps}.`, { end: true });
    return s;
  };

  // Các kiểu chạy tay cần mảng đã sắp xếp: mảng người dùng nhập sẽ được sắp xếp tự động
  const NEEDS_SORTED = { insert: 1, linear: 1, binary: 1 };

  $$('.stepper').forEach((box) => {
    const kind = box.dataset.stepper;
    let A = (box.dataset.array || '').split(',').filter(Boolean).map(Number);
    const hasOps = box.dataset.ops !== undefined;
    // data-params="value,index" — danh sách ô nhập; mặc định chỉ có value; "" = không có ô nào
    const params = (box.dataset.params ?? 'value').split(',').map((x) => x.trim()).filter(Boolean);
    const pLabel = { value: box.dataset.valueLabel || 'value', index: 'index' };
    box.innerHTML = `
      <p class="stepper__title">${esc(box.dataset.title || 'Chạy tay tương tác')}</p>
      <div class="stepper__head">
        ${params.map((name) => `<label>${esc(pLabel[name] || name)} =</label><input class="field" type="number" data-p="${esc(name)}" value="${esc(box.dataset[name] ?? '')}" aria-label="Giá trị ${esc(pLabel[name] || name)}">`).join('')}
        ${box.dataset.editable ? '<label style="margin-left:6px">mảng =</label><input class="field" data-arr style="width:min(100%,260px)" value="' + esc(A.join(', ')) + '" aria-label="Mảng (cách nhau bởi dấu phẩy)">' : ''}
        ${hasOps ? '<label>lệnh =</label><input class="field" data-ops style="width:min(100%,420px)" value="' + esc(box.dataset.ops) + '" aria-label="Chuỗi lệnh, ví dụ push 3, pop">' : ''}
        <button class="btn btn--secondary" type="button" data-act="run">Chạy lại</button>
        ${box.dataset.editable ? '<button class="btn btn--secondary" type="button" data-act="rand">Mảng ngẫu nhiên</button>' : ''}
      </div>
      <div class="arr" aria-hidden="true"></div>
      <div class="stepper__vars"></div>
      <p class="stepper__msg" aria-live="polite"></p>
      <div class="stepper__ctrl">
        <button class="btn btn--secondary" type="button" data-act="prev">← Bước trước</button>
        <button class="btn btn--primary" type="button" data-act="next">Bước tiếp →</button>
        <button class="btn btn--secondary" type="button" data-act="auto">Tự chạy</button>
        <span class="stepper__count" style="align-self:center;margin-left:6px;font-family:var(--font-mono);font-size:.75rem;color:var(--text-subtle)"></span>
      </div>`;
    const inputs = $$('input[data-p]', box), arrInput = $('[data-arr]', box);
    let steps = [], k = 0, timer = 0;
    const render = () => {
      const st = steps[k];
      if (st.tree) {                       // cây nhị phân: SVG node tròn + cạnh
        const T = st.tree;
        $('.arr', box).innerHTML = T.nodes.length ? `<svg class="bt" viewBox="0 0 ${T.w} ${T.h}" width="${T.w}" height="${T.h}" style="--w:${T.w}" role="img" aria-label="Sơ đồ cây">` +
          T.edges.map((e) => `<line class="${e.hot ? 'hot' : ''}" x1="${e.x1}" y1="${e.y1}" x2="${e.x2}" y2="${e.y2}"/>`).join('') +
          T.nodes.map((n) => `<g class="${n.cls}"><circle cx="${n.x}" cy="${n.y}" r="17"/><text x="${n.x}" y="${n.y}">${esc(n.v)}</text>${n.lab ? `<text class="bt__lab" x="${n.x}" y="${n.y + 28}">${esc(n.lab)}</text>` : ''}</g>`).join('') +
          '</svg>' : '<p class="bt__empty">root = NULL (cây rỗng)</p>';
      } else
      if (st.nodes) {                      // danh sách liên kết: node = [data | next] + mũi tên
        const node = (n) => `<div class="ll__n ${n.cls || ''}"><span class="ll__a">${esc(n.addr)}</span><span class="ll__box"><span class="ll__v">${esc(n.v)}</span><span class="ll__nx">${esc(n.next)}</span></span><span class="arr__p">${esc(n.ptr || n.label || '')}</span></div>`;
        $('.arr', box).innerHTML = `<div class="ll">${st.nodes.length ? st.nodes.map(node).join('<span class="ll__arrow">→</span>') + '<span class="ll__arrow">→</span><span class="ll__null">NULL</span>' : '<span class="ll__null">head = NULL</span>'}</div>` +
          (st.side ? `<div class="ll ll--side">${node(st.side)}</div>` : '');
      } else
      $('.arr', box).innerHTML = st.vals.map((v, i) => `
        <div class="arr__c ${st.cls[i] || ''}"><span class="arr__i">${i}</span><span class="arr__v">${v === null ? '' : v}</span><span class="arr__p">${st.ptr[i] || ''}</span></div>`).join('');
      $('.stepper__vars', box).innerHTML = st.vars.map(([a, b]) => `<span>${esc(a)} <b>${esc(b)}</b></span>`).join('');
      const msg = $('.stepper__msg', box);
      msg.textContent = st.msg;
      $('[data-act="prev"]', box).disabled = k === 0;
      $('[data-act="next"]', box).disabled = k === steps.length - 1;
      $('.stepper__count', box).textContent = `bước ${k + 1}/${steps.length}`;
    };
    const stop = () => { clearInterval(timer); timer = 0; $('[data-act="auto"]', box).textContent = 'Tự chạy'; };
    const run = () => {
      stop();
      if (arrInput) {
        const parsed = arrInput.value.split(/[,\s]+/).filter(Boolean).map(Number).filter(Number.isFinite).slice(0, 16);
        if (parsed.length) A = NEEDS_SORTED[kind] ? parsed.sort((a, b) => a - b) : parsed;
        arrInput.value = A.join(', ');
      }
      const p = {};
      inputs.forEach((el) => { const v = Number(el.value); p[el.dataset.p] = Number.isFinite(v) ? v : 0; });
      if (hasOps) { p.ops = (kind === 'll' ? parseLL : kind === 'bst' ? parseBT : parseOps)($('[data-ops]', box).value); p.max = Math.min(Math.max(Number(box.dataset.max) || 7, 1), 12); }
      steps = BUILD[kind](A, p.value ?? 0, p); k = 0;
      if (steps.value !== undefined && inputs[0]) inputs[0].value = steps.value;   // giá trị đã bị giới hạn (fact ≤ 12, fib ≤ 7)
      render();
    };
    box.addEventListener('click', (e) => {
      const act = e.target.closest('[data-act]'); if (!act) return;
      const a = act.dataset.act;
      if (a === 'run') run();
      if (a === 'rand' && arrInput) {
        const len = 6 + Math.floor(Math.random() * 4);
        arrInput.value = Array.from({ length: len }, () => Math.floor(Math.random() * 99) - 9).join(', ');
        run();
      }
      if (a === 'prev' && k > 0) { stop(); k--; render(); }
      if (a === 'next' && k < steps.length - 1) { stop(); k++; render(); }
      if (a === 'auto') {
        if (timer) return stop();
        if (k === steps.length - 1) { k = 0; render(); }
        act.textContent = 'Tạm dừng';
        timer = setInterval(() => { if (k >= steps.length - 1) return stop(); k++; render(); }, reduce ? 1400 : 1000);
      }
    });
    [...inputs, arrInput, $('[data-ops]', box)].forEach((el) => el && el.addEventListener('keydown', (e) => { if (e.key === 'Enter') run(); }));
    inputs.forEach((el) => el.addEventListener('change', run));
    run();
  });

  /* =========================================================
     4. Trắc nghiệm trong chương
     <div class="cq" data-answer="1" data-explain="..."> + .opt
     ========================================================= */
  const scoreEl = $('.cq-score span');
  let right = 0, answered = 0;
  $$('.cq').forEach((q) => {
    const ans = Number(q.dataset.answer);
    $$('.opt', q).forEach((b, i) => {
      b.type = 'button';
      b.addEventListener('click', () => {
        if (q.classList.contains('is-answered')) return;
        q.classList.add('is-answered');
        $$('.opt', q).forEach((o, j) => { o.disabled = true; if (j === ans) o.classList.add('is-right'); });
        if (i !== ans) b.classList.add('is-wrong'); else right++;
        answered++;
        const ex = $('.cq__ex', q);
        if (ex) ex.insertAdjacentText('afterbegin', i === ans ? 'Chính xác. ' : 'Chưa đúng. ');
        if (scoreEl) scoreEl.textContent = `Đúng ${right}/${answered} — còn ${$$('.cq').length - answered} câu`;
      });
    });
  });

  /* =========================================================
     5. Máy tính số bước: linear vs binary (trường hợp xấu nhất)
     ========================================================= */
  const fmtNum = (x) => x.toLocaleString('vi-VN', { maximumFractionDigits: 0 });
  // Số rất lớn: viết dạng 1,2 × 10^k
  const fmtBig = (x) => {
    if (!Number.isFinite(x)) return 'quá lớn';
    if (x < 1e15) return fmtNum(Math.round(x));
    const k = Math.floor(Math.log10(x));
    return (x / 10 ** k).toFixed(1).replace('.', ',') + ' × 10^' + k;
  };
  // Thời gian nếu 1 bước = 1 micro giây
  const fmtTime = (steps) => {
    const s = steps / 1e6;
    if (!Number.isFinite(s) || s > 3.15e7 * 1e6) return 'hơn 1 triệu năm';
    if (s < 1e-3) return 'dưới 1 mili giây';
    if (s < 1) return Math.round(s * 1000) + ' mili giây';
    if (s < 60) return s.toFixed(1).replace('.', ',') + ' giây';
    if (s < 3600) return Math.round(s / 60) + ' phút';
    if (s < 86400) return Math.round(s / 3600) + ' giờ';
    if (s < 3.15e7) return Math.round(s / 86400) + ' ngày';
    return fmtNum(Math.round(s / 3.15e7)) + ' năm';
  };
  const CALC = {
    // Linear vs binary search, trường hợp xấu nhất (chương 02)
    search(calc, n) {
      const lin = n, bin = Math.floor(Math.log2(n)) + 1;
      $('[data-out="lin"]', calc).textContent = fmtNum(lin);
      $('[data-out="bin"]', calc).textContent = fmtNum(bin);
      $('[data-bar="lin"]', calc).style.width = '100%';
      $('[data-bar="bin"]', calc).style.width = Math.max(0.4, (bin / lin) * 100) + '%';
      $('[data-out="ratio"]', calc).textContent = n > 1 ? `Binary search nhanh hơn khoảng ${fmtNum(Math.round(lin / bin))} lần.` : 'Với 1 phần tử, hai cách như nhau.';
    },
    // Tốc độ tăng của các hàm Big O (chương 03) — thanh vẽ theo thang log
    growth(calc, n) {
      const lg = Math.log2(n);
      const v = { o1: 1, log: Math.max(1, Math.ceil(lg)), n, nlog: n * Math.max(1, Math.ceil(lg)), n2: n * n, exp: 2 ** n };
      const top = Math.log10(1e18);
      Object.entries(v).forEach(([k, x]) => {
        const out = $(`[data-out="${k}"]`, calc), bar = $(`[data-bar="${k}"]`, calc);
        if (out) out.textContent = fmtBig(x);
        if (bar) bar.style.width = Math.max(0.6, Math.min(100, (Math.log10(Math.min(x, 1e18)) + 0.3) / (top + 0.3) * 100)) + '%';
      });
      $('[data-out="ratio"]', calc).textContent = `Nếu 1 bước mất 1 micro giây: O(n) xong trong ${fmtTime(n)}, O(n²) mất ${fmtTime(n * n)}, O(2ⁿ) mất ${fmtTime(2 ** n)}.`;
    }
  };
  $$('.calc').forEach((calc) => {
    const inp = $('input', calc), kind = calc.dataset.calc || 'search';
    const upd = () => {
      let n = Math.floor(Number(String(inp.value).replace(/[^\d]/g, '')));
      if (!Number.isFinite(n) || n < 1) n = 1;
      CALC[kind](calc, n);
    };
    inp.addEventListener('input', upd);
    $$('[data-n]', calc).forEach((b) => b.addEventListener('click', () => { inp.value = b.dataset.n; upd(); }));
    upd();
  });

  // Nút in trang (cheatsheet): <button data-print>
  $$('[data-print]').forEach((b) => b.addEventListener('click', () => window.print()));

  /* =========================================================
     6. Đánh dấu đã học + điểm sáng chương hiện tại ở sidebar
     ========================================================= */
  const doneBtn = $('.done-btn');
  if (doneBtn) {
    const slug = doneBtn.dataset.slug;
    doneBtn.addEventListener('click', () => progress.toggle(slug));
    progress.onChange(() => {
      const on = progress.has(slug);
      doneBtn.setAttribute('aria-pressed', String(on));
      doneBtn.textContent = on ? '✓ Đã học xong chương này' : 'Đánh dấu đã học xong';
      $$('.lesson__nav a[data-slug]').forEach((a) => {
        const num = $('.num', a);
        if (num) num.textContent = progress.has(a.dataset.slug) ? '✓' : num.dataset.num;
      });
    });
  }
})();
