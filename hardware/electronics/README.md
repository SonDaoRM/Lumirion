# Electronics

One folder per PCB. Each contains the KiCad project, fab-ready production files, and exports
(schematic PDF, board renders, STEP) so the design can be reviewed without installing KiCad.

| Board | Purpose | Status |
| --- | --- | --- |
| [teensy-foc/](teensy-foc/) | Teensy 4.0 carrier — connectors for the SimpleFOC Mini driver, encoder and serial link, plus breakouts | Fabricated |

## Per-board folder convention

```
<board-name>/
├── kicad/        # .kicad_pro / .kicad_sch / .kicad_pcb — the editable source
├── production/   # gerber zip, BOM, CPL/positions — what you upload to the fab
└── export/       # schematic PDF, board images, STEP — for reading, not editing
```

Designed in KiCad 9. Library caches (`fp-info-cache`) and per-user state (`.kicad_prl`) are
gitignored — KiCad regenerates them.
