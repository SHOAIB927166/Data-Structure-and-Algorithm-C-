
const STYLES = [
  { id: "photo",   label: "Photoreal",  detail: "photorealistic, shot on a 35mm lens, natural light, fine skin and material texture" },
  { id: "cinema",  label: "Cinematic",  detail: "cinematic still, dramatic lighting, shallow depth of field, anamorphic film grain" },
  { id: "paint",   label: "Oil paint",  detail: "oil painting, visible brush strokes, rich pigments, gallery-quality canvas texture" },
  { id: "anime",   label: "Anime",      detail: "anime illustration, clean line art, vivid cel shading, expressive color palette" },
  { id: "3d",      label: "3D render",  detail: "3D render, soft global illumination, physically based materials, studio quality" },
  { id: "ink",     label: "Ink sketch", detail: "pen and ink sketch, cross-hatching, expressive linework, off-white paper" }
];
const FORMATS = [
  { id: "square",    label: "Square",    w: 1024, h: 1024 },
  { id: "landscape", label: "Landscape", w: 1280, h: 720 },
  { id: "portrait",  label: "Portrait",  w: 720,  h: 1280 }
];

// API options.
const CONFIG = {
  // "local" = refine in the browser (instant, no network).
  // "api"   = ask the free Pollinations text model to write the prompt.
  refineMode: "local",
  imageApi: "https://image.pollinations.ai/prompt/",   // image generator (no key needed)
  textApi: "https://text.pollinations.ai/",            // used only when refineMode is "api"
  imageModel: "flux",
  maxHistory: 12,                                       // thumbnails kept in the gallery
  storageKey: "prompt-foundry-history"
};

/* ---------- 2. PAGE ELEMENTS ---------- */
const $ = (id) => document.getElementById(id);
const el = {
  raw: $("rawPrompt"), rawError: $("rawError"), refined: $("refinedPrompt"),
  styleChips: $("styleChips"), formatChips: $("formatChips"),
  refineBtn: $("refineBtn"), clearBtn: $("clearBtn"),
  castBtn: $("castBtn"), reRefineBtn: $("reRefineBtn"),
  downloadBtn: $("downloadBtn"), recastBtn: $("recastBtn"), newBtn: $("newBtn"),
  cardRefined: $("card-refined"), cardResult: $("card-result"), cardGallery: $("card-gallery"),
  frame: $("frame"), img: $("resultImg"), castError: $("castError"),
  history: $("history"), galleryBtn: $("galleryBtn"), clearHistoryBtn: $("clearHistoryBtn")
};

const state = { style: STYLES[0], format: FORMATS[0], busy: false, current: null, history: [] };

/* ---------- 3. HELPERS ---------- */

// Smoothly scroll a section into view once it appears.
function reveal(card) {
  card.hidden = false;
  requestAnimationFrame(() => card.scrollIntoView({ behavior: "smooth", block: "start" }));
}

// Disable every button while a request runs (prevents double clicks).
function setBusy(isBusy) {
  state.busy = isBusy;
  [el.refineBtn, el.clearBtn, el.castBtn, el.reRefineBtn, el.downloadBtn, el.recastBtn, el.newBtn]
    .forEach((b) => (b.disabled = isBusy));
  // Download needs a finished image.
  if (!isBusy && !state.current) el.downloadBtn.disabled = true;
}

function showError(node, message) {
  node.textContent = message;
  node.hidden = !message;
}

// Builds the chip buttons for styles and formats (radio-group behaviour).
function buildChips(container, items, key) {
  items.forEach((item, i) => {
    const b = document.createElement("button");
    b.type = "button";
    b.className = "chip";
    b.setAttribute("role", "radio");
    b.textContent = item.label;
    b.addEventListener("click", () => {
      if (state.busy) return;
      state[key] = item;
      paint();
    });
    container.appendChild(b);
  });
  function paint() {
    [...container.children].forEach((b, i) => b.setAttribute("aria-checked", String(items[i] === state[key])));
  }
  paint();
  container.paint = paint;
}

/* ---------- 4. REFINING ---------- */

// Local refiner: turns a rough idea into a structured prompt.
function refineLocally(idea, style, format) {
  const shape = format.w > format.h ? "wide horizontal composition"
              : format.w < format.h ? "tall vertical composition" : "balanced square composition";
  return [
    `Subject: ${idea.replace(/[.\s]+$/, "")}.`,
    `Style: ${style.detail}.`,
    `Composition: ${shape}, clear focal point, strong foreground, midground and background layers.`,
    `Lighting and color: deliberate light direction, harmonious palette, rich contrast.`,
    `Detail: highly detailed, sharp focus, no text, no watermark.`
  ].join("\n");
}

// Optional API refiner (refineMode: "api").
async function refineWithApi(idea, style, format) {
  const system = "You write prompts for image generators. Reply with one prompt of 60 words or fewer. No preface, no quotes.";
  const ask = `Idea: ${idea}. Style: ${style.detail}. Shape: ${format.label}.`;
  const url = `${CONFIG.textApi}${encodeURIComponent(ask)}?system=${encodeURIComponent(system)}`;
  const res = await fetch(url);
  if (!res.ok) throw new Error("Text service returned " + res.status);
  return (await res.text()).trim();
}

