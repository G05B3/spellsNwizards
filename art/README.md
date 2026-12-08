# Card pictures

The window version (`./spellsnwizards`) draws a PNG over a card's ASCII art when one exists here:

1. `art/<card name>.png`: lowercase, spaces and dashes become `_`, other punctuation is dropped. Example: `Lightning Bolt` → `lightning_bolt.png`, `Dragon's Den` → `dragons_den.png`.
2. Otherwise `art/<image_id>.png` (e.g. `3.png` for every card that uses image 3, like the dragons).

Without a file, the card keeps its ASCII art (and the terminal version always uses ASCII art).

**Size:** the picture area is 20 × 10 characters, which is about **6:5** (wider than tall). Pictures are scaled to fit and keep their proportions, so any size works, but 6:5 fills the area. Suggestions:
- pixel art: 60×50, 120×100 (kept sharp: pictures up to 128 px wide are scaled without smoothing);
- painted / drawn: 240×200, 480×400 or larger (smoothed).

Transparent areas show the board background.


AI art prototypes (outside this project):
  - Image generators: ChatGPT's image generation and Gemini are good for quick tries in a chat. Midjourney gives the most polished fantasy-card look. For pixel
    art specifically, PixelLab and Retro Diffusion are built for it and keep the pixels clean.
  - Running one locally: Stable Diffusion / SDXL through ComfyUI or Fooocus, with a pixel-art LoRA, runs on a decent GPU and is free.
  - Keeping cards consistent: write one style line and reuse it in every prompt, e.g. "fantasy card illustration, 16-bit pixel art, limited palette, dark 
    background, centered subject, landscape 6:5", and change only the subject ("a skeleton mage casting green fire"). Generate at about 1200×1000 and shrink it
    to 120×100 or 240×200. For pixel art, shrink with nearest-neighbour scaling, then tidy it up in Aseprite or Piskel.
  - Licences: fine for prototypes, but check each tool's terms before shipping. Some generated images can't be copyrighted, and some services restrict
    commercial use.