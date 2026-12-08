# Card pictures

The window version (`./spellsnwizards`) draws a PNG over a card's ASCII art when one exists here:

1. `art/<card name>.png`: lowercase, spaces and dashes become `_`, other punctuation is dropped. Example: `Lightning Bolt` → `lightning_bolt.png`, `Dragon's Den` → `dragons_den.png`.
2. Otherwise `art/<image_id>.png` (e.g. `3.png` for every card that uses image 3, like the dragons).

Without a file, the card keeps its ASCII art (and the terminal version always uses ASCII art).

**Size:** the picture area is 20 × 10 characters, which is about **6:5** (wider than tall). Pictures are scaled to fit and keep their proportions, so any size works, but 6:5 fills the area. Suggestions:
- pixel art: 60×50, 120×100 (kept sharp: pictures up to 128 px wide are scaled without smoothing);
- painted / drawn: 240×200, 480×400 or larger (smoothed).

Transparent areas show the board background.
