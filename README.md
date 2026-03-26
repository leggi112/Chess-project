# CPP_SEMESTER_G08

## Aufgabenverteilung

Spiellogik: Marco Benkler
GUI: Kai Yin
Netzwerk: Jonathan Kastlmeier

## Credits
Spielsteine (SVG) von [Green Chess](https://greenchess.net/info.php?item=downloads)

## C++ compiler version
Requires at least c++17, due to `optional` lib

## Development Setup

```
pip install pre-commit
pre-commit install
pre-commit run --all-files
```
## Chess Engine Mode
Variable depth determines how good the engine is
| Depth | Time | ELO |
|-------|------|-----|
| 3     | 0.1s | 1200 |
| 4     | 1s   | 1500 |
| 5     | 20s   | 1700 |
| 6     | 180s   | 1900 |
