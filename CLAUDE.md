# CLAUDE.md — Website ôn thi cuối kì DSA

Hướng dẫn cho Claude khi làm việc trong dự án này. Đọc kỹ trước khi viết code hoặc nội dung.

---

## 1. Tổng quan dự án

**Mục tiêu:** Website tiếng Việt giúp sinh viên ôn thi cuối kì môn **Thực hành Cấu trúc dữ liệu & Giải thuật (DSA)** — Khoa Toán-Tin, ĐH KHTN (HCMUS). Website phải dạy **đầy đủ, chi tiết, đúng với nội dung trên lớp**, đủ để một sinh viên chỉ học từ website vẫn làm được bài thi.

**Đối tượng:** Sinh viên năm 1–2, đã học Cơ sở lập trình (C, con trỏ, mảng, chuỗi, hàm). Người đọc đang ôn thi gấp: cần đọc nhanh, nắm ý chính, có code mẫu chạy được và bài tập tự kiểm tra.

**Ngôn ngữ:**
- Toàn bộ nội dung hiển thị: **tiếng Việt có dấu**. Thuật ngữ chuyên ngành giữ tiếng Anh kèm tiếng Việt lần đầu xuất hiện, ví dụ: "Ngăn xếp (Stack)", "Tìm kiếm nhị phân (Binary Search)".
- Code mẫu: **ngôn ngữ C** (bắt buộc — môn học chỉ chấp nhận C). Không dùng C++ STL, Python hay Java trong code mẫu chính.
- Tên biến, tên hàm trong code: tiếng Anh. Chú thích trong code: tiếng Việt.

---

## 2. Nguồn nội dung (source of truth)

Tài liệu gốc nằm trong [DSA/](DSA/):

| File | Chủ đề |
|---|---|
| `DSA01 - GIỚI THIỆU CHUNG + MẢNG.pdf` | Giới thiệu môn, mảng: đọc / tìm / chèn / xóa |
| `DSA02 - Binary Search.pdf` | Mảng có thứ tự (Ordered Array), Linear search cải tiến, Binary search, đếm số bước |
| `DSA03 - Big O.pdf` | Big O notation, các hàm hỗ trợ (sinh mảng ngẫu nhiên, swap, average) |
| `DSA04 - BUBBLE SORT.pdf` | Bubble sort |
| `DSA05 - SORT ALGORITHMS.pdf` | Selection sort, Insertion sort (so sánh các thuật toán sắp xếp) |
| `DSA06 - STACKS & QUEUES.pdf` | Stack, Queue |
| `DSA07 - RECURSION.pdf` | Đệ quy |
| `DSA08 - QUICK SORT.pdf` | Quick sort, partition |
| `DSA09 - LINKED LIST.pdf` | Cấu trúc Node, Linked List: reading / searching / insertion / deletion |
| `DSA10 - BINARY TREE.pdf` | Cây nhị phân (Binary Tree / BST) |
| `arrayinout.c`, `stringinout.c` | Code mẫu nhập/xuất mảng, chuỗi của giảng viên — chuẩn văn phong code |

Giáo trình tham khảo của môn: *A Common-Sense Guide to Data Structures and Algorithms* (Jay Wengrow); *Cấu trúc dữ liệu và giải thuật* (Phạm Thế Bảo).

**Quy tắc khi dùng tài liệu:**
- **Luôn đọc PDF tương ứng trước khi viết nội dung một chương.** DSA01–03 trích được text bằng `pdftotext -enc UTF-8 -layout` (phải có `-enc UTF-8`, nếu không sẽ mất dấu). DSA04–10 là bản scan/ảnh, không trích được text, và máy chưa có công cụ render trang PDF (`pdftoppm`) → cần cài công cụ render hoặc hỏi người dùng trước khi viết các chương này.
- Dùng đúng tên biến của slide trong phần giải thích (ví dụ DSA02: `array`, `value`, `lowerBound`, `upperBound`, `midPoint`).
- Bám sát cách trình bày của bài giảng: thứ tự bước, tên gọi, pseudocode, cách đếm số bước. Nếu bài giảng định nghĩa thuật toán theo kiểu "Bước 1 / Bước 2", giữ nguyên cấu trúc đó.
- Được phép **bổ sung** để giải thích kỹ hơn (ví dụ trực quan, bẫy hay gặp, độ phức tạp), nhưng **không được mâu thuẫn** với bài giảng. Nếu kiến thức chuẩn khác với slide, ghi chú rõ: "Theo slide lớp: … / Cách hiểu phổ biến: …".
- Không bịa đề thi, không bịa thông tin về quy chế thi. Đề luyện tập phải ghi rõ là "đề tự soạn".
- Không đưa thông tin cá nhân (email trợ giảng, MSSV, tên sinh viên trong ví dụ của slide) lên website.

