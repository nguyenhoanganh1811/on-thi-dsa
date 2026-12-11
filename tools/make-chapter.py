# -*- coding: utf-8 -*-
"""Sinh trang chương tĩnh chuong/<slug>.html từ content/<slug>.html.

Nội dung (content/<slug>.html) = các <section> của bài viết, mở đầu bằng khối khai báo:

    <!--
    description: mô tả trang (thẻ meta)
    meta: Chương 02 · Tuần 02 | Đọc khoảng 40 phút | ...
    jump: id-muc-chinh | Tên mục chính (hiện trong menu "Trong chương này")
    -->

Khung (header, menu, hero, sidebar, mục lục, nút đã học, chương trước/sau, footer)
được sinh ở đây để mọi trang giống hệt nhau.

Trang gốc (EXTRAS: de-thi-thu, cheatsheet) dùng cùng khuôn; khối khai báo có thêm
    links: id | Tên ; id | Tên     (menu "Trên trang này")
    cta: #id | Nhãn                 (nút trắng ở header)
    js: exam.js                     (script riêng của trang, trong assets/js/)
    body_class: page-cheatsheet

Dùng:  python tools/make-chapter.py            (sinh tất cả chương + trang gốc có trong content/)
       python tools/make-chapter.py big-o      (chỉ một chương)
"""
import html, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# (số, slug, tên, tiêu đề hero có <em>, từ khóa tìm kiếm)
CHAPTERS = [
    ("01", "mang", "Mảng", "<em>Mảng</em>", "array read search insert delete doc chen xoa"),
    ("02", "tim-kiem-nhi-phan", "Tìm kiếm nhị phân", "Tìm kiếm <em>nhị phân</em>", "binary search ordered array mang co thu tu linear"),
    ("03", "big-o", "Big O", "Big <em>O</em>", "big o do phuc tap complexity dem buoc"),
    ("04", "bubble-sort", "Bubble sort", "Bubble <em>sort</em>", "bubble sort noi bot sap xep"),
    ("05", "sap-xep", "Thuật toán sắp xếp", "Thuật toán <em>sắp xếp</em>", "selection insertion sort sap xep chon chen"),
    ("06", "stack-queue", "Stack &amp; Queue", "Stack <em>&amp; Queue</em>", "stack queue ngan xep hang doi lifo fifo push pop"),
    ("07", "de-quy", "Đệ quy", "Đệ <em>quy</em>", "recursion de quy base case call stack"),
    ("08", "quick-sort", "Quick sort", "Quick <em>sort</em>", "quick sort partition pivot phan hoach"),
    ("09", "danh-sach-lien-ket", "Danh sách liên kết", "Danh sách <em>liên kết</em>", "linked list node con tro danh sach lien ket"),
    ("10", "cay-nhi-phan", "Cây nhị phân", "Cây <em>nhị phân</em>", "binary tree bst cay nhi phan inorder preorder postorder"),
]

FAVICON = ("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Crect width='32' height='32' rx='8' fill='%230a0a0a'/%3E"
           "%3Cg fill='%23fff'%3E%3Ccircle cx='16' cy='9' r='3.5'/%3E%3Ccircle cx='9' cy='22' r='3.5'/%3E%3Ccircle cx='23' cy='22' r='3.5'/%3E%3C/g%3E"
           "%3Cpath d='M16 9 9 22M16 9l7 13' stroke='%23fff' stroke-width='1.6'/%3E%3C/svg%3E")


def strip_tags(s):
    return html.unescape(re.sub(r"<[^>]+>", "", s))


def inline_code(body):
    """<pre data-lang="c" data-src="ten.c"></pre>  →  chèn nội dung content/code/ten.c (đã escape)
    và gắn data-check="ten.c" để tools/check-c.mjs biên dịch + chạy test."""
    def repl(m):
        attrs, name = m.group(1), m.group(2)
        code = open(os.path.join(ROOT, "content", "code", name), encoding="utf-8").read().rstrip()
        return f'<pre{attrs} data-check="{name}"><code>{html.escape(code, quote=False)}</code></pre>'
    return re.sub(r'<pre([^>]*?)\s+data-src="([^"]+)"\s*></pre>', repl, body)


