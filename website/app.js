'use strict';
const $ = id => document.getElementById(id);
const languageButtons = [...document.querySelectorAll('[data-language]')];
let language = 'en';
try {
  const saved = localStorage.getItem('yardbot-language');
  if (Object.hasOwn(translations, saved)) language = saved;
} catch { /* Language switching works when browser storage is unavailable. */ }
const t = key => translations[language][key];
let scenario = 'patrol', stage = 0, running = false, started = false;
let elapsed = 0, lastTime = null, frame = null, found = 0;
const duration = 20000;
const route = $('route');
const total = route.getTotalLength();
const points = [{x:153,y:348},{x:225,y:273},{x:374,y:218},{x:550,y:207},{x:605,y:369},{x:345,y:383},{x:153,y:348}];
let distance = 0;
const thresholds = [];
for (let i = 1; i < points.length; i++) {
  distance += Math.hypot(points[i].x - points[i-1].x, points[i].y - points[i-1].y);
  if (i <= 4) thresholds.push(distance / total);
}

function renderEvents() {
  if (found === 0) {
    $('mission-events').innerHTML = `<div class="event-empty"><span>↗</span><p>${t('mission.empty')}</p></div>`;
    return;
  }
  $('mission-events').replaceChildren(...t('scenarios')[scenario].events.slice(0, found).map((text, index) => {
    const row = document.createElement('div');
    row.className = 'event';
    const number = document.createElement('span');
    number.className = 'event-number';
    number.textContent = index + 1;
    const label = document.createElement('span');
    label.textContent = text;
    row.append(number, label);
    return row;
  }));
}

function renderMission() {
  const mission = t('scenarios')[scenario];
  const complete = elapsed >= duration;
  const state = complete ? 'done' : running ? 'running' : started ? 'paused' : 'ready';
  const action = complete ? 'repeat' : running ? 'pause' : started ? 'resume' : 'start';
  $('mission-state').textContent = t('mission.' + state);
  $('mission-heading').textContent = complete ? mission.done : mission.title;
  $('mission-description').textContent = mission.description;
  $('map-time').textContent = mission.time;
  $('play-button').innerHTML = `${t('mission.' + action)} <span>${complete ? '↺' : running ? 'Ⅱ' : '▷'}</span>`;
  $('point-count').textContent = `${found} / 4 ${t('mission.points')}`;
}

function applyLanguage(next) {
  if (!Object.hasOwn(translations, next)) return;
  language = next;
  document.documentElement.lang = language;
  document.querySelectorAll('[data-i18n]').forEach(element => { element.innerHTML = t(element.dataset.i18n); });
  for (const attribute of ['aria-label', 'alt', 'title', 'content']) {
    document.querySelectorAll(`[data-i18n-${attribute}]`).forEach(element => {
      element.setAttribute(attribute, t(element.getAttribute(`data-i18n-${attribute}`)));
    });
  }
  languageButtons.forEach(button => button.setAttribute('aria-pressed', String(button.dataset.language === language)));
  renderMission();
  renderEvents();
  selectStage(stage);
  try { localStorage.setItem('yardbot-language', language); } catch { /* Optional preference storage. */ }
}

function update() {
  const ratio = Math.min(elapsed / duration, 1);
  const pos = route.getPointAtLength(total * ratio);
  $('robot-position').setAttribute('transform', `translate(${pos.x} ${pos.y})`);
  $('mission-progress').value = ratio * 100;
  $('progress-value').textContent = Math.round(ratio * 100) + '%';
  const previous = found;
  while (found < 4 && ratio >= thresholds[found]) {
    $('marker-' + found).classList.add('found');
    found++;
  }
  if (previous !== found) renderEvents();
  $('point-count').textContent = `${found} / 4 ${t('mission.points')}`;
}

function tick(now) {
  if (!running) return;
  if (lastTime !== null) elapsed += Math.min(now - lastTime, 100);
  lastTime = now;
  update();
  if (elapsed >= duration) {
    running = false;
    lastTime = null;
    renderMission();
    return;
  }
  frame = requestAnimationFrame(tick);
}

function reset() {
  running = false;
  started = false;
  cancelAnimationFrame(frame);
  lastTime = null;
  elapsed = 0;
  found = 0;
  document.querySelectorAll('.map-marker').forEach(marker => marker.classList.remove('found'));
  document.querySelector('.map-panel').classList.toggle('night', scenario === 'night');
  renderMission();
  renderEvents();
  update();
}

$('play-button').addEventListener('click', () => {
  if (running) {
    running = false;
    lastTime = null;
    cancelAnimationFrame(frame);
    renderMission();
    return;
  }
  if (elapsed >= duration) reset();
  started = true;
  running = true;
  lastTime = null;
  renderMission();
  frame = requestAnimationFrame(tick);
});
$('reset-button').addEventListener('click', reset);
document.querySelectorAll('.scenario').forEach(button => button.addEventListener('click', () => {
  scenario = button.dataset.scenario;
  document.querySelectorAll('.scenario').forEach(other => {
    const active = other === button;
    other.classList.toggle('active', active);
    other.setAttribute('aria-pressed', String(active));
  });
  reset();
}));

const tabs = [...document.querySelectorAll('.stage-tab')];
function selectStage(index, focus = false) {
  stage = index;
  tabs.forEach((tab, i) => {
    tab.classList.toggle('active', i === index);
    tab.setAttribute('aria-selected', String(i === index));
    tab.tabIndex = i === index ? 0 : -1;
  });
  const selected = t('stages')[index];
  $('stage-label').textContent = selected.label;
  $('stage-title').textContent = selected.title;
  $('stage-description').textContent = selected.description;
  $('stage-result').textContent = selected.result;
  $('stage-features').replaceChildren(...selected.features.map(text => {
    const li = document.createElement('li');
    li.textContent = text;
    return li;
  }));
  $('stage-panel').setAttribute('aria-labelledby', 'stage-tab-' + index);
  if (focus) tabs[index].focus();
}
tabs.forEach((tab, i) => {
  tab.addEventListener('click', () => selectStage(i));
  tab.addEventListener('keydown', event => {
    let next;
    if (event.key === 'ArrowRight') next = (i + 1) % tabs.length;
    else if (event.key === 'ArrowLeft') next = (i + tabs.length - 1) % tabs.length;
    else if (event.key === 'Home') next = 0;
    else if (event.key === 'End') next = tabs.length - 1;
    else return;
    event.preventDefault();
    selectStage(next, true);
  });
});
languageButtons.forEach(button => button.addEventListener('click', () => applyLanguage(button.dataset.language)));
applyLanguage(language);
