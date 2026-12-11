/* =========================================================
   Dùng chung mọi trang: header, menu + tìm chương (Ctrl K),
   reveal khi cuộn, lưu tiến độ học (localStorage 'dsa:done')
   ========================================================= */
(function () {
  'use strict';
  document.documentElement.classList.remove('no-js');
  const $ = (s, r = document) => r.querySelector(s);
  const $$ = (s, r = document) => Array.from(r.querySelectorAll(s));
  // Bỏ dấu tiếng Việt để "tim kiem" khớp "tìm kiếm"
  const fold = (s) => s.normalize('NFD').replace(/[̀-ͯ]/g, '').replace(/đ/g, 'd').replace(/Đ/g, 'D').toLowerCase();

  /* ---------- Tiến độ ---------- */
  const KEY = 'dsa:done';
  const listeners = [];
  const read = () => { try { return new Set(JSON.parse(localStorage.getItem(KEY) || '[]')); } catch { return new Set(); } };
  let done = read();
  const progress = {
    has: (slug) => done.has(slug),
    size: () => done.size,
    toggle(slug) {
      done.has(slug) ? done.delete(slug) : done.add(slug);
      try { localStorage.setItem(KEY, JSON.stringify([...done])); } catch { /* chế độ riêng tư */ }
      listeners.forEach((f) => f());
    },
    onChange(f) { listeners.push(f); f(); }
  };

  /* ---------- Header đổi nền khi cuộn ---------- */
  const header = $('.site-header');
  if (header) {
    const onScroll = () => header.classList.toggle('is-scrolled', window.scrollY > 40);
    window.addEventListener('scroll', onScroll, { passive: true });
    onScroll();
  }

  /* ---------- Menu ---------- */
  const menuBtn = $('#menu-toggle'), menu = $('#menu'), search = $('#menu-search');
  if (menuBtn && menu) {
    const setMenu = (open) => {
      document.body.classList.toggle('menu-open', open);
      menuBtn.setAttribute('aria-expanded', String(open));
      menuBtn.setAttribute('aria-label', open ? 'Đóng menu' : 'Mở menu');
      menu.toggleAttribute('inert', !open);
      if (open && search) setTimeout(() => search.focus(), 60);
    };
    menu.setAttribute('inert', '');
    menuBtn.addEventListener('click', () => setMenu(!document.body.classList.contains('menu-open')));
    document.addEventListener('keydown', (e) => {
      if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'k') { e.preventDefault(); setMenu(true); }
      if (e.key === 'Escape' && document.body.classList.contains('menu-open')) { setMenu(false); menuBtn.focus(); }
    });
    $$('a', menu).forEach((a) => a.addEventListener('click', () => setMenu(false)));
    if (search) search.addEventListener('input', () => {
      const q = fold(search.value.trim());
      let shown = 0;
      $$('.menu__list li', menu).forEach((li) => {
        const hit = !q || fold(li.textContent + ' ' + (li.dataset.keywords || '')).includes(q);
        li.hidden = !hit; if (hit) shown++;
      });
      const empty = $('.menu__empty', menu); if (empty) empty.style.display = shown ? 'none' : 'block';
    });
  }

  /* ---------- Reveal khi cuộn ---------- */
  const io = new IntersectionObserver((es) => es.forEach((e) => {
    if (e.isIntersecting) { e.target.classList.add('is-visible'); io.unobserve(e.target); }
  }), { rootMargin: '0px 0px -8% 0px' });
  const observeReveal = (root = document) => $$('.reveal', root).forEach((el) => io.observe(el));
  observeReveal();

  /* ---------- Hỏi đáp (Giscus, chạy trên GitHub Discussions) ----------
     Lấy 4 giá trị dưới từ https://giscus.app sau khi repo đã bật Discussions.
     Để trống repoId → khung hỏi đáp bị gỡ khỏi trang (ví dụ khi mở bằng file://). */
  const GISCUS = { repo: 'nguyenhoanganh1811/on-thi-dsa', repoId: 'R_kgDOWPREkA', category: 'General', categoryId: 'DIC_kwDOWPREkM4DNNIN' };
  const ask = $('#hoi-dap');
  if (ask) {
    if (!GISCUS.repoId || location.protocol === 'file:') ask.remove();
    else {
      ask.hidden = false;
      const g = document.createElement('script');
      const attrs = {
        src: 'https://giscus.app/client.js', 'data-repo': GISCUS.repo, 'data-repo-id': GISCUS.repoId,
        'data-category': GISCUS.category, 'data-category-id': GISCUS.categoryId,
        'data-mapping': 'pathname', 'data-strict': '1', 'data-reactions-enabled': '1',
        'data-emit-metadata': '0', 'data-input-position': 'top', 'data-theme': 'transparent_dark',
        'data-lang': 'vi', 'data-loading': 'lazy', crossorigin: 'anonymous',
      };
      Object.entries(attrs).forEach(([k, v]) => g.setAttribute(k, v));
      g.async = true;
      $('.giscus', ask).after(g);
    }
  }

  window.DSA = { $, $$, fold, progress, observeReveal };
})();