# Trang ở thư mục gốc (không phải chương): (slug, tên ngắn, tiêu đề hero có <em>, nhãn trên đường dẫn)
EXTRAS = [
    ("de-thi-thu", "Đề thi thử", "Đề thi <em>thử</em>", "Đề thi thử"),
    ("cheatsheet", "Cheatsheet", "Tóm tắt <em>một trang</em>", "Cheatsheet"),
]


def read_content(slug):
    src = open(os.path.join(ROOT, "content", slug + ".html"), encoding="utf-8").read()
    m = re.match(r"\s*<!--(.*?)-->", src, re.S)
    if not m:
        raise SystemExit(f"content/{slug}.html thiếu khối khai báo <!-- ... -->")
    meta = dict(line.split(":", 1) for line in m.group(1).strip().splitlines() if ":" in line)
    meta = {k.strip(): v.strip() for k, v in meta.items()}
    return meta, inline_code(src[m.end():].strip("\n"))


def render(ctx):
    """Khuôn chung. P = tiền tố đường dẫn tới gốc site ("../" cho chuong/, "" cho trang gốc),
    C = tiền tố tới thư mục chuong/ ("" cho chuong/, "chuong/" cho trang gốc)."""
    P, C, slug = ctx["P"], ctx["C"], ctx["slug"]
    meta = ctx["meta"]
    meta_spans = "\n".join(f"          <span>{s.strip()}</span>" for s in meta.get("meta", "").split("|") if s.strip())
    menu_items = "\n".join(
        f'      <li data-keywords="{kw}"><a href="{C}{s}.html"><span class="num">{n}</span>{t}</a></li>'
        for n, s, t, _, kw in CHAPTERS)
    menu_items += "\n" + "\n".join(
        f'      <li data-keywords="{kw}"><a href="{P}{s}.html"><span class="num">{n}</span>{t}</a></li>'
        for n, s, t, kw in (("✎", "de-thi-thu", "Đề thi thử", "de thi thu exam bam gio"),
                            ("≡", "cheatsheet", "Cheatsheet", "cheatsheet tom tat in")))
    side_items = "\n".join(
        f'            <li><a href="{C}{s}.html" data-slug="{s}"{" aria-current=\"page\"" if s == slug else ""}>'
        f'<span class="num" data-num="{n}">{n}</span>{t}</a></li>'
        for n, s, t, _, _ in CHAPTERS)
    page_links = "\n".join(f'      <li><a href="#{i}"><span class="num">→</span>{t}</a></li>' for i, t in ctx["page_links"])
    cta_href, cta_label = ctx["cta"]
    extra_js = "".join(f'\n  <script src="{P}assets/js/{j}"></script>' for j in ctx.get("js", []))
    return f"""<!DOCTYPE html>
<!-- File được sinh bởi tools/make-chapter.py từ content/{slug}.html — sửa nội dung ở content/, rồi chạy lại script. -->
<html lang="vi" class="no-js">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <title>{ctx["title"]} — DSA Ôn thi</title>
  <meta name="description" content="{html.escape(meta.get('description', ''), quote=True)}">
  <meta name="theme-color" content="#0a0a0a">
  <meta property="og:type" content="article">
  <meta property="og:site_name" content="DSA Ôn thi">
  <meta property="og:title" content="{ctx["title"]} — DSA Ôn thi">
  <meta property="og:description" content="{html.escape(meta.get('description', ''), quote=True)}">
  <link rel="icon" href="{FAVICON}">
  <link rel="preconnect" href="https://fonts.googleapis.com">
  <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
  <link href="https://fonts.googleapis.com/css2?family=Fraunces:ital,opsz,wght@0,9..144,300;0,9..144,400;1,9..144,300&family=Inter:wght@400;500;600&family=JetBrains+Mono:wght@400;500&display=swap&subset=vietnamese" rel="stylesheet">
  <link rel="stylesheet" href="{P}assets/css/style.css">
  <link rel="stylesheet" href="{P}assets/css/chapter.css">
</head>
<body class="{ctx.get("body_class", "")}">
  <a class="skip-link" href="#noi-dung">Bỏ qua tới nội dung</a>

  <header class="site-header">
    <div class="site-header__inner">
      <a class="brand" href="{P}index.html" aria-label="DSA Ôn thi — trang chủ">
        <svg class="brand__mark" viewBox="0 0 26 26" aria-hidden="true">
          <path d="M13 6.5 6.5 19M13 6.5 19.5 19" stroke="#fff" stroke-width="1.6" fill="none"/>
          <circle cx="13" cy="6.5" r="3.6" fill="#fff"/><circle cx="6.5" cy="19" r="3.6" fill="#fff"/><circle cx="19.5" cy="19" r="3.6" fill="#fff"/>
        </svg>
        <span><span class="brand__name">DSA Ôn thi</span><span class="brand__sub">Cuối kì · 2026</span></span>
      </a>
      <div class="site-header__actions">
        <a class="btn btn--primary" href="{cta_href}">{cta_label}</a>
        <button class="icon-btn" id="menu-toggle" type="button" aria-controls="menu" aria-expanded="false" aria-label="Mở menu"><span class="menu-icon" aria-hidden="true"></span></button>
      </div>
    </div>
  </header>

  <div class="menu" id="menu" role="dialog" aria-modal="true" aria-label="Danh mục và tìm kiếm">
    <label class="sr-only" for="menu-search">Tìm chương</label>
    <input class="menu__search" id="menu-search" type="search" placeholder="Tìm chương, thuật toán… (Ctrl K)" autocomplete="off">
    <p class="menu__label">Các chương</p>
    <ul class="menu__list">
{menu_items}
    </ul>
    <p class="menu__empty">Không tìm thấy chương phù hợp.</p>
    <p class="menu__label">{ctx["page_label"]}</p>
    <ul class="menu__list">
{page_links}
    </ul>
  </div>

  <main id="main">
    <section class="hero ch-hero" aria-labelledby="ch-title">
      <canvas class="hero__canvas hero__canvas--back" aria-hidden="true"></canvas>
      <canvas class="hero__canvas hero__canvas--front" aria-hidden="true"></canvas>
      <div class="hero__content">
        <ol class="crumbs" aria-label="Đường dẫn">
          <li><a href="{P}index.html">Trang chủ</a></li>
{ctx["crumbs"]}
        </ol>
        <h1 class="ch-title" id="ch-title">{ctx["title_html"]}</h1>
        <div class="ch-meta">
{meta_spans}
        </div>
      </div>
    </section>

    <div class="lesson" id="noi-dung">
      <nav class="lesson__nav" aria-label="Các chương">
        <div class="sticky">
          <p class="side-label">Các chương</p>
          <ol>
{side_items}
          </ol>
        </div>
      </nav>

      <article class="article">
        <details class="toc-mobile"><summary>Mục lục trang</summary><ol></ol></details>

{ctx["body"]}

        <section class="ask" id="hoi-dap" hidden>
          <h2 data-toc="Hỏi đáp">Hỏi đáp cùng mọi người</h2>
          <p>Chưa hiểu chỗ nào, hay muốn góp một cách giải khác? Đăng nhập GitHub rồi đặt câu hỏi ở đây. Ai đã hiểu thì trả lời giúp nhau.</p>
          <div class="giscus"></div>
        </section>

{ctx["end"]}
      </article>

      <aside class="lesson__toc" aria-label="Mục lục trang">
        <div class="sticky">
          <p class="side-label">{ctx["page_label"]}</p>
          <ol></ol>
        </div>
      </aside>
    </div>
  </main>

  <footer class="site-footer">
    <div class="container site-footer__inner">
      <p style="margin:0">DSA Ôn thi — tài liệu ôn tập do sinh viên tự soạn, bám theo nội dung môn Thực hành CTDL &amp; GT.</p>
      <nav aria-label="Liên kết cuối trang">
        <a href="{P}index.html#chuong">Các chương</a>
        <a href="{P}de-thi-thu.html">Đề thi thử</a>
        <a href="{P}cheatsheet.html">Cheatsheet</a>
        <a href="{P}index.html#big-o">Big O</a>
      </nav>
    </div>
  </footer>

  <script src="{P}assets/js/common.js"></script>
  <script src="{P}assets/js/hero.js"></script>
  <script src="{P}assets/js/chapter.js"></script>{extra_js}
</body>
</html>
"""