---

## 3. Cấu trúc nội dung (sitemap)

```
index.html                      Trang chủ — hero, carousel mô phỏng, danh sách chương, demo, bảng Big O, lộ trình, quiz
chuong/<slug>.html              Trang bài học từng chương
de-thi-thu.html                 2 đề thi thử tự soạn: đồng hồ 90 phút, 10 câu trắc nghiệm chấm tự động, 3 bài lập trình C + thang điểm tự chấm (assets/js/exam.js)
cheatsheet.html                 Tóm tắt 10 chương + bảng Big O, bản in nền trắng 2 cột (~3 trang A4)
```

Slug (tiếng Việt không dấu, gạch nối) — đã dùng trong link ở trang chủ, giữ nguyên: `mang`, `tim-kiem-nhi-phan`, `big-o`, `bubble-sort`, `sap-xep`, `stack-queue`, `de-quy`, `quick-sort`, `danh-sach-lien-ket`, `cay-nhi-phan`.

Trang mẫu chuẩn: [chuong/tim-kiem-nhi-phan.html](chuong/tim-kiem-nhi-phan.html) — các chương sau sao chép cấu trúc, class và component của trang này.

### Khuôn mẫu bắt buộc cho mỗi trang chương

Mỗi chương **phải** có đủ các phần sau, theo đúng thứ tự:

1. **Tóm tắt 30 giây** — 3–5 gạch đầu dòng, phải nhớ gì để đi thi.
2. **Khái niệm** — định nghĩa, hình minh họa, và **nhiều ví dụ thực tế** (tối thiểu 3 ví dụ đời thường / ứng dụng thật cho mỗi khái niệm chính, ví dụ: từ điển, danh bạ, xếp hàng, hoàn tác Ctrl+Z…).
3. **Thao tác / Thuật toán** — với mỗi thao tác (Read, Search, Insert, Delete, Sort…):
   - Mô tả theo bước (giống slide).
   - Pseudocode.
   - Code C hoàn chỉnh, biên dịch được (xem mục 6).
   - Chạy tay (trace) trên một ví dụ cụ thể, từng bước, có bảng trạng thái mảng/stack/con trỏ.
   - Visualizer tương tác (nếu là thuật toán).
4. **Độ phức tạp** — best / average / worst (thời gian) + bộ nhớ, giải thích *tại sao*, cách đếm số bước như trong DSA03.
5. **Bẫy hay gặp khi thi** — lỗi off-by-one, quên cập nhật `n`, quên `free`, con trỏ `NULL`, điều kiện dừng đệ quy…
6. **Bài tập** — bài tập tại lớp và bài về nhà của slide (giữ nguyên đề + test case), thêm bài tự luyện và tối thiểu 5 câu trắc nghiệm. Mỗi bài có gợi ý ẩn và lời giải ẩn (code C đã biên dịch và chạy đúng test case).
7. **Giải đáp thắc mắc — BẮT BUỘC sau MỌI bài tập/khối bài tập, dù nhỏ hay lớn** (kể cả sau "Thử nhanh", sau mỗi bài tại lớp, bài về nhà, phần trắc nghiệm). Là khối hỏi–đáp (accordion `.faq`) gồm 2–5 câu hỏi sinh viên hay thắc mắc thật sự khi làm bài đó (lỗi biên dịch, test case sai, vì sao chọn cách này, trường hợp biên…) kèm câu trả lời đầy đủ. Không được bỏ qua.
8. **Liên kết** — chương trước / chương sau.

---

## 4. Tech stack

Website **tĩnh, HTML/CSS/JS thuần**, không build step, không framework — mở trực tiếp `index.html` bằng trình duyệt là chạy (kể cả qua `file://`), deploy được lên GitHub Pages / Netlify bằng cách upload nguyên thư mục.

