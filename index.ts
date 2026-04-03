import wasmUrl from "./main.wasm" with { type: "file" };

const canvas = document.createElement("canvas");
document.body.appendChild(canvas);

const ctx = canvas.getContext("2d");
if (!ctx) throw new Error("no canvas context");

const wasm = await WebAssembly.instantiateStreaming(fetch(wasmUrl), {
  env: {
    canvas_width: () => canvas.getBoundingClientRect().width,
    canvas_height: () => canvas.getBoundingClientRect().height,

    ctx_save: () => ctx.save(),
    ctx_restore: () => ctx.restore(),
    ctx_fill_rect: (x: number, y: number, w: number, h: number) =>
      ctx.fillRect(x, y, w, h),
    ctx_stroke_rect: (x: number, y: number, w: number, h: number) =>
      ctx.strokeRect(x, y, w, h),
    ctx_clear_rect: (x: number, y: number, w: number, h: number) =>
      ctx.clearRect(x, y, w, h),
    ctx_begin_path: () => ctx.beginPath(),
    ctx_close_path: () => ctx.closePath(),
    ctx_move_to: (x: number, y: number) => ctx.moveTo(x, y),
    ctx_line_to: (x: number, y: number) => ctx.lineTo(x, y),
    ctx_arc: (x: number, y: number, r: number, start: number, end: number) =>
      ctx.arc(x, y, r, start, end),
    ctx_fill: () => ctx.fill(),
    ctx_stroke: () => ctx.stroke(),
    ctx_set_fill_rgba: (r: number, g: number, b: number, a: number) => {
      ctx.fillStyle = `rgba(${r},${g},${b},${a})`;
    },
    ctx_set_stroke_rgba: (r: number, g: number, b: number, a: number) => {
      ctx.strokeStyle = `rgba(${r},${g},${b},${a})`;
    },
    ctx_set_line_width: (w: number) => {
      ctx.lineWidth = w;
    },
    ctx_translate: (x: number, y: number) => ctx.translate(x, y),
    ctx_rotate: (angle: number) => ctx.rotate(angle),
    ctx_scale: (x: number, y: number) => ctx.scale(x, y),
    ctx_set_shadow_blur: (blur: number) => {
      ctx.shadowBlur = blur;
    },
    ctx_set_shadow_rgba: (r: number, g: number, b: number, a: number) => {
      ctx.shadowColor = `rgba(${r},${g},${b},${a})`;
    },
    ctx_set_global_alpha: (a: number) => {
      ctx.globalAlpha = a;
    },
  },
});

const wasmExports = wasm.instance.exports as {
  memory: WebAssembly.Memory;
  tick: (dt: number) => void;
};

let lastTime = performance.now();
function tick() {
  const now = performance.now();
  const dt = (now - lastTime) / 1000;
  lastTime = now;

  const rect = canvas.getBoundingClientRect();
  const newW = rect.width * devicePixelRatio;
  const newH = rect.height * devicePixelRatio;
  if (canvas.width !== newW || canvas.height !== newH) {
    canvas.width = newW;
    canvas.height = newH;
    ctx!.scale(devicePixelRatio, devicePixelRatio);
  }

  wasmExports.tick(dt);
  requestAnimationFrame(tick);
}

requestAnimationFrame(tick);