def write(path, page):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(page)
    print("đã sinh", os.path.relpath(path, ROOT))


def build(idx):
    num, slug, name, title_html, _ = CHAPTERS[idx]
    meta, body = read_content(slug)
    jump_id, jump_name = [x.strip() for x in meta.get("jump", "tom-tat | Tóm tắt").split("|", 1)]

    # mục bài về nhà: id khác nhau giữa các chương (bai-ve-nha, bai-tap-nha, bai-tap-tong-hop…) → lấy từ nội dung
    hm = re.search(r'<section id="(bai-(?!tap-lop")[a-z-]+)">\s*<h2 data-toc="([^"]+)"', body)
    hw = (hm.group(1), hm.group(2)) if hm else ("bai-tap-lop", "Bài tập")

    pager = []
    if idx > 0:
        p = CHAPTERS[idx - 1]
        pager.append(f'          <a href="{p[1]}.html"><small>← Chương trước</small><span>{p[0]} · {p[2]}</span></a>')
    else:
        pager.append('          <a href="../index.html#chuong"><small>← Quay lại</small><span>Danh sách chương</span></a>')
    if idx < len(CHAPTERS) - 1:
        q = CHAPTERS[idx + 1]
        pager.append(f'          <a class="next" href="{q[1]}.html"><small>Chương sau →</small><span>{q[0]} · {q[2]}</span></a>')
    else:
        pager.append('          <a class="next" href="../de-thi-thu.html"><small>Tổng ôn →</small><span>Làm đề thi thử</span></a>')
    end = f"""        <div class="done-box">
          <p>Đã nắm chắc chương này?</p>
          <button class="btn btn--secondary done-btn" type="button" data-slug="{slug}" aria-pressed="false">Đánh dấu đã học xong</button>
        </div>
        <nav class="pager lesson-end" aria-label="Chương trước và sau">
{chr(10).join(pager)}
        </nav>"""
    page = render(dict(
        P="../", C="", slug=slug, meta=meta, body=body, end=end,
        title=f"Chương {num} · {strip_tags(name)}", title_html=title_html,
        crumbs=f'          <li><a href="../index.html#chuong">Các chương</a></li>\n          <li aria-current="page">Chương {num}</li>',
        cta=("#bai-tap-lop", "Làm bài tập"), page_label="Trong chương này",
        page_links=[(jump_id, jump_name), ("bai-tap-lop", "Bài tập tại lớp"), hw, ("trac-nghiem", "Trắc nghiệm")]))
    write(os.path.join(ROOT, "chuong", slug + ".html"), page)


