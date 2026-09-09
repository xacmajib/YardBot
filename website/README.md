# YardBot presentation website

A responsive, Russian-language presentation of the YardBot concept, with an interactive yard map and a proposed long-term development path.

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
- `assets/yardbot-hero.png`: AI-generated concept image; not a photograph of existing hardware.

The missions use illustrative events and do not connect to real hardware. The stage cards describe a proposed direction; the repository's architecture and roadmap documents remain the reference for implementation scope.

The source was copied from the published Sites version. This directory contains the standalone website; Sites deployment configuration and credentials are not included. Changes here do not automatically update the Sites deployment.
