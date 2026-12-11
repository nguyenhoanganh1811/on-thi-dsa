// Chụp toàn trang bằng Chrome headless qua DevTools Protocol, kèm danh sách lỗi JS.
// Dùng: node tools/shot.mjs <width> <height> <out.png> [đường dẫn trang, mặc định index.html]
// Ví dụ: node tools/shot.mjs 1440 900 out.png chuong/tim-kiem-nhi-phan.html
// Kiểm tra tương tác: EVAL="return document.title" node tools/shot.mjs 1440 900 out.png chuong/mang.html
import { spawn } from 'node:child_process';
import { writeFileSync } from 'node:fs';
import { join, dirname, resolve } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { tmpdir } from 'node:os';

const root = join(dirname(fileURLToPath(import.meta.url)), '..');
const [w = 1440, h = 900, out = 'shot.png', page = 'index.html'] = process.argv.slice(2);
const url = /^(file|https?):/.test(page) ? page : pathToFileURL(resolve(root, page)).href;
const port = 9333 + Math.floor(Math.random() * 500);
const chrome = spawn('C:/Program Files/Google/Chrome/Application/chrome.exe', [
  '--headless=new', `--remote-debugging-port=${port}`, '--hide-scrollbars', '--disable-gpu',
  `--user-data-dir=${join(tmpdir(), 'dsa-shot-profile')}`, 'about:blank'
], { stdio: 'ignore' });

const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let target;
for (let i = 0; i < 50 && !target; i++) {
  await sleep(200);
  try { target = (await (await fetch(`http://127.0.0.1:${port}/json`)).json()).find((t) => t.type === 'page'); } catch {}
}
const ws = new WebSocket(target.webSocketDebuggerUrl);
await new Promise((r) => ws.addEventListener('open', r));
let id = 0; const pending = new Map(); const errors = [];
ws.addEventListener('message', (e) => {
  const m = JSON.parse(e.data);
  if (pending.has(m.id)) { pending.get(m.id)(m); pending.delete(m.id); }
  if (m.method === 'Runtime.exceptionThrown') errors.push(m.params.exceptionDetails.exception?.description || m.params.exceptionDetails.text);
  if (m.method === 'Runtime.consoleAPICalled' && m.params.type === 'error') errors.push(m.params.args.map((a) => a.value ?? a.description).join(' '));
});
const send = (method, params = {}) => new Promise((r) => { const i = ++id; pending.set(i, r); ws.send(JSON.stringify({ id: i, method, params })); });

await send('Page.enable');
await send('Runtime.enable');
await send('Emulation.setDeviceMetricsOverride', { width: +w, height: +h, deviceScaleFactor: 1, mobile: +w < 700 });
await send('Page.navigate', { url });
await sleep(2500);
const r = await send('Runtime.evaluate', {
  expression: `(async()=>{const H=document.documentElement.scrollHeight;for(let y=0;y<H;y+=500){scrollTo(0,y);await new Promise(r=>setTimeout(r,40));}scrollTo(0,0);document.querySelectorAll('.reveal').forEach(e=>e.classList.add('is-visible'));await new Promise(r=>setTimeout(r,1200));return document.documentElement.scrollHeight})()`,
  awaitPromise: true
});
const fullH = r.result.result.value;
// EVAL="biểu thức JS" → chạy trên trang (có thể async) và in kết quả, dùng để kiểm tra tương tác
if (process.env.EVAL) {
  const ev = await send('Runtime.evaluate', { expression: `(async()=>{${process.env.EVAL}})()`, awaitPromise: true, returnByValue: true });
  console.log('EVAL:', JSON.stringify(ev.result.result.value ?? ev.result.exceptionDetails?.exception?.description, null, 1));
}
const shot = await send('Page.captureScreenshot', { format: 'png', captureBeyondViewport: true, clip: { x: 0, y: 0, width: +w, height: fullH, scale: 1 } });
writeFileSync(out, Buffer.from(shot.result.data, 'base64'));
console.log(`saved ${out} ${w}x${fullH}`);
console.log(errors.length ? 'JS errors:\n' + errors.join('\n') : 'JS errors: none');
ws.close(); chrome.kill();
process.exit(0);