def build_extra(slug, name, title_html, crumb):
    meta, body = read_content(slug)
    # meta "links: id | Tên ; id | Tên" → menu "Trên trang này"; "cta: #id | Nhãn" → nút trắng ở header
    links = [tuple(x.strip() for x in part.split("|", 1)) for part in meta.get("links", "").split(";") if "|" in part]
    cta = tuple(x.strip() for x in meta.get("cta", "#noi-dung | Bắt đầu").split("|", 1))
    other = [e for e in EXTRAS if e[0] != slug][0]
    end = f"""        <nav class="pager lesson-end" aria-label="Trang liên quan">
          <a href="index.html#chuong"><small>← Ôn lại</small><span>Danh sách chương</span></a>
          <a class="next" href="{other[0]}.html"><small>Xem thêm →</small><span>{other[1]}</span></a>
        </nav>"""
    page = render(dict(
        P="", C="chuong/", slug=slug, meta=meta, body=body, end=end,
        title=name, title_html=title_html,
        crumbs=f'          <li aria-current="page">{crumb}</li>',
        cta=cta, page_label="Trên trang này", page_links=links,
        js=[j.strip() for j in meta.get("js", "").split(",") if j.strip()],
        body_class=meta.get("body_class", "")))
    write(os.path.join(ROOT, slug + ".html"), page)


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    want = sys.argv[1:]
    for i, c in enumerate(CHAPTERS):
        if os.path.exists(os.path.join(ROOT, "content", c[1] + ".html")) and (not want or c[1] in want):
            build(i)
    for e in EXTRAS:
        if os.path.exists(os.path.join(ROOT, "content", e[0] + ".html")) and (not want or e[0] in want):
            build_extra(*e)
