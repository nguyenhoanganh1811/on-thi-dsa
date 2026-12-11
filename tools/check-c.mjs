// Kiểm tra mọi khối code C có data-check trong chuong/*.html và *.html ở thư mục gốc:
// trích code -> biên dịch bằng MSVC (cl /W4 /WX) -> chạy test case trong tools/c-tests.json
// Dùng: node tools/check-c.mjs
import { readFileSync, readdirSync, writeFileSync, mkdirSync, existsSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { tmpdir } from 'node:os';

const root = join(dirname(fileURLToPath(import.meta.url)), '..');
const tests = JSON.parse(readFileSync(join(root, 'tools', 'c-tests.json'), 'utf8'));
const out = join(tmpdir(), 'dsa-check-c');
mkdirSync(out, { recursive: true });

const VCVARS = [
  'C:/Program Files/Microsoft Visual Studio/18/Community/VC/Auxiliary/Build/vcvars64.bat',
  'C:/Program Files/Microsoft Visual Studio/2022/Community/VC/Auxiliary/Build/vcvars64.bat'
].find(existsSync);
if (!VCVARS) { console.error('Không tìm thấy Visual Studio (vcvars64.bat).'); process.exit(2); }

const unescape = (s) => s.replace(/&lt;/g, '<').replace(/&gt;/g, '>').replace(/&quot;/g, '"').replace(/&#39;/g, "'").replace(/&amp;/g, '&');
const norm = (s) => s.replace(/\r/g, '').split('\n').map((l) => l.trimEnd()).join('\n').trim();

const blocks = [];
const pages = [
  ...readdirSync(join(root, 'chuong')).filter((f) => f.endsWith('.html')).map((f) => join('chuong', f)),
  ...readdirSync(root).filter((f) => f.endsWith('.html'))             // de-thi-thu.html, cheatsheet.html…
];
for (const f of pages) {
  const html = readFileSync(join(root, f), 'utf8');
  for (const m of html.matchAll(/<pre[^>]*data-check="([^"]+)"[^>]*><code>([\s\S]*?)<\/code><\/pre>/g)) {
    blocks.push({ page: f, name: m[1], src: unescape(m[2]) });
  }
}

let fail = 0, passed = 0;
for (const b of blocks) {
  const cfile = join(out, b.name);
  writeFileSync(cfile, '\ufeff' + b.src, 'utf8');            // BOM để MSVC đọc đúng UTF-8
  const bat = join(out, 'build.bat');
  writeFileSync(bat, `@echo off\r\ncall "${VCVARS}" >nul\r\ncd /d "${out}"\r\ncl /nologo /W4 /WX /utf-8 "${b.name}" /Fe:"${b.name.replace(/\.c$/, '.exe')}" >"${b.name}.log" 2>&1\r\n`);
  const r = spawnSync('cmd.exe', ['/c', bat], { encoding: 'utf8' });
  if (r.status !== 0 || !existsSync(cfile.replace(/\.c$/, '.exe')) || /warning|error/i.test(readFileSync(cfile + '.log', 'utf8').replace(/^.*\.c\s*$/m, ''))) {
    console.log(`✗ ${b.page} › ${b.name}: biên dịch lỗi/cảnh báo`);
    console.log(readFileSync(cfile + '.log', 'utf8'));
    fail++; continue;
  }
  const cases = tests[b.name];
  if (!cases) { console.log(`• ${b.name}: biên dịch OK (chưa có test case)`); continue; }
  cases.forEach((t, i) => {
    const run = spawnSync(cfile.replace(/\.c$/, '.exe'), { input: t.in, encoding: 'utf8', timeout: 5000 });
    const got = norm(run.stdout || '');
    // "out": so khớp nguyên văn; "match": mảng regex (chương trình dùng số ngẫu nhiên) — mọi regex phải khớp
    const ok = t.match ? [].concat(t.match).every((re) => new RegExp(re, 'm').test(got)) : got === norm(t.out);
    if (ok && run.status === 0) passed++;
    else { fail++; console.log(`✗ ${b.name} test ${i + 1}\n  input:    ${JSON.stringify(t.in)}\n  mong đợi: ${JSON.stringify(t.match || norm(t.out))}\n  nhận:     ${JSON.stringify(got)}  (exit ${run.status})`); }
  });
  console.log(`✓ ${b.page} › ${b.name}: biên dịch sạch (/W4), ${cases.length} test`);
}
console.log(`\n${blocks.length} chương trình, ${passed} test đạt, ${fail} lỗi.`);
process.exit(fail ? 1 : 0);
