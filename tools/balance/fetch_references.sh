#!/bin/sh
# Downloads reference docs from other Platinum hacks into docs/reference/ (git-ignored).
# Run from the repo root.
set -e
R=docs/reference/renegade_platinum
K=docs/reference/platinum_kaizo
mkdir -p "$R" "$K"
# Renegade Platinum: Drayano's original documentation, mirrored by the renegade-platinum-wiki repo.
for f in "Pokemon Changes" "Move Changes" "Type Changes" "Evolution Changes" "Item Changes" "Changelog" "Trade Changes" "Trainer Pokemon"; do
    curl -sfL "https://raw.githubusercontent.com/zhenga8533/renegade-platinum-wiki/main/data/documentation/$(echo "$f" | sed 's/ /%20/g').txt" \
        -o "$R/$(echo "$f" | tr ' ' _).txt"
done
# Platinum Kaizo: gbacodes.com change tables, converted to TSV.
for p in pokemon-platinum-kaizo-pokedex pokemon-platinum-kaizo-move-changes pokemon-platinum-kaizo-evolution-methods-changes; do
    curl -sfL -A "Mozilla/5.0" "https://gbacodes.com/$p/" -o "$K/$p.html"
    python3 -I tools/balance/html_tables_to_tsv.py "$K/$p.html" "$K/$p.tsv"
    rm -f "$K/$p.html"
done
