/* 割绳子素材库 · 前端（原生 JS，兼容 Win7 上的 Chrome） */
(function () {
  'use strict';

  var MAN = null;
  var FRAMES = null;
  var state = { view: 'course', group: 'char', q: '', item: null };
  var VIEWS = ['course', 'assets', 'game'];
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

  /* ---------------- 面板切换（课程 / 素材 / 游戏） ---------------- */
  function switchView(v) {
    if (VIEWS.indexOf(v) < 0) v = 'course';
    state.view = v;
    var btns = $('tabs').getElementsByTagName('button');
    for (var i = 0; i < btns.length; i++) {
      btns[i].className = btns[i].getAttribute('data-view') === v ? 'on' : '';
    }
    VIEWS.forEach(function (k) { $('view-' + k).hidden = k !== v; });
    $('search').hidden = v !== 'assets';
    if (v === 'course' && $('course-frame').getAttribute('src') === 'about:blank') {
      $('course-frame').src = '/course/index.html';
    }
    if (v === 'game') renderGame();
    if (location.hash !== '#' + v) {
      if (history.replaceState) history.replaceState(null, '', '#' + v);
      else location.hash = v;
    }
  }

  function bindTabs() {
    var btns = $('tabs').getElementsByTagName('button');
    for (var i = 0; i < btns.length; i++) {
      btns[i].onclick = function () { switchView(this.getAttribute('data-view')); };
    }
    window.onhashchange = function () { switchView((location.hash || '').replace('#', '')); };
  }

  /* ---------------- 游戏工程 ---------------- */
  function renderGame() {
    var box = $('game-body');
    if (!MAN) { box.textContent = '正在读取工程清单…'; return; }
    var g = MAN.groups.filter(function (x) { return x.id === 'pack'; })[0];
    box.innerHTML = '';
    if (!g) { box.textContent = '没有找到游戏工程（build/high 目录为空）。'; return; }

    var main = null;
    var levels = [];
    g.items.forEach(function (it) {
      if (it.path.indexOf('/levels/') >= 0) levels.push(it);
      else if (it.file === 'ctr_high.sb3') main = it;
    });

    if (main) {
      var hero = el('div', 'game-main');
      var candy = el('img', 'gm-candy');
      candy.src = '/build/high/images/candy_01_hd.png';
      candy.alt = '糖果';
      hero.appendChild(candy);
      var txt = el('div', 'gm-txt');
      txt.appendChild(el('h3', null, 'ctr_high.sb3 · 10 关整包'));
      txt.appendChild(el('p', null, '完整复刻工程，10 关数据驱动，切绳 / 星星 / 泡泡 / 通关判定齐全。文件 ' +
        main.sizeText + '。'));
      hero.appendChild(txt);
      var a = el('a', 'btn', '下载整包');
      a.href = url(main.path);
      a.setAttribute('download', main.file);
      hero.appendChild(a);
      box.appendChild(hero);
    }

    if (levels.length) {
      box.appendChild(el('div', 'game-head',
        '<h2 style="font-size:18px;margin-top:22px">单关工程</h2>' +
        '<p>只含 1 关，适合一节课只练一关；导入方式与整包相同。</p>'));
      var grid = el('div', 'game-grid');
      levels.forEach(function (it) {
        var m = /_1_(\d+)$/.exec(it.name);
        var card = el('div', 'game-card');
        if (m) {
          var th = el('img', 'gc-thumb');
          th.loading = 'lazy';
          th.alt = '第 ' + m[1] + ' 关';
          th.src = '/build/high/images/lab_' + (parseInt(m[1], 10) - 1) + '.png';
          card.appendChild(th);
        }
        card.appendChild(el('div', 'gc-lv', m ? 'Lv ' + m[1] : it.name));
        card.appendChild(el('div', 'gc-file', it.file + ' · ' + it.sizeText));
        var a2 = el('a', 'btn', '下载单关');
        a2.href = url(it.path);
        a2.setAttribute('download', it.file);
        card.appendChild(a2);
        grid.appendChild(card);
      });
      box.appendChild(grid);
    }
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
    $('man-stat').textContent = '当前 ' + list.length + ' 个 / 共 ' + MAN.count + ' 个';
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
    fetchJSON('data/frames.json?v=20261228').then(function (d) { FRAMES = d; load(); })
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
      if (e.key === '/' && state.view === 'assets' && document.activeElement !== q) {
        e.preventDefault();
        q.focus();
      }
    });
  }

  function boot() {
    bindTabs();
    switchView((location.hash || '').replace('#', '') || 'course');
    fetchJSON('data/manifest.json?v=20261228').then(function (m) {
      MAN = m;
      $('man-stat').textContent = m.count + ' 个素材 · ' + m.sizeText;
      $('foot-stat').textContent = m.count + ' 个素材 · 扫描于 ' + m.generated;
      renderGroups();
      renderGrid();
      bind();
      if (state.view === 'game') renderGame();
    }).catch(function (e) {
      $('man-stat').textContent = '素材清单读取失败，请用 server.py 启动（' + e.message + '）';
      $('game-body').textContent = '工程清单读取失败，请用 server.py 启动（' + e.message + '）';
    });
  }

  boot();
}());