- **HTML:** mỗi trang một file `.html`, ngữ nghĩa, `lang="vi"`. Header, menu, footer giống nhau giữa các trang (sao chép từ trang mẫu).
- **CSS:** [assets/css/style.css](assets/css/style.css) (design tokens + component dùng chung, trang chủ) và [assets/css/chapter.css](assets/css/chapter.css) (layout trang bài học, callout, code block, trace, bài tập, FAQ). Không dùng Tailwind/Bootstrap.
- **JS:** vanilla, không thư viện. [assets/js/hero.js](assets/js/hero.js) (cảnh hero vẽ bằng canvas), [assets/js/main.js](assets/js/main.js) (trang chủ), [assets/js/chapter.js](assets/js/chapter.js) (trang chương: TOC, highlight code C, nút copy, quiz, stepper chạy tay, đánh dấu đã học).
- **Không dùng `fetch()` để nạp nội dung** — `file://` sẽ chặn. Nội dung nằm thẳng trong HTML.
- **Font:** Google Fonts (Fraunces, Inter, JetBrains Mono, subset `vietnamese`).
- **Lưu tiến độ:** `localStorage`, khóa `dsa:done` (mảng slug chương đã học) — dùng chung giữa trang chủ và trang chương.

### Lệnh

```bash
python tools/make-chapter.py [slug]    # sinh chuong/<slug>.html (và de-thi-thu.html, cheatsheet.html ở gốc) từ content/<slug>.html + content/code/*.c (bỏ slug = sinh tất cả)
node tools/check-c.mjs                 # trích mọi khối code C có data-check trong chuong/*.html và *.html ở gốc, biên dịch bằng MSVC (cl /W4) và chạy test case trong tools/c-tests.json
node tools/shot.mjs 1440 900 out.png [url]   # chụp toàn trang bằng Chrome headless (CDP) để so sánh thiết kế
EVAL="return ..." node tools/shot.mjs ...    # chạy JS (async) trên trang trước khi chụp, in kết quả JSON — dùng để test stepper/quiz
```