async function refine() {
  if (state.busy) return;
  const idea = el.raw.value.trim();
  if (idea.length < 3) {
    showError(el.rawError, "Type a few words describing what you want to see.");
    el.raw.focus();
    return;
  }
  showError(el.rawError, "");
  setBusy(true);
  el.refineBtn.textContent = "Refining...";
  try {
    el.refined.value = CONFIG.refineMode === "api"
      ? await refineWithApi(idea, state.style, state.format)
      : refineLocally(idea, state.style, state.format);
    reveal(el.cardRefined);
  } catch (err) {
    // If the API fails, fall back to the local refiner so the user is never stuck.
    el.refined.value = refineLocally(idea, state.style, state.format);
    showError(el.rawError, "The online refiner is unavailable, so the built-in one was used.");
    reveal(el.cardRefined);
  } finally {
    el.refineBtn.textContent = "Refine prompt";
    setBusy(false);
  }
}

/* ---------- 5. CASTING ---------- */

function buildImageUrl(prompt, format) {
  const seed = Math.floor(Math.random() * 1e9);
  const params = new URLSearchParams({
    width: format.w, height: format.h, seed, model: CONFIG.imageModel, nologo: "true"
  });
  return `${CONFIG.imageApi}${encodeURIComponent(prompt)}?${params}`;
}

function cast() {
  if (state.busy) return;
  const prompt = el.refined.value.trim().replace(/\s*\n\s*/g, " ");
  if (!prompt) return;

  setBusy(true);
  state.current = null;
  showError(el.castError, "");
  el.castBtn.textContent = "Casting...";
  el.img.hidden = true;
  el.frame.classList.add("loading");
  el.frame.style.aspectRatio = `${state.format.w} / ${state.format.h}`;
  reveal(el.cardResult);

  const url = buildImageUrl(prompt, state.format);
  const loader = new Image();
  loader.onload = () => {
    el.img.src = url;
    el.img.alt = prompt;
    el.img.hidden = false;
    el.frame.classList.remove("loading");
    el.frame.style.aspectRatio = "";
    state.current = { url, prompt };
    addToHistory(state.current);
    finishCast();
  };
  loader.onerror = () => {
    el.frame.classList.remove("loading");
    showError(el.castError, "The image service did not respond. Wait a moment, then choose Cast again.");
    finishCast();
  };
  loader.src = url;
}

function finishCast() {
  el.castBtn.textContent = "Cast image";
  setBusy(false);
}

// Download the image; if the browser blocks the direct save, open it in a new tab.
async function download() {
  if (!state.current || state.busy) return;
  try {
    const blob = await (await fetch(state.current.url)).blob();
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = "prompt-foundry-" + Date.now() + ".png";
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 2000);
  } catch (e) {
    window.open(state.current.url, "_blank", "noopener");
  }
}

/* ---------- 6. GALLERY / HISTORY ---------- */

function loadHistory() {
  try { state.history = JSON.parse(localStorage.getItem(CONFIG.storageKey)) || []; }
  catch (e) { state.history = []; }
}
function saveHistory() {
  try { localStorage.setItem(CONFIG.storageKey, JSON.stringify(state.history)); } catch (e) { /* storage may be blocked */ }
}
function addToHistory(item) {
  state.history.unshift(item);
  state.history = state.history.slice(0, CONFIG.maxHistory);
  saveHistory();
  renderHistory();
}
function renderHistory() {
  el.history.innerHTML = "";
  el.cardGallery.hidden = state.history.length === 0;
  state.history.forEach((item) => {
    const li = document.createElement("li");
    const b = document.createElement("button");
    b.type = "button";
    b.className = "thumb";
    b.setAttribute("aria-label", "Show image: " + item.prompt);
    const img = document.createElement("img");
    img.src = item.url; img.alt = ""; img.loading = "lazy";
    const cap = document.createElement("span");
    cap.textContent = item.prompt;
    b.append(img, cap);
    b.addEventListener("click", () => {
      if (state.busy) return;
      state.current = item;
      el.img.src = item.url; el.img.alt = item.prompt; el.img.hidden = false;
      el.frame.classList.remove("loading"); el.frame.style.aspectRatio = "";
      showError(el.castError, "");
      el.downloadBtn.disabled = false;
      reveal(el.cardResult);
    });
    li.appendChild(b);
    el.history.appendChild(li);
  });
}

/* ---------- 7. WIRING ---------- */

buildChips(el.styleChips, STYLES, "style");
buildChips(el.formatChips, FORMATS, "format");
loadHistory();
renderHistory();

el.refineBtn.addEventListener("click", refine);
el.reRefineBtn.addEventListener("click", refine);
el.castBtn.addEventListener("click", cast);
el.recastBtn.addEventListener("click", cast);
el.downloadBtn.addEventListener("click", download);
el.clearBtn.addEventListener("click", () => { el.raw.value = ""; showError(el.rawError, ""); el.raw.focus(); });
el.newBtn.addEventListener("click", () => {
  el.cardRefined.hidden = true; el.cardResult.hidden = true; state.current = null;
  el.raw.value = ""; el.raw.focus();
  window.scrollTo({ top: 0, behavior: "smooth" });
});
el.galleryBtn.addEventListener("click", () => {
  if (state.history.length) el.cardGallery.scrollIntoView({ behavior: "smooth", block: "start" });
  else showError(el.rawError, "The gallery is empty. Cast an image and it will appear here.");
});
el.clearHistoryBtn.addEventListener("click", () => { state.history = []; saveHistory(); renderHistory(); });
// Ctrl/Cmd + Enter in the raw box refines.
el.raw.addEventListener("keydown", (e) => { if ((e.ctrlKey || e.metaKey) && e.key === "Enter") refine(); });
setBusy(false);