/* =========================================================
   Đề thi thử: đồng hồ đếm ngược, chấm trắc nghiệm, thang điểm tự chấm.
   Mỗi đề là <div class="exam" data-exam="de1" data-minutes="90">, trạng thái lưu ở
   localStorage "dsa:exam:<id>" để tải lại trang không mất bài.
     .exam-bar            thanh đồng hồ (sticky): .exam-bar__time, [data-act=start|reset]
     .xq[data-answer]     câu trắc nghiệm, đáp án đánh số từ 0; .opt = lựa chọn; .xq__ex = giải thích
     [data-act=submit]    nộp phần trắc nghiệm; .exam-score = điểm phần A
     .rubric input[data-pts]  tiêu chí tự chấm phần lập trình
     .exam-total          tổng điểm
   ========================================================= */
(function () {
  const $ = (s, r = document) => r.querySelector(s);
  const $$ = (s, r = document) => [...r.querySelectorAll(s)];
  const load = (k, d) => { try { return JSON.parse(localStorage.getItem(k)) || d; } catch (e) { return d; } };
  const fmtPts = (x) => (Math.round(x * 100) / 100).toLocaleString('vi-VN');
  const fmtTime = (s) => String(Math.floor(s / 60)).padStart(2, '0') + ':' + String(s % 60).padStart(2, '0');

  $$('.exam').forEach((exam) => {
    const key = 'dsa:exam:' + exam.dataset.exam;
    const total = (Number(exam.dataset.minutes) || 90) * 60;
    const st = Object.assign({ answers: {}, submitted: false, remaining: total, running: false, endAt: 0, rubric: {} }, load(key, {}));
    const save = () => { try { localStorage.setItem(key, JSON.stringify(st)); } catch (e) { /* chế độ riêng tư: bỏ qua */ } };
    const qs = $$('.xq', exam);
    const perQ = Number(exam.dataset.pointsA || 4) / (qs.length || 1);

    /* ---------- Đồng hồ ---------- */
    const timeEl = $('.exam-bar__time', exam), startBtn = $('[data-act="start"]', exam), resetBtn = $('[data-act="reset"]', exam), msg = $('.exam-bar__msg', exam);
    const left = () => (st.running ? Math.max(0, Math.round((st.endAt - Date.now()) / 1000)) : st.remaining);
    const paint = () => {
      const r = left();
      if (st.running && r === 0) {                       // hết giờ: dừng và tự nộp phần trắc nghiệm
        st.running = false; st.remaining = 0; save();
        if (!st.submitted) submit();
        msg.textContent = 'Hết giờ! Phần trắc nghiệm đã được nộp tự động. Dừng viết code và tự chấm phần lập trình.';
      }
      timeEl.textContent = fmtTime(r);
      exam.classList.toggle('is-running', st.running);
      exam.classList.toggle('is-low', r > 0 && r <= 600);
      startBtn.textContent = st.running ? 'Tạm dừng' : r === 0 ? 'Hết giờ' : r === total ? 'Bắt đầu làm bài' : 'Làm tiếp';
      startBtn.disabled = r === 0;
    };
    startBtn.addEventListener('click', () => {
      if (st.running) { st.remaining = left(); st.running = false; msg.textContent = 'Đang tạm dừng. Thi thật thì không dừng được đâu nhé.'; }
      else { st.endAt = Date.now() + left() * 1000; st.running = true; msg.textContent = 'Đang làm bài. Đồng hồ vẫn chạy khi bạn tải lại trang.'; }
      save(); paint();
    });
    let armed = 0;                                        // bấm 2 lần mới đặt lại, tránh lỡ tay
    resetBtn.addEventListener('click', () => {
      if (!armed) {
        resetBtn.textContent = 'Bấm lần nữa để xóa bài';
        armed = setTimeout(() => { armed = 0; resetBtn.textContent = 'Làm lại từ đầu'; }, 3000);
        return;
      }
      clearTimeout(armed); armed = 0; resetBtn.textContent = 'Làm lại từ đầu';
      Object.assign(st, { answers: {}, submitted: false, remaining: total, running: false, endAt: 0, rubric: {} });
      save();
      qs.forEach((q) => { q.classList.remove('is-graded'); $$('.opt', q).forEach((o) => { o.disabled = false; o.classList.remove('is-picked', 'is-right', 'is-wrong'); }); const p = $('.xq__verdict', q); if (p) p.remove(); });
      $$('.rubric input', exam).forEach((c) => { c.checked = false; });
      msg.textContent = 'Đã xóa bài làm. Bấm "Bắt đầu làm bài" khi sẵn sàng.';
      sum(); paint();
    });

    /* ---------- Trắc nghiệm ---------- */
    const scoreEl = $('.exam-score', exam), submitBtn = $('[data-act="submit"]', exam);
    qs.forEach((q, qi) => {
      $$('.opt', q).forEach((b, i) => {
        b.type = 'button';
        b.addEventListener('click', () => {
          if (st.submitted) return;
          st.answers[qi] = i; save();
          $$('.opt', q).forEach((o, j) => o.classList.toggle('is-picked', j === i));
          scoreEl.textContent = `Đã chọn ${Object.keys(st.answers).length}/${qs.length} câu.`;
        });
      });
    });
    let scoreA = 0;
    const submit = () => {
      st.submitted = true; save();
      let right = 0;
      qs.forEach((q, qi) => {
        const ans = Number(q.dataset.answer), pick = st.answers[qi];
        q.classList.add('is-graded');
        $$('.opt', q).forEach((o, j) => {
          o.disabled = true;
          o.classList.toggle('is-picked', j === pick);
          if (j === ans) o.classList.add('is-right');
          else if (j === pick) o.classList.add('is-wrong');
        });
        if (pick === ans) right++;
        if (!$('.xq__verdict', q)) {
          const v = document.createElement('p');
          v.className = 'xq__verdict';
          v.textContent = pick === undefined ? 'Bỏ trống.' : pick === ans ? 'Đúng.' : 'Sai.';
          $('.xq__ex', q).before(v);
        }
      });
      scoreA = right * perQ;
      scoreEl.textContent = `Đúng ${right}/${qs.length} câu → ${fmtPts(scoreA)} điểm. Đọc giải thích dưới mỗi câu.`;
      submitBtn.disabled = true;
      sum();
    };
    submitBtn.addEventListener('click', () => {
      const missing = qs.length - Object.keys(st.answers).length;
      if (missing && !submitBtn.dataset.confirm) {
        submitBtn.dataset.confirm = '1';
        submitBtn.textContent = `Còn ${missing} câu bỏ trống — bấm lần nữa để nộp`;
        return;
      }
      submit();
    });

    /* ---------- Tự chấm phần lập trình + tổng điểm ---------- */
    const totalEl = $('.exam-total', exam);
    const sum = () => {
      const b = $$('.rubric input', exam).reduce((s, c) => s + (c.checked ? Number(c.dataset.pts) : 0), 0);
      if (!st.submitted) { scoreA = 0; submitBtn.disabled = false; submitBtn.textContent = 'Nộp phần trắc nghiệm'; delete submitBtn.dataset.confirm; }
      totalEl.innerHTML = `Phần A: <b>${st.submitted ? fmtPts(scoreA) : '—'}</b> · Phần B: <b>${fmtPts(b)}</b> · Tổng: <b>${fmtPts(scoreA + b)}/10</b>` +
        (st.submitted ? '' : ' <span>(nộp phần trắc nghiệm để tính phần A)</span>');
      $$('.rubric', exam).forEach((r) => {
        const s = $$('input', r).reduce((t, c) => t + (c.checked ? Number(c.dataset.pts) : 0), 0);
        const out = $('.rubric__sum', r);
        if (out) out.textContent = fmtPts(s) + ' / ' + fmtPts($$('input', r).reduce((t, c) => t + Number(c.dataset.pts), 0)) + ' điểm';
      });
    };
    $$('.rubric input', exam).forEach((c, i) => {
      c.checked = !!st.rubric[i];
      c.addEventListener('change', () => { st.rubric[i] = c.checked; save(); sum(); });
    });

    // Khôi phục bài đang làm
    qs.forEach((q, qi) => { if (st.answers[qi] !== undefined) $$('.opt', q)[st.answers[qi]].classList.add('is-picked'); });
    if (st.submitted) submit();
    else if (Object.keys(st.answers).length) scoreEl.textContent = `Đã chọn ${Object.keys(st.answers).length}/${qs.length} câu.`;
    sum(); paint();
    setInterval(() => { if (st.running) paint(); }, 1000);
  });
})();