**Quy trình nội dung chương (quan trọng):**
- `chuong/*.html` là file **sinh ra** — không sửa tay. Sửa `content/<slug>.html` (chỉ phần thân bài, đầu file có khối `<!-- description / meta / jump -->`) rồi chạy lại `make-chapter.py`. Header, menu, sidebar, footer lấy từ khuôn trong `tools/make-chapter.py`.
- Code C hoàn chỉnh đặt ở `content/code/<tiền tố>_*.c` và nhúng bằng `<pre data-lang="c" data-src="ten.c"></pre>`; công cụ tự chèn code đã escape và thêm `data-check`.
- Test trong `tools/c-tests.json`: `"out"` (so khớp nguyên văn, chỉ bỏ khoảng trắng cuối dòng) hoặc `"match"` (mảng regex JS, cờ `m`, cho chương trình dùng số ngẫu nhiên). Chương trình phải trả về exit 0.
- Stepper: `data-stepper="<kiểu>"` với các kiểu trong `BUILD` của `chapter.js` (insert, linear, binary, search, insertAt, deleteAt, bubble, selection, insertion, stack, queue, cqueue, fact, fib, partition, quick, ll, bst…), `data-params` (ô nhập; `""` = không có), `data-editable="1"` (cho nhập mảng + nút Mảng ngẫu nhiên). Kiểu stack/queue/cqueue dùng `data-ops="push 3, pop"` (ô nhập chuỗi lệnh: push/pop/peek, put/get/front, nhận cả `Put(-5)`) và `data-max` (số ô, mặc định 7). Kiểu fact/fib vẽ call stack, nhận `data-params="value"` + `data-value`, tự giới hạn n (fact ≤ 12, fib ≤ 7). Kiểu partition (một lần phân hoạch) / quick (cả quick sort đệ quy) dùng partition 5 bước của DSA08, pivot = phần tử cuối, nhận `data-array` + `data-editable="1"`. Kiểu ll (danh sách liên kết đơn, DSA09) vẽ node `[data | next]` + mũi tên, nhận `data-array` (danh sách ban đầu) + `data-ops` với lệnh insertHead x, insertTail x, insertAt k x, deleteHead, deleteTail, deleteAt k, search x (k đếm từ 1). Kiểu bst (cây tìm kiếm nhị phân, DSA10) vẽ cây bằng SVG, nhận `data-array` (dãy chèn sẵn theo luật BST, bỏ số trùng) + `data-ops` với lệnh insert x, search x, delete x (5 trường hợp của Practice 4, nút thay thế = nhỏ nhất của cây con phải), preorder / inorder / postorder / levelorder.
- Slide scan (DSA04–10): render bằng PyMuPDF (`pip install pymupdf`), trang scan cần xoay −90°.
- `assets/js/common.js`: header, menu tìm chương (Ctrl K), lưu tiến độ — dùng chung trang chủ và trang chương.
- Trang gốc `de-thi-thu.html`, `cheatsheet.html` cũng sinh từ `content/` bằng `make-chapter.py` (danh sách `EXTRAS`); khối khai báo có thêm `links:` (menu "Trên trang này", dạng `id | Tên ; id | Tên`), `cta:` (`#id | Nhãn`), `js:` (script riêng, ví dụ `exam.js`), `body_class:`.
- Đề thi thử: `<div class="exam" data-exam="de1" data-minutes="90" data-points-a="4">` chứa `.exam-bar` (đồng hồ), câu `.xq[data-answer]` với `.opt` và `.xq__ex`, nút `[data-act=submit]`, `.rubric` gồm `input[data-pts]`, `.exam-total`. Trạng thái lưu ở localStorage `dsa:exam:<id>`. Code đáp án đặt ở `content/code/de1_*.c`, `de2_*.c`, có test trong `c-tests.json`. Đề là **đề tự soạn**, luôn ghi rõ trên trang.
- Hỏi đáp: mọi trang sinh từ `content/` có `<section id="hoi-dap" hidden>` (Giscus, GitHub Discussions). Cấu hình ở hằng `GISCUS` trong `assets/js/common.js`; để trống `repoId` hoặc mở bằng `file://` thì khung bị gỡ khỏi trang (không vào mục lục).
- Deploy: GitHub Pages, nhánh `main`, thư mục gốc (`.nojekyll`). `.gitignore` loại `DSA/`, `DSA.zip`, PDF và ảnh tham khảo Shopify — không bỏ các dòng này.
- Cheatsheet: thẻ `.cs-card` trong `.cs-grid`; nút `[data-print]` gọi `window.print()`. Bản in dùng `@media print` cuối `chapter.css` (đổi token sang nền trắng; `.page-cheatsheet` in 2 cột).

- Trình biên dịch có trên máy: **MSVC** (Visual Studio 2026 Community, `cl.exe`) — cũng là công cụ lớp học dùng. Chưa có gcc.
- Chrome ở `C:/Program Files/Google/Chrome/Application/chrome.exe` (dùng cho screenshot).

### Cấu trúc thư mục

```
index.html
chuong/*.html            trang bài học (trang mẫu: tim-kiem-nhi-phan.html)
assets/css/              style.css, chapter.css
assets/js/               hero.js, main.js, chapter.js
tools/                   check-c.mjs, c-tests.json, shot.mjs
DSA/                     tài liệu gốc — KHÔNG sửa, KHÔNG deploy
```

### Component trang chương (class CSS)

`.callout` (`--tip` Mẹo thi, `--warn` Bẫy hay gặp, `--exam` Hay ra thi, `--info`), `.real` (thẻ ví dụ thực tế), `pre.code[data-lang="c"]` (tự tô màu + nút Copy; thêm `data-check="ten.c"` để công cụ kiểm tra biên dịch), `.trace` (bảng chạy tay), `.stepper` (chạy tay tương tác), `.exercise` (đề + `details.hint` + `details.solution`), `.faq` (giải đáp thắc mắc — bắt buộc sau mỗi bài tập), `.quiz` (trắc nghiệm, đáp án trong `data-answer`).

---

## 5. Design system

Phong cách lấy cảm hứng từ ảnh tham chiếu [www.shopify.com_editions_spring2026.png](www.shopify.com_editions_spring2026.png): **editorial, tối, sang trọng, nhiều khoảng thở**, kiểu một "ấn phẩm" hơn là một trang tài liệu. Chỉ học **tinh thần thiết kế** — không dùng logo, tên, ảnh, hay copy văn bản của Shopify.

