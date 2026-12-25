const MAX_SIDE = 640;     // bigger photos are shrunk to this first
const SMALLEST = 0.3;     // the sliders stop at 30% of the original size
const FRAME_BUDGET = 12;  // milliseconds of carving per frame, so the page stays smooth

const $ = (id) => document.getElementById(id);
const carved = $("carved");
const scaled = $("scaled");
const widthSlider = $("width");
const heightSlider = $("height");
const controls = [widthSlider, heightSlider, $("play"), $("reset"), $("save")];

let cpp = null;            // the compiled C++ code
let original = null;       // canvas holding the photo at full size
let target = { width: 0, height: 0 };
let playing = false;
let frameQueued = false;
let timing = { ms: 0, seams: 0 };

// ---------- loading ----------

async function loadPhoto(url) {
  const image = new Image();
  image.src = url;
  await image.decode();

  const shrink = Math.min(1, MAX_SIDE / Math.max(image.naturalWidth, image.naturalHeight));
  const canvas = document.createElement("canvas");
  canvas.width = Math.max(1, Math.round(image.naturalWidth * shrink));
  canvas.height = Math.max(1, Math.round(image.naturalHeight * shrink));
  const context = canvas.getContext("2d");
  // see-through areas become white
  context.fillStyle = "#fff";
  context.fillRect(0, 0, canvas.width, canvas.height);
  context.drawImage(image, 0, 0, canvas.width, canvas.height);

  original = canvas;
  startOver();
}

function startOver() {
  const { width, height } = original;
  const pixels = original.getContext("2d").getImageData(0, 0, width, height).data;
  const address = cpp._load_begin(width, height);
  cpp.HEAPU8.set(pixels, address);
  cpp._load_end();

  setUpSlider(widthSlider, width);
  setUpSlider(heightSlider, height);
  document.querySelector(".stage").style.setProperty("--shape", `${width} / ${height}`);
  controls.forEach((control) => (control.disabled = false));

  target = { width, height };
  timing = { ms: 0, seams: 0 };
  setPlaying(false);
  draw();
}

function setUpSlider(slider, size) {
  slider.max = size;
  slider.min = Math.max(1, Math.round(size * SMALLEST));
  slider.value = size;
}

// ---------- carving ----------

// Moves one seam closer to the target size. Returns false when it's already there.
function stepTowardsTarget() {
  const width = cpp._current_width();
  const height = cpp._current_height();

  // seams go back in the reverse order they came out
  if (width < target.width || height < target.height) {
    cpp._undo_seam();
    return true;
  }
  if (width === target.width && height === target.height) return false;

  const started = performance.now();
  cpp._remove_seam(width > target.width ? 1 : 0);
  timing.ms += performance.now() - started;
  timing.seams += 1;
  return true;
}

function frame() {
  frameQueued = false;
  const started = performance.now();
  let moving = stepTowardsTarget();
  // one seam per frame while playing, so you can see each one; as many as fit while dragging
  while (moving && !playing && performance.now() - started < FRAME_BUDGET) moving = stepTowardsTarget();

  if (!moving) setPlaying(false);
  draw();
  if (moving) queueFrame();
}

function queueFrame() {
  if (frameQueued) return;
  frameQueued = true;
  requestAnimationFrame(frame);
}

function setPlaying(on) {
  playing = on;
  $("play").textContent = on ? "Pause" : "Watch it shrink";
}

// ---------- drawing ----------

function draw() {
  const width = cpp._current_width();
  const height = cpp._current_height();

  // 1 = the next seam going down, 2 = the next seam going across
  let seam = 0;
  if ($("show-seam").checked) {
    if (width > target.width) seam = 1;
    else if (height > target.height) seam = 2;
  }
  paintFromCpp(carved, $("show-energy").checked, seam);

  scaled.width = width;
  scaled.height = height;
  scaled.getContext("2d").drawImage(original, 0, 0, width, height);

  // both canvases sit in a frame shaped like the original photo
  for (const canvas of [carved, scaled]) {
    canvas.style.width = `${(width / original.width) * 100}%`;
    canvas.style.height = `${(height / original.height) * 100}%`;
  }

  $("width-value").textContent = `${width} px`;
  $("height-value").textContent = `${height} px`;
  $("status").textContent = describe();
}

function paintFromCpp(canvas, showEnergy, seam) {
  const width = cpp._current_width();
  const height = cpp._current_height();
  const address = cpp._render(showEnergy ? 1 : 0, seam);
  const pixels = new Uint8ClampedArray(cpp.HEAPU8.buffer, address, width * height * 4).slice();
  canvas.width = width;
  canvas.height = height;
  canvas.getContext("2d").putImageData(new ImageData(pixels, width, height), 0, 0);
}

function describe() {
  const seams = cpp._seams_removed();
  if (seams === 0) return "Drag a slider, or press Watch it shrink.";
  const average = timing.seams ? `, about ${(timing.ms / timing.seams).toFixed(1)} ms each` : "";
  return `${seams} ${seams === 1 ? "seam" : "seams"} removed${average}`;
}

// ---------- controls ----------

for (const slider of [widthSlider, heightSlider]) {
  slider.addEventListener("input", () => {
    setPlaying(false);
    target = { width: Number(widthSlider.value), height: Number(heightSlider.value) };
    queueFrame();
  });
}

$("play").addEventListener("click", () => {
  if (playing) {
    // stop where we are
    target = { width: cpp._current_width(), height: cpp._current_height() };
    setPlaying(false);
  } else {
    if (cpp._current_width() <= Number(widthSlider.min)) startOver();
    // shrink to 60% of the width first, then as far as the slider goes
    const sixty = Math.round(original.width * 0.6);
    const width = cpp._current_width() > sixty ? sixty : Number(widthSlider.min);
    target = { width, height: cpp._current_height() };
    setPlaying(true);
  }
  widthSlider.value = target.width;
  heightSlider.value = target.height;
  queueFrame();
});

$("reset").addEventListener("click", startOver);
$("show-energy").addEventListener("change", draw);
$("show-seam").addEventListener("change", draw);

$("save").addEventListener("click", () => {
  const canvas = document.createElement("canvas");
  paintFromCpp(canvas, $("show-energy").checked, 0); // leave the red line out
  canvas.toBlob((blob) => {
    const link = document.createElement("a");
    link.href = URL.createObjectURL(blob);
    link.download = `seam-carved-${canvas.width}x${canvas.height}.png`;
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 1000);
  });
});

const photoButtons = document.querySelectorAll(".photo");
const markChosen = (chosen) =>
  photoButtons.forEach((button) => button.setAttribute("aria-pressed", String(button === chosen)));

photoButtons.forEach((button) =>
  button.addEventListener("click", async () => {
    if (!cpp) return;
    await loadPhoto(button.dataset.src);
    markChosen(button);
  }));

$("upload").addEventListener("change", async (event) => {
  const file = event.target.files[0];
  if (!file || !cpp) return;
  const url = URL.createObjectURL(file);
  try {
    await loadPhoto(url);
    markChosen(null);
  } catch {
    $("status").textContent = "That file couldn't be opened as a photo. Try a JPG or PNG.";
  } finally {
    URL.revokeObjectURL(url);
    event.target.value = ""; // so the same file can be chosen again
  }
});

// ---------- start ----------

createSeamCarver()
  .then((module) => {
    cpp = module;
    return loadPhoto("photos/rocket.jpg");
  })
  .catch((error) => {
    console.error(error);
    $("status").textContent = "The demo couldn't start. Try refreshing, or use a recent version of Chrome, Edge, Firefox or Safari.";
  });
