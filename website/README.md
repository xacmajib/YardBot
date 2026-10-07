# YardBot presentation website

A responsive presentation of the YardBot concept in English (default), Ukrainian, and Russian, with an interactive yard map and a proposed long-term development path.

Use the header language switcher to change language. The page remembers the choice in browser storage when available; fresh visits and invalid saved preferences use English. Switching languages preserves the selected mission, its progress, and the selected development stage. Page metadata and accessibility labels are translated too. Without JavaScript, the page content is available in English.

## Preview

Published preview: https://yardbot-lab.xacmajib.chatgpt.site (owner-only access).

From the repository root, run:

```sh
python -m http.server 8000 --directory website
```

Open http://localhost:8000 in a browser. No build step or package installation is required.

## Files

- `index.html`: page content, navigation, and the schematic yard map.
- `style.css`: responsive styling; Manrope is loaded from Google Fonts with a local font fallback.
- `app.js`: three simulated missions, start/pause/reset controls, and development-stage tabs.
- `i18n.js`: page, accessibility, mission, and roadmap translations.
- `assets/yardbot-hero.png`: AI-generated concept image; not a photograph of existing hardware.

The missions use illustrative events and do not connect to real hardware. The stage cards describe a proposed direction; the repository's architecture and roadmap documents remain the reference for implementation scope.

The source was copied from the published Sites version. This directory contains the standalone website; Sites deployment configuration and credentials are not included. Changes here do not automatically update the Sites deployment.
