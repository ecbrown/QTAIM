/* page-check.js: the agreement check. The page recomputes, in a fresh instance of its module, the cases whose values a
 * native build recorded, and compares; it measures the module's stack use and checks that an overflow traps. With
 * "?selftest" in the address it runs by itself after the whole page and leaves its result in the page. MIT. */
(function () {
"use strict";
const Q = window.QTOY, sci = Q.sci, num = Q.num;
const host = document.getElementById("w-check");
const LIBM = ["exp, argument below 0", "exp, argument above 0", "log", "sin", "cos", "expm1", "log1p", "atanh", "erfc", "pow", "sqrt", "cbrt", "acos", "atan2", "log10"];

function ulps(a, b) {
  const d = new DataView(new ArrayBuffer(8));
  const bits = x => { d.setFloat64(0, x); const v = d.getBigInt64(0); return v < 0n ? -(v & 0x7fffffffffffffffn) : v; };
  const k = bits(a) - bits(b);
  return Number(k < 0n ? -k : k);
}

function compare(out, n, ref) {
  const r = { identical: 0, mustMatch: 0, rel: 0, abs: 0, failures: [] };
  if (n !== ref.v.length) r.failures.push("count " + n + " against " + ref.v.length);
  for (let k = 0; k < Math.min(n, ref.v.length); k++) {
    const kind = Number(ref.k[k]), a = out[3 * k + 1], b = ref.v[k], s = ref.s[k];
    if (out[3 * k] !== kind) { r.failures.push("kind of value " + k); continue; }
    if (Object.is(a, b) || (Number.isNaN(a) && Number.isNaN(b))) { r.identical++; continue; }
    if (kind === 0) { if (a !== b) r.failures.push("value " + k + ": " + a + " against " + b); else r.identical++; continue; }
    const d = kind === 1 ? (s > 0 ? Math.abs(a - b) / s : (a === b ? 0 : Infinity)) : Math.abs(a - b);
    if (Number.isNaN(d)) { r.failures.push("value " + k + " is not a number on one side"); continue; }
    if (kind === 1) r.rel = Math.max(r.rel, d); else r.abs = Math.max(r.abs, d);
    if (d > ref.tol[kind]) r.failures.push("value " + k + ": " + a + " against " + b);
  }
  return r;
}

function* run(out) {
  const ref = window.TOYLC_NATIVE, ex = Q.instantiate(), size = ex.__stack_pointer.value;
  const result = { pass: false, cases: ref.cases.length, values: 0, failed: [], maxRel: 0, maxAbs: 0, stackSize: size, stackPeak: 0, stackPeakCase: "", dataAbove: ex.__data_end.value > size, overflowTrapped: false, libm: [], milliseconds: 0, errors: [] };
  /* the stack is the first `size` bytes of the module's memory (build.sh links it with --stack-first, and the check below
   * that the static data lie above it tests this); the view is made anew where it is used, because the toy
   * allocates and the memory can grow in a case, which detaches the buffer and leaves an older view empty */
  const rows = [], stackView = () => new Uint8Array(ex.memory.buffer, 0, size);
  const note = Q.status(out, "Running " + ref.cases.length + " cases.");
  if (ex.w_check_count() !== ref.cases.length) result.failed.push("the module and the recorded values list different cases");
  const t0 = performance.now();
  for (let i = 0; i < Math.min(ref.cases.length, ex.w_check_count()); i++) {
    const c = ref.cases[i], name = Q.str(ex.w_check_name(i), ex);
    stackView().fill(0xa5);
    const s0 = performance.now(), n = ex.w_check_run(i) / 3, ms = performance.now() - s0;
    const stack = stackView();
    let low = 0;
    while (low < size && stack[low] === 0xa5) low++;
    const used = size - low;
    const o = new Float64Array(ex.memory.buffer, ex.tw_buffer_ptr(), 3 * n).slice();
    const r = compare(o, n, c);
    if (name !== c.name) r.failures.push("case name " + name);
    if (i === 0) for (let f = 0; f < 15; f++) {
      let differ = 0, most = 0;
      for (let k = f; k < n; k += 15) if (!Object.is(o[3 * k + 1], c.v[k])) { differ++; most = Math.max(most, ulps(o[3 * k + 1], c.v[k])); }
      result.libm.push([LIBM[f], differ, Math.ceil(n / 15), most]);
    }
    result.values += n;
    result.maxRel = Math.max(result.maxRel, r.rel); result.maxAbs = Math.max(result.maxAbs, r.abs);
    if (used > result.stackPeak) { result.stackPeak = used; result.stackPeakCase = name; }
    if (r.failures.length) result.failed.push(name + ": " + r.failures.slice(0, 3).join("; ") + (r.failures.length > 3 ? " and more" : ""));
    rows.push([name, String(n), String(r.identical), r.rel ? sci(r.rel, 1) : "0", r.abs ? sci(r.abs, 1) : "0", (c.tol[1] ? sci(c.tol[1], 0) : "0") + " / " + (c.tol[2] ? sci(c.tol[2], 0) : "0"), String(used), String(Math.round(ms)), r.failures.length ? "differs" : "agrees"]);
    note.textContent = "Case " + (i + 1) + " of " + ref.cases.length + ".";
    yield;
  }
  /* the stack: a recursion past its size must trap; a trap leaves the instance unusable, so it is a separate one */
  const probe = Q.instantiate();
  try { probe.w_overflow(4); probe.w_overflow(100000); } catch (e) { result.overflowTrapped = e instanceof WebAssembly.RuntimeError && !(e instanceof RangeError); result.trapMessage = e.message; }
  result.milliseconds = performance.now() - t0;
  result.errors = Q.errors.slice();
  result.smoked = Q.smoked || 0;
  result.pass = result.failed.length === 0 && result.overflowTrapped && result.dataAbove && result.stackPeak < size / 2 && result.errors.length === 0;
  note.textContent = (result.pass ? "The page agrees with the native build: " : "The check failed: ") + result.values + " values in " + result.cases + " cases, largest relative difference " + sci(result.maxRel, 2) + ", largest absolute difference " + sci(result.maxAbs, 2) + " bohr or units of the quantity; " + result.failed.length + " cases outside their guard.";
  Q.table(out, "Every case: values compared, how many are identical to the bit, the largest differences, the guard (relative / absolute), the stack used, the time", ["Case", "Values", "Identical", "Relative", "Absolute", "Guard", "Stack, bytes", "ms", "Result"], rows, [1, 2, 3, 4, 5, 6, 7]);
  Q.table(out, "The elementary functions: this module's (wasi-libc) against the native build's (glibc), 160 arguments each", ["Function", "Differ", "Of", "Largest difference, units in the last place"], result.libm.map(r => [r[0], String(r[1]), String(r[2]), String(r[3])]), [1, 2, 3]);
  Q.table(out, "The stack", ["Check", "Result"], [["size, placed first in memory with the static data above it", size + " bytes" + (result.dataAbove ? "" : " (not as built)")], ["largest use over the cases", result.stackPeak + " bytes (" + result.stackPeakCase + ")"], ["a recursion past the stack", result.overflowTrapped ? "trapped: " + result.trapMessage : "did not trap"]], [1]);
  result.failed.forEach(f => Q.status(out, f));
  document.documentElement.setAttribute("data-selftest", result.pass ? "pass" : "fail");
  /* for an automated check: the result as a request to the server that serves this page locally, which records it */
  if (/[?&]report\b/.test(location.search)) window.fetch("selftest-report?" + encodeURIComponent(JSON.stringify(result))).catch(() => {});
}

function provenance() {
  const w = window.TOYLC_WASM, rows = [["toy", "commit " + w.toy + " of its C source, made public on 2026-12-11 by the maintainer's decision"], ["module", w.bytes + " bytes, sha256 " + w.sha256 + ", no imports"], ["WebAssembly compiler", w.compiler + "; " + w.linker], ["libraries linked", w.libraries], ["native values", window.TOYLC_NATIVE.info]];
  const out = Q.el("div");
  host.appendChild(out);
  Q.table(out, "Provenance", ["Item", "Value"], rows, []);
  if (window.crypto && window.crypto.subtle) {
    const b = atob(w.base64), a = Uint8Array.from(b, c => c.charCodeAt(0));
    window.crypto.subtle.digest("SHA-256", a).then(h => {
      const hex = Array.from(new Uint8Array(h), x => x.toString(16).padStart(2, "0")).join("");
      Q.status(out, hex === w.sha256 ? "This browser computes the same sha256 for the module it runs." : "This browser's sha256 of the module differs: " + hex);
    }).catch(() => {});
  }
}

Q.ready.then(() => {
  Q.clear(host);
  const out = Q.el("div", { class: "prose-sec" });
  const row = Q.el("div", { class: "toy-buttons" });
  host.appendChild(row);
  host.appendChild(out);
  const button = Q.button(row, "Run the agreement check in this browser", () => {
    button.disabled = true;
    Q.clear(out);
    Q.job(() => run(out), "agreement check");
  });
  provenance();
  if (/[?&]selftest\b/.test(location.search)) {
    button.disabled = true;
    /* after every section has run (and, with "smoke", after every control has been moved) */
    Q.whenSettled(async () => {
      if (/[?&]smoke\b/.test(location.search)) await smoke();
      Q.job(() => run(out), "agreement check");
    });
  }
});

/* moves every control of the page through its ends and back, waiting for the page after each, so that a failure in any
 * drawing shows up as an error */
async function smoke() {
  const settle = () => new Promise(r => Q.whenSettled(r));
  const seen = new Set();
  for (let pass = 0; pass < 2; pass++) {
    for (const c of Array.from(document.querySelectorAll("main input, main select"))) {
      if (seen.has(c) || c.closest("#w-check")) continue;
      seen.add(c);
      const fire = async () => {
        try { c.dispatchEvent(new Event("input")); c.dispatchEvent(new Event("change")); } catch (e) { Q.errors.push("smoke: " + e.message); }
        await settle();
      };
      if (c.type === "range") { const v0 = c.value; for (const v of [c.max, c.min, v0]) { c.value = v; await fire(); } }
      else if (c.type === "checkbox") { c.click(); await settle(); c.click(); await settle(); }
      else if (c.tagName === "SELECT") { const v0 = c.value; for (const o of Array.from(c.options)) { c.value = o.value; await fire(); } c.value = v0; await fire(); }
    }
    await settle();
  }
  Q.smoked = seen.size;
}
})();
