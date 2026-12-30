// Name: CR2D Renderer
// ID: cr2d
// Description: Cut the Rope 原版级 Canvas2D 渲染扩展（iPhone 5 320x568 设计坐标；HD 图集四边形、加色混合、绳索线段、GoodDog 文本）
// By: CutTheRope-TurboWarp
// License: MIT
// Version: 0.1.0

(function (Scratch) {
  "use strict";

  const DW = 320, DH = 568;
  // build_high.py 会把内嵌图集（含图片 data URL）注入这一行，避免在积木里塞超大文本输入
  const EMBEDDED_ATLAS = null;
  // build_high.py 构建时把当前图集全部 KEY 注入「绘制」积木的下拉菜单；
  // 直接使用源码扩展（未经构建）时退回到下面 getInfo 里的内置背景列表。
  const INJECTED_KEY_MENU = ["bg_screen","bg_01","bg_02","bg_03","bg_04","bg_05","bg_06","bg_07","bg_08","bg_09","bg_10","bg_11","bg_12","bg_13","bg_14","bg_15","bg_16","bg_17","omnom","hook","hook2","hookA","star","star_fx","bub_idle","bub_fly","bub_pop","candy_fx","hud_star","hud_btn","candy","support","tut_hand","hud_power_hint","hud_power_sp","hud_power_magnet","txt_0_0","signs_0","lab_0","title"];

  class CR2DRenderer {
    constructor(runtime) {
      this.runtime = runtime;
      this.entries = null;
      this.images = {};
      this.isLoaded = false;
      this.canvas = null;
      this.ctx = null;
      this.base = null;
      this.scaleX = 1;
      this.scaleY = 1;
      this.fontLoaded = false;
      this._ro = null;
      this._resizeHandler = () => {
        try {
          this._ensureCanvas();
          this._place(this.base);
        } catch (e) {}
      };
      try {
        window.addEventListener("resize", this._resizeHandler, { passive: true });
        document.addEventListener("fullscreenchange", this._resizeHandler);
        document.addEventListener("webkitfullscreenchange", this._resizeHandler);
        if (window.visualViewport) {
          window.visualViewport.addEventListener("resize", this._resizeHandler, { passive: true });
        }
      } catch (e) {}
    }

    getInfo() {
      return {
        id: "cr2d",
        name: "CR2D Renderer",
        color1: "#2d8b5f",
        color2: "#1f6b47",
        blocks: [
          {
            opcode: "loadAtlas",
            blockType: "command",
            text: "加载图集 [URL]",
            arguments: {
              URL: { type: "string", defaultValue: "http://127.0.0.1:8770/high/atlas.json" },
            },
          },
          {
            opcode: "ready",
            blockType: "Boolean",
            text: "资源就绪?",
          },
          {
            opcode: "begin",
            blockType: "command",
            text: "开始绘制",
          },
          {
            opcode: "draw",
            blockType: "command",
            text: "绘制 [KEY] 帧 [FRAME] 位置 [X] [Y] 缩放 [SCALE] 旋转 [ROT] 混合 [BLEND] 透明度 [ALPHA]",
            arguments: {
              KEY: { type: "string", defaultValue: "candy", menu: "keyMenu" },
              FRAME: { type: "number", defaultValue: 0 },
              X: { type: "number", defaultValue: 160 },
              Y: { type: "number", defaultValue: 284 },
              SCALE: { type: "number", defaultValue: 1 },
              ROT: { type: "number", defaultValue: 0 },
              BLEND: { type: "number", defaultValue: 0 },
              ALPHA: { type: "number", defaultValue: 1 },
            },
          },
          {
            opcode: "line",
            blockType: "command",
            text: "线段 [X1] [Y1] 到 [X2] [Y2] 粗细 [W]",
            arguments: {
              X1: { type: "number", defaultValue: 0 },
              Y1: { type: "number", defaultValue: 0 },
              X2: { type: "number", defaultValue: 0 },
              Y2: { type: "number", defaultValue: 0 },
              W: { type: "number", defaultValue: 3.5 },
            },
          },
          {
            opcode: "ring",
            blockType: "command",
            text: "虚线圆 位置 [X] [Y] 半径 [R] 粗细 [W] 透明度 [ALPHA]",
            arguments: {
              X: { type: "number", defaultValue: 160 },
              Y: { type: "number", defaultValue: 200 },
              R: { type: "number", defaultValue: 45 },
              W: { type: "number", defaultValue: 2.5 },
              ALPHA: { type: "number", defaultValue: 0.4 },
            },
          },
          {
            opcode: "rope",
            blockType: "command",
            text: "平滑绳索 坐标表 [LX] [LY] 起点 [START] 点数 [COUNT] 尾点 [TAILIDX] Y偏移 [OFFSET] 延长 [EXTEND] 粗细 [WIDTH] 透明度 [ALPHA]",
            arguments: {
              LX: { type: "string", defaultValue: "pX" },
              LY: { type: "string", defaultValue: "pY" },
              START: { type: "number", defaultValue: 1 },
              COUNT: { type: "number", defaultValue: 2 },
              TAILIDX: { type: "number", defaultValue: 0 },
              OFFSET: { type: "number", defaultValue: 0 },
              EXTEND: { type: "number", defaultValue: 0 },
              WIDTH: { type: "number", defaultValue: 3.0 },
              ALPHA: { type: "number", defaultValue: 1 },
            },
          },
          {
            opcode: "text",
            blockType: "command",
            text: "文字 [TEXT] 位置 [X] [Y] 宽度 [W] 字号 [SIZE]",
            arguments: {
              TEXT: { type: "string", defaultValue: "Hello" },
              X: { type: "number", defaultValue: 20 },
              Y: { type: "number", defaultValue: 20 },
              W: { type: "number", defaultValue: 130 },
              SIZE: { type: "number", defaultValue: 15 },
            },
          },
          {
            opcode: "title",
            blockType: "command",
            text: "标题 [TEXT] 位置 [X] [Y] 字号 [SIZE]",
            arguments: {
              TEXT: { type: "string", defaultValue: "太棒了！" },
              X: { type: "number", defaultValue: 160 },
              Y: { type: "number", defaultValue: 200 },
              SIZE: { type: "number", defaultValue: 36 },
            },
          },
          { opcode: "mouseX", blockType: "reporter", text: "鼠标设计X" },
          { opcode: "mouseY", blockType: "reporter", text: "鼠标设计Y" },
        ],
        // KEY 下拉：acceptReporters 保证仍可手填或拖入变量（如背景变量 bgChoice）。
        // 构建版由 INJECTED_KEY_MENU 提供图集全部 KEY；源码版用内置背景 KEY 兜底。
        menus: {
          keyMenu: {
            acceptReporters: true,
            items: (typeof INJECTED_KEY_MENU !== "undefined" && INJECTED_KEY_MENU)
              ? INJECTED_KEY_MENU
              : ["bg_screen", "bg_01", "bg_02", "bg_03", "bg_04", "bg_05",
                 "bg_06", "bg_07", "bg_08", "bg_09", "bg_10", "bg_11",
                 "bg_12", "bg_13", "bg_14", "bg_15", "bg_16", "bg_17", "candy"],
          },
        },
      };
    }

    loadAtlas(args) {
      const url = String(args.URL || "");
      this.isLoaded = false;
      const embedded = !!(EMBEDDED_ATLAS && (url === "embedded" || url === ""));
      const src = embedded
        ? Promise.resolve(EMBEDDED_ATLAS)
        : fetch(url).then((r) => r.json());
      src
        .then(async (json) => {
          this.entries = json.entries || {};
          const jobs = [];
          if (json.font) {
            const furl = embedded ? json.font : new URL(json.font, url).href;
            jobs.push(
              new FontFace("GoodDog", "url(" + furl + ")")
                .load()
                .then((f) => {
                  document.fonts.add(f);
                  this.fontLoaded = true;
                })
                .catch(() => {})
            );
          }
          for (const key of Object.keys(this.entries)) {
            const e = this.entries[key];
            const img = new Image();
            img.crossOrigin = "anonymous";
            const p = new Promise((res) => {
              img.onload = () => {
                this.images[key] = img;
                res();
              };
              img.onerror = () => res();
            });
            img.src = embedded ? e.image : new URL(e.image, url).href;
            jobs.push(p);
          }
          await Promise.all(jobs);
          this.isLoaded = true;
        })
        .catch((err) => console.warn("[cr2d] load failed", err));
    }

    ready() {
      return !!this.isLoaded;
    }

    _ensureCanvas() {
      let base = null;
      try {
        base = this.runtime.renderer && this.runtime.renderer.canvas;
      } catch (e) {}
      if (!base || !base.isConnected) {
        base = null;
        const cs = Array.from(document.querySelectorAll("canvas"));
        let best = 0;
        for (const c of cs) {
          if (c === this.canvas) continue;
          const r = c.getBoundingClientRect();
          if (r.width * r.height > best) {
            best = r.width * r.height;
            base = c;
          }
        }
      }
      if (base && base !== this.base) {
        this.base = base;
        if (this._ro) {
          try { this._ro.disconnect(); } catch (e) {}
        }
        if (window.ResizeObserver) {
          this._ro = new ResizeObserver(this._resizeHandler);
          try { this._ro.observe(base); } catch (e) {}
        }
      }
      if (!this.canvas) {
        const cv = document.createElement("canvas");
        cv.id = "cr2d-overlay";
        cv.style.position = "absolute";
        cv.style.pointerEvents = "none";
        cv.style.zIndex = "2";
        cv.style.display = "block";
        this.canvas = cv;
        this.ctx = cv.getContext("2d");
      }
      // 直接挂在舞台 canvas 的同一父容器内，全屏/退出全屏时随舞台布局一起缩放与移动
      const parent = (base && base.parentElement) || document.body;
      if (parent && this.canvas.parentElement !== parent) {
        parent.appendChild(this.canvas);
      }
    }

    _place(base) {
      if (!base || !base.isConnected || !this.canvas) return false;
      const parent = base.parentElement || document.body;
      if (parent && this.canvas.parentElement !== parent) parent.appendChild(this.canvas);
      const st = this.canvas.style;
      const w = Math.max(1, base.clientWidth || Math.round(base.getBoundingClientRect().width));
      const h = Math.max(1, base.clientHeight || Math.round(base.getBoundingClientRect().height));
      st.position = "absolute";
      st.pointerEvents = "none";
      st.zIndex = "2";
      st.display = "block";
      st.left = base.offsetLeft + "px";
      st.top = base.offsetTop + "px";
      st.width = w + "px";
      st.height = h + "px";
      return true;
    }

    _sync() {
      this._ensureCanvas();
      const base = this.base;
      if (!base || !base.isConnected) return false;
      if (!this._place(base)) return false;
      const r = base.getBoundingClientRect();
      const dpr = window.devicePixelRatio || 1;
      const W = Math.max(1, Math.round(r.width * dpr));
      const H = Math.max(1, Math.round(r.height * dpr));
      if (this.canvas.width !== W || this.canvas.height !== H) {
        this.canvas.width = W;
        this.canvas.height = H;
      }
      this.scaleX = W / DW;
      this.scaleY = H / DH;
      return true;
    }

    begin() {
      this._ensureCanvas();
      if (!this._sync()) return;
      const ctx = this.ctx;
      ctx.setTransform(1, 0, 0, 1, 0, 0);
      ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
      ctx.setTransform(this.scaleX, 0, 0, this.scaleY, 0, 0);
      ctx.imageSmoothingEnabled = true;
      if ("imageSmoothingQuality" in ctx) ctx.imageSmoothingQuality = "high";
    }

    draw(args) {
      if (!this.isLoaded || !this.ctx || !this.entries) return;
      const key = String(args.KEY);
      const e = this.entries[key];
      const img = this.images[key];
      if (!e || !img) return;
      const frames = e.frames || [];
      if (!frames.length) return;
      let fi = Math.floor(Number(args.FRAME) || 0);
      if (fi < 0) fi = 0;
      if (fi >= frames.length) fi = frames.length - 1;
      const f = frames[fi];
      const k = e.k || 2;
      const pw = e.preCutW / k;
      const ph = e.preCutH / k;
      const scale = Number(args.SCALE) || 1;
      const rot = ((Number(args.ROT) || 0) * Math.PI) / 180;
      const blend = Number(args.BLEND) || 0;
      const alpha = args.ALPHA === undefined ? 1 : Number(args.ALPHA);
      const ctx = this.ctx;
      ctx.save();
      ctx.globalAlpha = Math.max(0, Math.min(1, isNaN(alpha) ? 1 : alpha));
      ctx.globalCompositeOperation = blend === 1 ? "lighter" : "source-over";
      ctx.translate(Number(args.X) || 0, Number(args.Y) || 0);
      ctx.rotate(rot);
      const left = (-pw * scale) / 2 + (f.ox / k) * scale;
      const top = (-ph * scale) / 2 + (f.oy / k) * scale;
      ctx.drawImage(img, f.x, f.y, f.w, f.h, left, top, (f.w / k) * scale, (f.h / k) * scale);
      ctx.restore();
    }

    line(args) {
      if (!this.isLoaded || !this.ctx) return;
      const ctx = this.ctx;
      ctx.save();
      ctx.globalCompositeOperation = "source-over";
      ctx.strokeStyle = "rgb(48,31,19)";
      ctx.lineWidth = Number(args.W) || 3.5;
      ctx.lineCap = "round";
      ctx.beginPath();
      ctx.moveTo(Number(args.X1) || 0, Number(args.Y1) || 0);
      ctx.lineTo(Number(args.X2) || 0, Number(args.Y2) || 0);
      ctx.stroke();
      ctx.restore();
    }

    ring(args) {
      if (!this.isLoaded || !this.ctx) return;
      const ctx = this.ctx;
      const r = Number(args.R) || 0;
      if (r <= 0) return;
      const alpha = Number(args.ALPHA);
      if (!(alpha > 0)) return;
      ctx.save();
      ctx.globalCompositeOperation = "source-over";
      // 原版 Grab::drawBack 自动绳光圈：橙黄色 (0.9,0.5,0.2)，透明度 = radiusAlpha
      ctx.globalAlpha = Math.max(0, Math.min(1, alpha));
      ctx.strokeStyle = "rgb(230,128,51)";
      ctx.lineWidth = Number(args.W) || 2.5;
      ctx.lineCap = "round";
      ctx.setLineDash([5, 6]);
      ctx.beginPath();
      ctx.arc(Number(args.X) || 0, Number(args.Y) || 0, r, 0, Math.PI * 2);
      ctx.stroke();
      ctx.restore();
    }

    rope(args) {
      if (!this.isLoaded || !this.ctx) return;
      const rt = this.runtime;
      const getList = (name) => {
        try {
          const stage = rt.getTargetForStage();
          let v = stage.lookupVariableByNameAndType(name, "list");
          if (!v) {
            for (const vv of Object.values(stage.variables)) {
              if (vv.name === name) { v = vv; break; }
            }
          }
          if (v && Array.isArray(v.value)) return v.value;
        } catch (e) {}
        return null;
      };
      const lx = getList(String(args.LX || "pX"));
      const ly = getList(String(args.LY || "pY"));
      if (!lx || !ly) return;
      const st = Math.round(Number(args.START) || 1);
      const cnt = Math.round(Number(args.COUNT) || 0);
      const yoff = Number(args.OFFSET) || 0;
      let pts = [];
      for (let i = 0; i < cnt; i++) {
        const k = st + i - 1;
        if (k < 0 || k >= lx.length) break;
        pts.push([Number(lx[k]), Number(ly[k]) + yoff]);
      }
      const ti = Math.round(Number(args.TAILIDX) || 0);
      if (ti > 0 && ti - 1 < lx.length) {
        pts.push([Number(lx[ti - 1]), Number(ly[ti - 1]) + yoff]);
      }
      const ext = Number(args.EXTEND) || 0;
      if (pts.length === 1 && ext > 0) {
        // 原版 removePart 在断口补的新点：只有锚点时向下垂 30px 短绳
        pts.push([pts[0][0], pts[0][1] + ext]);
      } else if (pts.length >= 2 && ext > 0) {
        const a = pts[pts.length - 2], b = pts[pts.length - 1];
        const dx = b[0] - a[0], dy = b[1] - a[1];
        const len = Math.hypot(dx, dy);
        if (len > 1e-4) pts.push([b[0] + (dx / len) * ext, b[1] + (dy / len) * ext]);
      }
      if (pts.length < 2) return;
      // 原版 Bungee::draw -> FUN_00072cd8：把全部物理节点当作控制点，
      // 用 de Casteljau 求高阶 Bezier 曲线（每段 3 个采样），再沿曲线画绳带。
      const curve = [];
      const n = pts.length;
      const subdiv = Math.max(2, (n - 1) * 3);
      for (let s = 0; s <= subdiv; s++) {
        const t = s / subdiv;
        let tmp = pts.map((p) => [p[0], p[1]]);
        while (tmp.length > 1) {
          const nxt = [];
          for (let i = 0; i < tmp.length - 1; i++) {
            nxt.push([
              tmp[i][0] + (tmp[i + 1][0] - tmp[i][0]) * t,
              tmp[i][1] + (tmp[i + 1][1] - tmp[i][1]) * t,
            ]);
          }
          tmp = nxt;
        }
        curve.push(tmp[0]);
      }
      pts = curve;
      const ctx = this.ctx;
      ctx.save();
      ctx.globalCompositeOperation = "source-over";
      // 原版 FUN_00072cd8：绳身沿弧长每 20 设计像素分成一段，奇偶段按两套棕色渐变交替着色
      // （实测原版截图：段0 rgb(77,50,31)、段1 (61,39,24)、段2 (112,73,45)、段3 (88,56,34)、
      // 段4 (146,95,59)…）；alpha = cut==-1||forceWhite ? 1 : cutTime/2。
      const alpha = Number(args.ALPHA);
      ctx.globalAlpha = isNaN(alpha) ? 1 : Math.max(0, Math.min(1, alpha));
      ctx.lineWidth = Number(args.WIDTH) || 3.0;
      ctx.lineCap = "butt";
      ctx.lineJoin = "round";
      const CHUNK = 20;
      const ropeColor = (k) => {
        let r, g, b;
        if (k % 2 === 0) {
          const m = k / 2;
          r = 77 + 35 * m; g = 50 + 23 * m; b = 31 + 14 * m;
        } else {
          const m = (k - 1) / 2;
          r = 61 + 27 * m; g = 39 + 17 * m; b = 24 + 10 * m;
        }
        return "rgb(" + Math.min(255, r).toFixed(0) + "," +
          Math.min(255, g).toFixed(0) + "," + Math.min(255, b).toFixed(0) + ")";
      };
      let k = 0, acc = 0, cur = [pts[0]];
      const flush = () => {
        if (cur.length < 2) return;
        ctx.strokeStyle = ropeColor(k);
        ctx.beginPath();
        ctx.moveTo(cur[0][0], cur[0][1]);
        for (let i = 1; i < cur.length; i++) ctx.lineTo(cur[i][0], cur[i][1]);
        ctx.stroke();
        k++;
      };
      for (let i = 1; i < pts.length; i++) {
        let a = pts[i - 1], b = pts[i];
        let dx = b[0] - a[0], dy = b[1] - a[1];
        let rem = Math.hypot(dx, dy);
        if (rem < 1e-6) continue;
        let ux = dx / rem, uy = dy / rem;
        while (rem > 1e-6) {
          const need = CHUNK - acc;
          if (rem >= need - 1e-6) {
            const p = [a[0] + ux * need, a[1] + uy * need];
            cur.push(p);
            flush();
            cur = [p];
            a = p; rem -= need; acc = 0;
          } else {
            cur.push(b);
            acc += rem; rem = 0;
          }
        }
      }
      flush();
      ctx.restore();
    }

    _wrap(ctx, text, maxW) {
      const out = [];
      for (const hard of String(text).replace(/\*/g, "\n").split("\n")) {
        const words = hard.split(/(\s+)/);
        let cur = "";
        for (const w of words) {
          if (!w) continue;
          const test = cur + w;
          if (cur.trim() && ctx.measureText(test).width > maxW) {
            out.push(cur.replace(/\s+$/, ""));
            cur = w.replace(/^\s+/, "");
          } else {
            cur = test;
          }
        }
        if (cur.trim()) out.push(cur.replace(/\s+$/, ""));
      }
      return out;
    }

    text(args) {
      if (!this.isLoaded || !this.ctx) return;
      const ctx = this.ctx;
      const size = Number(args.SIZE) || 15;
      const x = Number(args.X) || 0;
      const y = Number(args.Y) || 0;
      const w = Number(args.W) || 130;
      ctx.save();
      ctx.globalCompositeOperation = "source-over";
      ctx.font = size + "px GoodDog, 'SimHei', sans-serif";
      ctx.textBaseline = "top";
      ctx.lineJoin = "round";
      ctx.lineWidth = Math.max(2.5, size * 0.16);
      ctx.strokeStyle = "rgb(70,45,20)";
      ctx.fillStyle = "rgb(255,255,255)";
      const lines = this._wrap(ctx, args.TEXT, w);
      const lh = size * 1.27;
      for (let i = 0; i < lines.length; i++) {
        ctx.strokeText(lines[i], x, y + i * lh);
        ctx.fillText(lines[i], x, y + i * lh);
      }
      ctx.restore();
    }

    title(args) {
      if (!this.isLoaded || !this.ctx) return;
      const ctx = this.ctx;
      const size = Number(args.SIZE) || 32;
      const x = Number(args.X) || 160;
      const y = Number(args.Y) || 200;
      ctx.save();
      ctx.globalCompositeOperation = "source-over";
      ctx.font = size + "px GoodDog, 'SimHei', sans-serif";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.lineJoin = "round";
      ctx.lineWidth = Math.max(3, size * 0.16);
      ctx.strokeStyle = "rgb(120,62,22)";
      ctx.fillStyle = "rgb(255,240,130)";
      ctx.strokeText(String(args.TEXT), x, y);
      ctx.fillText(String(args.TEXT), x, y);
      ctx.restore();
    }

    _mouse() {
      try {
        const m = this.runtime.ioDevices.mouse;
        if (m && typeof m.getScratchX === "function") {
          return [m.getScratchX(), m.getScratchY()];
        }
      } catch (e) {}
      return [this.runtime.mouseX || 0, this.runtime.mouseY || 0];
    }

    mouseX() {
      return this._mouse()[0] / 1.5 + 160;
    }

    mouseY() {
      // 关卡世界 320x480 在 568 高屏幕中垂直居中（顶部偏移 44）
      return 240 - this._mouse()[1] / 1.5;
    }
  }

  Scratch.extensions.register(new CR2DRenderer(Scratch.vm.runtime));
})(Scratch);