### 5.1 Đặc điểm cần tái hiện từ ảnh tham chiếu

- **Nền gần như đen** phủ toàn trang; nội dung sáng nổi trên nền tối.
- **Hero toàn màn hình** với ảnh nền dạng tranh vẽ / painterly, mờ sương, tông xanh rêu – tím lavender – hồng nhạt, chuyển dần (gradient) xuống đen ở mép dưới.
- **Chữ display cực lớn** ở giữa hero, mảnh, màu trắng, có cảm giác "nghệ thuật" (serif hoặc italic thanh lịch), đè lên ảnh.
- **Header mỏng, cố định**: logo + tên nhỏ bên trái; bên phải là **nút pill trắng chữ đen** (CTA chính) — ở đây là "Bắt đầu ôn tập".
- Dưới hero: **câu dẫn ngắn** chữ nhỏ, rồi **lưới danh mục 2 cột** dạng danh sách chữ trắng nhỏ, đều nhau, ngăn cách bằng hairline — ở đây là danh sách 10 chương.
- Các section sau: **khoảng trống dọc rất lớn**, nội dung tập trung, card nền xám rất tối bo góc nhẹ đặt giữa; có thể có thanh/khối phụ mờ ở hai bên (carousel/peek).
- Tổng thể ít màu, gần như đơn sắc; màu chỉ xuất hiện trong ảnh và điểm nhấn nhỏ.

### 5.2 Màu (design tokens)

```css
:root {
  --bg:            #0A0A0A;  /* nền trang */
  --bg-elevated:   #141414;  /* card, code block */
  --bg-hover:      #1C1C1C;
  --border:        #262626;  /* hairline */
  --border-strong: #3A3A3A;

  --text:          #F5F5F2;  /* chữ chính, trắng ngà */
  --text-muted:    #A3A3A0;  /* chữ phụ */
  --text-subtle:   #6B6B68;  /* caption, metadata */

  --accent:        #C9F27B;  /* xanh lá chồi — điểm nhấn, link, focus ring */
  --accent-2:      #B9A6F0;  /* lavender — nhấn phụ, tag */
  --accent-3:      #F2B8C6;  /* hồng sương — highlight trong visualizer */

  /* trạng thái trong visualizer */
  --viz-compare:   #B9A6F0;
  --viz-swap:      #F2B8C6;
  --viz-sorted:    #C9F27B;
  --viz-pivot:     #F5D27A;

  /* callout */
  --info:    #7FB3F2;
  --warn:    #F5D27A;
  --danger:  #F28B82;
  --success: #C9F27B;
}
```

- Chỉ chế độ tối là chính. Trang `/cheatsheet` có bản in nền trắng.
- Tương phản chữ/nền đạt **WCAG AA** tối thiểu (chữ thường ≥ 4.5:1). `--text-subtle` chỉ dùng cho chữ ≥ 14px không quan trọng.

### 5.3 Typography

- **Display (hero, tiêu đề chương):** serif thanh lịch hỗ trợ tiếng Việt — `Fraunces` hoặc `Playfair Display` (Google Fonts, subset `vietnamese`). Dùng italic cho từ nhấn.
- **UI & nội dung:** `Inter` (subset `vietnamese`).
- **Code:** `JetBrains Mono`.
- Thang chữ (fluid, dùng `clamp`):
  - Hero display: `clamp(4rem, 12vw, 11rem)`, weight 300, letter-spacing `-0.03em`, line-height 0.9
  - H1: `clamp(2.5rem, 5vw, 4.5rem)`
  - H2: `clamp(1.75rem, 3vw, 2.5rem)`
  - H3: `1.375rem`
  - Body: `1.0625rem`, line-height 1.7, độ dài dòng tối đa `68ch`
  - Small / nav / label: `0.8125rem`, có thể uppercase + letter-spacing `0.08em`
- Kiểm tra dấu tiếng Việt hiển thị đúng ở mọi font (ể, ỗ, ự, ằ…). Không để chữ display bị cắt dấu do line-height quá thấp — tăng `padding-top` nếu cần.

### 5.4 Layout & spacing

