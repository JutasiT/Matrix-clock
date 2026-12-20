// Matrix clock project site: hash navigation, markdown pages, image sheets, lightbox.
const REPO = 'https://github.com/JutasiT/Matrix-clock';
const RAW = 'https://raw.githubusercontent.com/JutasiT/Matrix-clock/main/';

function show() {
  const id = (location.hash || '#overview').slice(1);
  const page = document.getElementById(id) || document.getElementById('overview');
  document.querySelectorAll('.page').forEach(p => p.classList.toggle('active', p === page));
  document.querySelectorAll('#nav a').forEach(a => a.classList.toggle('on', a.getAttribute('href') === '#' + page.id));
  requestAnimationFrame(() => window.scrollTo({ top: 0, behavior: 'instant' }));
}
window.addEventListener('hashchange', show);

// Resolve a link found in a repo markdown file to a GitHub URL.
function resolve(href, repoPath, raw) {
  if (!href || /^(https?:|mailto:|#)/.test(href)) return href;
  const base = repoPath.split('/').slice(0, -1);
  for (const part of href.split('/')) {
    if (part === '..') base.pop(); else if (part !== '.') base.push(part);
  }
  const p = base.join('/');
  return raw ? RAW + p : `${REPO}/blob/main/${p}`;
}

async function loadMarkdown(el) {
  const repoPath = el.dataset.repo;
  try {
    const r = await fetch(el.dataset.src);
    if (!r.ok) throw new Error(r.status);
    el.innerHTML = marked.parse(await r.text());
    el.querySelectorAll('a[href]').forEach(a => a.href = resolve(a.getAttribute('href'), repoPath, false));
    el.querySelectorAll('img[src]').forEach(i => i.src = resolve(i.getAttribute('src'), repoPath, true));
    el.querySelectorAll('table').forEach(t => { const w = document.createElement('div'); w.className = 'tw'; t.replaceWith(w); w.appendChild(t); });
  } catch (e) {
    el.innerHTML = `<p>Could not load this page. Open it on <a href="${REPO}/blob/main/${repoPath}">GitHub</a>.</p>`;
  }
}

function sheets(id, files, labels) {
  const box = document.getElementById(id);
  files.forEach((f, i) => {
    const fig = document.createElement('figure');
    fig.innerHTML = `<img loading="lazy" src="${f}" alt="${labels[i]}"><figcaption>${labels[i]}</figcaption>`;
    box.appendChild(fig);
  });
}

sheets('sheets', [1, 2, 3, 4].map(n => `files/schematic/schematic_sheet${n}.png`),
  ['Sheet 1: power supply 230 V AC / 5 V DC', 'Sheet 2: controller and LED data chain', 'Sheet 3: sensors and control knobs', 'Sheet 4: device list and GPIO map']);
sheets('drawpages', [1, 2, 3, 4, 5, 6].map(n => `files/cad/drawings/assembly_drawing_v8_p${n}.png`),
  ['Page 1: overview', 'Page 2: where everything mounts', 'Page 3: middle section', 'Page 4: top and ends', 'Page 5: display unit, in from the front', 'Page 6: bottom and cooling']);

sheets('guidepages', Array.from({ length: 18 }, (_, i) => `files/cad/guide/guide_${String(i).padStart(2, '0')}.png`),
  Array.from({ length: 18 }, (_, i) => i === 0 ? 'Cover and safety' : `Step ${i}`));

const lb = document.getElementById('lightbox');
document.addEventListener('click', e => {
  const img = e.target.closest('.sheets img, .gallery img');
  if (img) { lb.querySelector('img').src = img.src; lb.hidden = false; return; }
  if (e.target.closest('#lightbox')) lb.hidden = true;
});
document.addEventListener('keydown', e => { if (e.key === 'Escape') lb.hidden = true; });

document.querySelectorAll('article.md').forEach(loadMarkdown);
show();
