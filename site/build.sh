#!/usr/bin/env bash
# Builds the GitHub Pages site into _site/ from the repo files (no copies kept in git).
# Usage: bash site/build.sh [outdir]   (run from the repo root)
set -euo pipefail
OUT="${1:-_site}"
rm -rf "$OUT" && mkdir -p "$OUT/files"
cp site/index.html site/style.css site/app.js "$OUT/"
cp -r site/vendor "$OUT/vendor"
F="$OUT/files"
mkdir -p "$F/cad" "$F/schematic" "$F/bom" "$F/firmware" "$F/datasheets"
cp cad/ASSEMBLY_matrix_clock_v6.glb "$F/cad/"
cp -r cad/renders cad/drawings "$F/cad/"
cp hardware/schematic/*.png hardware/schematic/*.pdf hardware/schematic/schematic.html "$F/schematic/"
cp hardware/BOM.md hardware/BOM.xlsx "$F/bom/"
cp firmware/README.md "$F/firmware/" && cp -r firmware/images "$F/firmware/"
cp docs/datasheets/README.md "$F/datasheets/"
touch "$OUT/.nojekyll"
echo "site built in $OUT"
