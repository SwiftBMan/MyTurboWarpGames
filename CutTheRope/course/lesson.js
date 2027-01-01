/* 课程页面公共交互：点击图片/示意图放大查看 */
(function(){
  var overlay = null, box = null, cap = null;

  function ensure(){
    if (overlay) return;
    overlay = document.createElement('div');
    overlay.className = 'lightbox';
    overlay.setAttribute('role', 'dialog');
    overlay.setAttribute('aria-modal', 'true');
    overlay.setAttribute('aria-label', '查看大图');

    var closeBtn = document.createElement('button');
    closeBtn.type = 'button';
    closeBtn.className = 'lightbox-close';
    closeBtn.setAttribute('aria-label', '关闭');
    closeBtn.textContent = '×';

    box = document.createElement('div');
    box.className = 'lightbox-body';

    cap = document.createElement('div');
    cap.className = 'lightbox-cap';

    overlay.appendChild(closeBtn);
    overlay.appendChild(box);
    overlay.appendChild(cap);
    document.body.appendChild(overlay);

    closeBtn.addEventListener('click', close);
    overlay.addEventListener('click', function(e){
      if (e.target === overlay) close();
    });
    document.addEventListener('keydown', function(e){
      if (e.key === 'Escape') close();
    });
  }

  function close(){
    if (!overlay) return;
    overlay.classList.remove('open');
    document.body.classList.remove('lightbox-on');
    box.innerHTML = '';
    cap.textContent = '';
  }

  function open(fig){
    ensure();
    box.innerHTML = '';
    cap.textContent = '';

    var wrap = fig.querySelector('.svg-wrap') || fig;
    var svg = wrap.querySelector('svg');
    var img = wrap.querySelector('img');

    if (svg){
      var clone = svg.cloneNode(true);
      clone.removeAttribute('width');
      clone.removeAttribute('height');
      clone.style.display = 'block';
      clone.style.maxWidth = 'none';
      clone.style.maxHeight = 'none';

      var vb = (svg.getAttribute('viewBox') || '').trim().split(/\s+/).map(Number);
      var ratio = (vb.length === 4 && vb[2] > 0 && vb[3] > 0) ? vb[2] / vb[3] : 4 / 3;
      var maxW = Math.min(window.innerWidth * 0.94, 1600);
      var maxH = window.innerHeight * 0.82;
      var w = maxW, h = w / ratio;
      if (h > maxH){ h = maxH; w = h * ratio; }
      clone.style.width = Math.round(w) + 'px';
      clone.style.height = Math.round(h) + 'px';
      box.appendChild(clone);
    } else if (img){
      var ci = img.cloneNode(true);
      ci.style.maxWidth = '94vw';
      ci.style.maxHeight = '82vh';
      ci.style.width = 'auto';
      ci.style.height = 'auto';
      ci.style.borderRadius = '10px';
      box.appendChild(ci);
    } else {
      return;
    }

    var fc = fig.querySelector('figcaption');
    cap.textContent = fc ? fc.innerText : '';
    overlay.classList.add('open');
    document.body.classList.add('lightbox-on');
  }

  function init(){
    var figs = document.querySelectorAll('.figure');
    Array.prototype.forEach.call(figs, function(fig){
      if (fig.dataset.zoomReady) return;
      fig.dataset.zoomReady = '1';
      fig.classList.add('zoomable');
      fig.title = '点击放大查看';
      fig.setAttribute('tabindex', '0');
      fig.setAttribute('role', 'button');
      fig.addEventListener('click', function(e){
        e.preventDefault();
        open(fig);
      });
      fig.addEventListener('keydown', function(e){
        if (e.key === 'Enter' || e.key === ' '){
          e.preventDefault();
          open(fig);
        }
      });
    });
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
  } else {
    init();
  }
})();