- Lưới 12 cột, `max-width: 1280px`; nội dung bài học cột giữa `max-width: 760px`.
- Thang spacing 4px: 4, 8, 12, 16, 24, 32, 48, 64, 96, 128, 192.
- Khoảng cách giữa các section lớn ở trang chủ: **128–192px**. Trong bài học: 64–96px giữa các phần.
- Bo góc: card `16px`, code block `12px`, nút pill `999px`.
- Đường kẻ: hairline 1px `--border`; không dùng shadow nặng — dùng nền `--bg-elevated` để tạo tầng.

### 5.5 Component

- **Header:** cao 64px, nền trong suốt trên hero → chuyển `rgba(10,10,10,0.7)` + `backdrop-filter: blur(12px)` khi cuộn. Trái: logo chữ "DSA" + "Ôn thi cuối kì". Phải: ô tìm kiếm (⌘K / Ctrl K) + nút pill trắng "Bắt đầu ôn tập".
- **Hero trang chủ:** ảnh painterly tự tạo/tự vẽ hoặc gradient + noise SVG (không lấy ảnh có bản quyền). Chữ display lớn, ví dụ *"Thuật toán"* với một từ italic. Dưới cùng là gradient về `--bg`.
- **Lưới chương:** 2 cột (mobile 1 cột), mỗi dòng: số thứ tự mảnh `01` + tên chương + mũi tên → khi hover; hairline giữa các dòng; hiển thị ✓ nếu đã học.
- **Card chương:** nền `--bg-elevated`, ảnh/illus nhỏ phía trên, tiêu đề serif, mô tả 2 dòng, thanh tiến độ mảnh.
- **Sidebar bài học:** trái — mục lục các chương; phải — TOC của trang hiện tại, sticky, highlight mục đang đọc.
- **CodeBlock:** tiêu đề tên file, nút Copy, đánh số dòng, có thể highlight dòng. Tab "Pseudocode | C" khi có cả hai.
- **Callout:** 4 loại `info` / `tip` ("Mẹo thi") / `warn` ("Bẫy hay gặp") / `exam` ("Hay ra thi") — viền trái 2px màu tương ứng, nền `--bg-elevated`.
- **Trace table:** bảng từng bước, ô thay đổi được tô `--viz-swap`, có nút "Bước trước / Bước sau".
- **Quiz:** từng câu một, chọn đáp án → hiện đúng/sai + giải thích; lưu điểm vào localStorage.
- **Nút:** primary = pill trắng chữ đen; secondary = pill viền `--border-strong` chữ trắng; ghost = chữ + mũi tên.

### 5.6 Visualizer

- Mỗi thuật toán có visualizer: mảng dạng cột/ô, linked list dạng node + mũi tên, stack/queue dạng khối, cây dạng node tròn, đệ quy dạng cây lời gọi + call stack.
- Điều khiển: Play / Pause / Bước tiếp / Bước lùi / Reset / thanh tốc độ / nhập mảng tùy ý / nút "Mảng ngẫu nhiên".
- Hiển thị song song: **dòng code C đang chạy được highlight** + biến hiện tại (`i`, `j`, `low`, `high`, `mid`, `pivot`, `head`…) + bộ đếm số bước / số phép so sánh / số lần hoán đổi.
- Logic sinh các bước viết thuần TS trong `lib/algorithms/`, tách khỏi UI, có unit test so kết quả với thuật toán chuẩn.

### 5.7 Chuyển động

- Tinh tế, chậm: reveal khi cuộn (fade + translateY 16px, 600ms, `cubic-bezier(0.22, 1, 0.36, 1)`).
- Hero: parallax nhẹ ảnh nền khi cuộn.
- Tôn trọng `prefers-reduced-motion`: tắt parallax và animation tự chạy.

### 5.8 Responsive & accessibility

- Mobile-first; breakpoint `sm 640 / md 768 / lg 1024 / xl 1280`. Visualizer trên mobile cho phép cuộn ngang, nút điều khiển ≥ 44px.
- HTML ngữ nghĩa, `lang="vi"`, điều hướng bàn phím đầy đủ, focus ring `--accent`, `alt` cho mọi ảnh, visualizer có mô tả text của bước hiện tại (`aria-live="polite"`).

---

## 6. Quy chuẩn code C mẫu

Theo đúng quy định bài tập của môn (DSA01) và văn phong file mẫu `arrayinout.c`:

