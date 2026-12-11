# DSA Ôn thi

Website ôn thi cuối kì môn Thực hành Cấu trúc dữ liệu & Giải thuật: 10 chương giải thích bằng C, mô phỏng chạy tay, bảng Big O, 2 đề thi thử tự soạn có bấm giờ, cheatsheet để in, và khung hỏi đáp (Giscus).

Website tĩnh, HTML/CSS/JS thuần, không cần build. Mở `index.html` bằng trình duyệt là chạy.

## Sửa nội dung

- Nội dung chương nằm ở `content/<slug>.html`, code C ở `content/code/`. Không sửa tay `chuong/*.html`.
- Sinh lại trang: `python tools/make-chapter.py`
- Kiểm tra toàn bộ code C (cần MSVC): `node tools/check-c.mjs`
- Đưa thay đổi lên web: `git add -A`, `git commit -m "..."`, `git push`. GitHub Pages tự cập nhật sau khoảng 1 phút.

## Khung hỏi đáp

Điền `repo`, `repoId`, `categoryId` lấy từ https://giscus.app vào đầu phần "Hỏi đáp" trong `assets/js/common.js`. Để trống thì khung hỏi đáp tự ẩn.
