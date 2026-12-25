/* 割绳子素材库 · 前端（原生 JS，兼容 Win7 上的 Chrome） */
(function () {
  'use strict';

  var MAN = null;
  var FRAMES = null;
  var state = { group: 'char', q: '', item: null };
  var $ = function (id) { return document.getElementById(id); };
  var enc = encodeURI;
  /* 素材以站点根（CutTheRope/）为基准，必须用绝对路径，否则会相对到 assets_site/ 下 */
  function url(p) { return enc('/' + p); }

  function el(tag, cls, html) {
    var e = document.createElement(tag);
    if (cls) e.className = cls;
    if (html != null) e.innerHTML = html;
    return e;
  }

  function fetchJSON(url) {
    return fetch(url).then(function (r) {
      if (!r.ok) throw new Error(url + ' ' + r.status);
      return r.json();
    });
  }

  /* ---------------- 侧栏 ---------------- */
  function renderGroups() {
    var nav = $('groups');
    nav.innerHTML = '';
    MAN.groups.forEach(function (g) {
      var b = el('button', g.id === state.group ? 'on' : '');
      b.innerHTML = '<span>' + g.title + '</span><b>' + g.items.length + '</b>';
      b.onclick = function () {
        state.group = g.id;
        state.q = '';
        $('q').value = '';
        renderGroups();
        renderGrid();
      };
      nav.appendChild(b);
    });
  }

  function currentItems() {
    var out = [];
    var q = state.q.trim().toLowerCase();
    if (q) {
      MAN.groups.forEach(function (g) {
        g.items.forEach(function (it) {
          if (it.name.toLowerCase().indexOf(q) >= 0 ||
              it.file.toLowerCase().indexOf(q) >= 0 ||
              it.path.toLowerCase().indexOf(q) >= 0) {
            out.push({ it: it, g: g });
          }
        });
      });
    } else {
      var g = MAN.groups.filter(function (x) { return x.id === state.group; })[0];
      (g ? g.items : []).forEach(function (it) { out.push({ it: it, g: g }); });
    }
    return out;
  }

  /* ---------------- 网格 ---------------- */
  function renderGrid() {
    var list = currentItems();
    var grid = $('grid');
    grid.innerHTML = '';
    $('empty').hidden = list.length > 0;
    var q = state.q.trim();
    if (q) {
      $('g-title').textContent = '搜索：' + q;
      $('g-desc').textContent = '在全部 ' + MAN.count + ' 个素材里找到 ' + list.length + ' 个';
    } else {
      var g = MAN.groups.filter(function (x) { return x.id === state.group; })[0];
      if (g) { $('g-title').textContent = g.title; $('g-desc').textContent = g.desc; }
    }

    var frag = document.createDocumentFragment();
    list.forEach(function (row) {
      var it = row.it;
      var card = el('div', 'card');
      var th = el('div', 'thumb');
      if (it.kind === 'img') {
        var img = el('img');
        img.loading = 'lazy';
        img.src = url(it.path);
        img.alt = it.name;
        th.appendChild(img);
      } else if (it.kind === 'audio') {
        th.appendChild(el('div', 'kind-ico', '♪'));
      } else if (it.kind === 'json') {
        th.appendChild(el('div', 'kind-ico', '{ }'));
      } else if (it.kind === 'font') {
        th.appendChild(el('div', 'kind-ico', 'Aa'));
      } else if (it.kind === 'sb3') {
        th.appendChild(el('div', 'kind-ico', '▶'));
      }
      var b = el('div', 'card-b');
      b.appendChild(el('div', 'nm', it.name));
      var mt = el('div', 'mt');
      if (it.kind === 'img' && it.w) mt.appendChild(el('span', null, it.w + '×' + it.h));
      if (it.frames) mt.appendChild(el('span', 'badge', it.frames + ' 帧'));
      if (it.dur) mt.appendChild(el('span', null, it.dur + 's'));
      mt.appendChild(el('span', null, it.sizeText));
      b.appendChild(mt);
      card.appendChild(th);
      card.appendChild(b);
      card.onclick = function () { openItem(it); };
      frag.appendChild(card);
    });
    grid.appendChild(frag);
    $('foot-stat').textContent = '当前 ' + list.length + ' 个';
  }

  /* ---------------- 抽屉 ---------------- */
  function openItem(it) {
    state.item = it;
    $('drawer').hidden = false;
    $('mask').hidden = false;
    $('d-name').textContent = it.name;
    $('d-path').textContent = it.path;
    $('d-download').href = url(it.path);
    $('d-download').setAttribute('download', it.file);
    $('d-open').href = url(it.path);
    var body = $('d-body');
    body.innerHTML = '';

    if (it.kind === 'img') {
      var pv = el('div', 'preview');
      var img = el('img');
      img.src = url(it.path);
      pv.appendChild(img);
      body.appendChild(pv);
      var meta = el('div', 'meta');
      meta.innerHTML =
        '尺寸：<b>' + it.w + ' × ' + it.h + '</b>　大小：<b>' + it.sizeText + '</b>' +
        (it.frames ? '<br>图集帧数：<b>' + it.frames + '</b>' +
          (it.precut ? '　逻辑画布：<b>' + it.precut[0] + '×' + it.precut[1] + '</b>' : '') : '');
      body.appendChild(meta);
      if (it.frames) renderFrames(body, it);
    } else if (it.kind === 'audio') {
      var m2 = el('div', 'meta');
      m2.innerHTML = '时长：<b>' + it.dur + 's</b>　采样率：<b>' + it.rate + ' Hz</b>' +
        '　声道：<b>' + (it.ch === 1 ? '单声道' : '立体声') + '</b>　大小：<b>' + it.sizeText + '</b>';
      body.appendChild(m2);
      var au = el('audio');
      au.controls = true;
      au.src = url(it.path);
      body.appendChild(au);
    } else if (it.kind === 'json') {
      var m3 = el('div', 'meta', '读取中…');
      body.appendChild(m3);
      var pre = el('pre', 'json', '');
      body.appendChild(pre);
      fetchJSON(url(it.path)).then(function (d) {
        var objs = (d.objects || []).filter(function (o) { return o.type !== 'hiddenElement'; });
        var cnt = {};
        objs.forEach(function (o) { cnt[o.type] = (cnt[o.type] || 0) + 1; });
        var parts = Object.keys(cnt).map(function (k) { return k + '×' + cnt[k]; });
        m3.innerHTML = '关卡：<b>' + (d.source || it.name) + '</b>　画布：<b>' +
          (d.canvas ? d.canvas.width + '×' + d.canvas.height : '?') + '</b><br>对象：<b>' +
          parts.join('、') + '</b>';
        pre.textContent = JSON.stringify(d, null, 2);
      }).catch(function (e) { m3.textContent = '读取失败：' + e.message; });
    } else if (it.kind === 'sb3') {
      var m4 = el('div', 'meta');
      m4.innerHTML = '工程大小：<b>' + it.sizeText + '</b><br>' +
        '用法：下载后拖进 TurboWarp（或 文件 → 打开）即可运行。<br>' +
        (it.name === 'ctr_high'
          ? '这是 <b>10 关整包</b>，通关后自动进入下一关。'
          : '这是 <b>单关版</b>，只含 1 关，适合一节课练一关。');
      body.appendChild(m4);
    } else if (it.kind === 'font') {
      var fam = 'demo-' + it.name.replace(/[^A-Za-z0-9]/g, '');
      var st = document.createElement('style');
      st.textContent = '@font-face{font-family:"' + fam + '";src:url("' + url(it.path) + '");}';
      document.head.appendChild(st);
      var demo = el('div', 'font-demo',
        'Cut the Rope　0123456789<br>滑动手指即可剪断绳索' +
        '<small>字体：' + it.file + '　大小：' + it.sizeText + '（下方可改文字）</small>');
      demo.style.fontFamily = '"' + fam + '", sans-serif';
      body.appendChild(demo);
      var ta = el('input');
      ta.type = 'text';
      ta.value = 'Cut the Rope · 糖果 · 0123';
      ta.style.cssText = 'width:100%;margin-top:12px;padding:10px 12px;border-radius:10px;' +
        'border:1px solid #6d471f;background:#1b1005;color:#fbf1dc;font-size:14px';
      ta.oninput = function () {
        demo.firstChild.nodeValue = ta.value + '　';
      };
      body.appendChild(ta);
    }
  }

  function closeItem() {
    $('drawer').hidden = true;
    $('mask').hidden = true;
    state.item = null;
  }

  /* ---------------- 图集逐帧 ---------------- */
  function renderFrames(body, it) {
    var head = el('div', 'frames-h');
    head.innerHTML = '<span>逐帧预览（点一帧看细节）</span><span>' + it.frames + ' 帧</span>';
    body.appendChild(head);
    var wrap = el('div', 'frames');
    var big = el('div', 'frame-big');
    body.appendChild(wrap);
    body.appendChild(big);

    function load() {
      var src = FRAMES[it.path];
      if (!src) { head.textContent = '没有读到帧信息'; return; }
      src.frames.forEach(function (f, i) {
        var fw = f[2], fh = f[3];
        var k = Math.min(1, 92 / Math.max(fw, fh, 1));
        var box = el('div', 'fr');
        var inner = el('i');
        inner.style.width = Math.max(2, Math.round(fw * k)) + 'px';
        inner.style.height = Math.max(2, Math.round(fh * k)) + 'px';
        inner.style.backgroundImage = 'url("' + url(it.path) + '")';
        inner.style.backgroundPosition = (-f[0] * k) + 'px ' + (-f[1] * k) + 'px';
        inner.style.backgroundSize = (it.w * k) + 'px ' + (it.h * k) + 'px';
        box.title = '第 ' + (i + 1) + ' 帧';
        box.appendChild(inner);
        box.onclick = function () {
          var on = wrap.querySelector('.fr.on');
          if (on) on.classList.remove('on');
          box.classList.add('on');
          showFrame(big, it, f, i, src);
        };
        wrap.appendChild(box);
      });
      if (src.frames.length) {
        var first = wrap.firstChild;
        first.classList.add('on');
        showFrame(big, it, src.frames[0], 0, src);
      }
    }
    if (FRAMES) { load(); return; }
    fetchJSON('data/frames.json').then(function (d) { FRAMES = d; load(); })
      .catch(function () { head.textContent = '帧数据读取失败'; });
  }

  function showFrame(big, it, f, i, src) {
    big.innerHTML = '';
    var k = Math.min(2, Math.max(0.5, 280 / Math.max(f[2], f[3], 1)));
    var box = el('div', 'box');
    var inner = el('i');
    inner.style.width = Math.round(f[2] * k) + 'px';
    inner.style.height = Math.round(f[3] * k) + 'px';
    inner.style.backgroundImage = 'url("' + url(it.path) + '")';
    inner.style.backgroundPosition = (-f[0] * k) + 'px ' + (-f[1] * k) + 'px';
    inner.style.backgroundSize = (it.w * k) + 'px ' + (it.h * k) + 'px';
    box.appendChild(inner);
    var info = el('div', 'info');
    info.innerHTML = '第 <b>' + (i + 1) + '</b> / ' + src.frames.length + ' 帧<br>' +
      '源矩形：<b>x=' + f[0] + ' y=' + f[1] + ' w=' + f[2] + ' h=' + f[3] + '</b><br>' +
      '锚点偏移：<b>' + f[4] + ', ' + f[5] + '</b>' +
      (src.w ? '<br>逻辑画布：<b>' + src.w + '×' + src.h + '</b>' : '');
    big.appendChild(box);
    big.appendChild(info);
  }

  /* ---------------- 交互 ---------------- */
  function bind() {
    var q = $('q');
    var timer = null;
    q.oninput = function () {
      clearTimeout(timer);
      timer = setTimeout(function () {
        state.q = q.value;
        renderGrid();
      }, 120);
    };
    $('d-close').onclick = closeItem;
    $('mask').onclick = closeItem;
    $('d-copy').onclick = function () {
      var p = state.item ? state.item.path : '';
      var done = function () {
        $('d-copy').textContent = '已复制';
        setTimeout(function () { $('d-copy').textContent = '复制路径'; }, 1200);
      };
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(p).then(done);
      } else {
        var ta = document.createElement('textarea');
        ta.value = p;
        document.body.appendChild(ta);
        ta.select();
        try { document.execCommand('copy'); done(); } catch (e) {}
        document.body.removeChild(ta);
      }
    };
    document.addEventListener('keydown', function (e) {
      if (e.key === 'Escape') closeItem();
      if (e.key === '/' && document.activeElement !== q) {
        e.preventDefault();
        q.focus();
      }
    });
  }

  function boot() {
    fetchJSON('data/manifest.json').then(function (m) {
      MAN = m;
      $('stat').textContent = m.count + ' 个素材 · ' + m.sizeText + ' · 扫描于 ' + m.generated;
      renderGroups();
      renderGrid();
      bind();
    }).catch(function (e) {
      $('stat').textContent = '素材清单读取失败，请用 server.py 启动（' + e.message + '）';
    });
  }

  boot();
}());