1. Thứ tự trong file: **thư viện / hằng (`#define`) → các hàm con xử lý → hàm `main`**.
2. **Mọi hàm, mọi bước quan trọng phải có chú thích tiếng Việt.** Dùng `/* ... */` cho khối, `//` cho dòng.
3. Chuẩn C11, chỉ dùng `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<stdbool.h>`, `<time.h>` khi cần.
4. Mảng tĩnh dùng `#define SIZE 100`; truyền kích thước `n` qua tham số (con trỏ `int *n` nếu hàm thay đổi kích thước).
5. Linked list / tree: định nghĩa `struct Node`, cấp phát bằng `malloc`, luôn kiểm tra `NULL`, có hàm giải phóng bộ nhớ.
6. Không dùng `gets()` trong code mẫu mới (giải thích lý do trong chương chuỗi; dùng `fgets`).
7. Mỗi code mẫu kèm `main` minh họa và **output mẫu** ngay bên dưới.
8. Mọi khối code C hoàn chỉnh phải có `data-check` và qua được `node tools/check-c.mjs` (MSVC `/W4`, không cảnh báo) cùng test case của slide. Code phải chạy được trên cả Visual Studio lẫn gcc: thêm `#define _CRT_SECURE_NO_WARNINGS` ở dòng đầu khi dùng `scanf`, không dùng `gets`/`gets_s`.

Ví dụ khung:

```c
#include <stdio.h>

#define SIZE 100

/* Tìm kiếm nhị phân trên mảng đã sắp xếp tăng dần.
   Trả về chỉ số của value, hoặc -1 nếu không tìm thấy. */
int binarySearch(int a[], int n, int value) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;   // tránh tràn số khi low + high lớn
        if (a[mid] == value) return mid;    // tìm thấy
        if (a[mid] < value) low = mid + 1;  // bỏ nửa trái
        else high = mid - 1;                // bỏ nửa phải
    }
    return -1;
}

int main() {
    int a[SIZE] = {-1, 3, 12, 27, 36, 100};
    int n = 6;
    printf("Vị trí của 27: %d\n", binarySearch(a, n, 27));
    return 0;
}
```

---

## 7. Quy tắc viết nội dung

- Giọng văn: thân thiện, rõ ràng, như một anh/chị khóa trên giảng lại. Câu ngắn. Không sáo rỗng.
- Mỗi khái niệm trừu tượng phải có **ví dụ số cụ thể**, **hình/visualizer** và **nhiều ví dụ thực tế** (đời sống + ứng dụng phần mềm thật).
- **Sau mỗi bài tập (nhỏ hay lớn) luôn có khối "Giải đáp thắc mắc"** — xem §3 mục 7.
- Big O luôn kèm giải thích bằng cách **đếm bước** (phong cách Wengrow / DSA03), không chỉ ghi kết quả.
- Đánh dấu rõ nội dung **"Hay ra thi"** và **"Bẫy hay gặp"**.
- Bảng độ phức tạp tổng hợp (trang chủ `#big-o` và `cheatsheet.html`) phải khớp số liệu với mục "Độ phức tạp" của từng chương — sửa một chỗ thì sửa cả ba.
- Khi chưa đọc được nội dung một slide (ảnh mờ, thiếu trang), hỏi người dùng thay vì đoán.

---

## 8. Quy trình làm việc cho Claude

1. Trước khi viết một chương: đọc PDF gốc tương ứng trong `DSA/`, liệt kê các ý chính của slide, rồi mới soạn MDX theo khuôn mẫu ở mục 3.
2. Trước khi làm UI: đối chiếu với ảnh tham chiếu và token ở mục 5; không tự thêm màu/font ngoài hệ thống.
3. Sau khi thay đổi: chạy `node tools/check-c.mjs`, chụp trang bằng `node tools/shot.mjs` ở 1440px và 430px, xem ảnh, kiểm tra console không có lỗi JS.
4. Trạng thái: trang chủ, 10 chương, đề thi thử, cheatsheet đều đã xong. Sửa nội dung thì sửa `content/` rồi sinh lại; số liệu Big O ở trang chủ, cheatsheet và mục "Độ phức tạp" của từng chương phải khớp nhau.
5. Không sửa hay xóa file trong `DSA/`. Không commit `DSA.zip` hoặc PDF lên repo công khai (tài liệu của giảng viên).
