#!/usr/bin/env python3
"""Regenerate the generated sections of docs/gen4_final_evolutions_locations.md.

Rebuilds the Summary table and the per-Pokémon sections from
res/field/maps/*/encounters.json. Families come from the existing Summary
table. Post-game maps come from the ✔ column of docs/encounters_by_level.md.
Everything from "## Families with no wild" onward is hand-written and kept as is.

Usage: python3 tools/scripts/gen_final_evolutions_doc.py   (from the repo root)
"""
import glob
import json
import os
import re

DOC = "docs/gen4_final_evolutions_locations.md"
BY_LEVEL = "docs/encounters_by_level.md"
MAPS = "res/field/maps/*/encounters.json"
TAIL_MARKER = "## Families with no wild"

WATER = [("surf", "Surf"), ("old_rod", "Old Rod"), ("good_rod", "Good Rod"), ("super_rod", "Super Rod")]


def map_display_name(dirname):
    return " ".join(w.upper() if re.fullmatch(r"b?\d+f", w) else w.capitalize() for w in dirname.split("_"))


def species_const(name):
    return "SPECIES_" + re.sub(r"[^A-Z0-9]", "_", name.upper())


def level_range(lo, hi):
    return f"Lv{lo}" if lo == hi else f"Lv{lo}–{hi}"


def load_post_game():
    post = set()
    for line in open(BY_LEVEL, encoding="utf-8"):
        m = re.match(r"\|.*\(`([a-z0-9_]+)`\).*\|\s*✔\s*\|\s*$", line)
        if m:
            post.add(m.group(1))
    return post


def entries_for(species, data):
    """Return the list of entry strings for `species` on one map, in display order."""
    out = []
    land = [e["level"] for e in data.get("land_encounters", []) if e["species"] == species]
    if land:
        out.append("Land " + level_range(min(land), max(land)))
    for key, label in (("swarms", "Swarm"), ("day", "Day"), ("night", "Night")):
        if species in data.get(key, []):
            out.append(label)
    for key, label in WATER:
        slots = [e for e in data.get(f"{key}_encounters", []) if e["species"] == species]
        if slots and data.get(f"{key}_rate", 0) > 0:
            lo = min(e["level_min"] for e in slots)
            hi = max(e["level_max"] for e in slots)
            out.append(f"{label} " + level_range(lo, hi))
    return out


def main():
    text = open(DOC, encoding="utf-8").read()
    head, rest = text.split("## Summary\n", 1)
    tail = rest[rest.index(TAIL_MARKER):]

    # Families and existing "Found wild?" notes from the current Summary table.
    families = []
    for line in rest[: rest.index("\n## ")].splitlines():
        m = re.match(r"\| (\d+) \| ([^|]+) \| ([^|]+) \| ([^|]+) \|", line)
        if m:
            num, name, fam, note = (g.strip() for g in m.groups())
            families.append((int(num), name, fam, note))

    post_game = load_post_game()
    maps = {}
    for path in sorted(glob.glob(MAPS)):
        dirname = os.path.basename(os.path.dirname(path))
        maps[dirname] = json.load(open(path, encoding="utf-8"))

    summary = ["## Summary", "", "| # | Pokémon | Family | Found wild? |", "|---|---|---|---|"]
    sections = []

    for num, name, fam, old_note in families:
        members = list(reversed([m.strip() for m in fam.split("→")]))  # final first
        body = [f"## #{num} {name}", ""]
        all_entries = []  # (is_post_game, [entries])

        for member in members:
            const = species_const(member)
            lines = []
            for dirname, data in maps.items():
                ents = entries_for(const, data)
                if not ents:
                    continue
                post = dirname in post_game
                all_entries.append((post, ents))
                label = map_display_name(dirname) + (" *(post-game)*" if post else "")
                lines.append((map_display_name(dirname), f"  - {label}: {', '.join(ents)}"))
            if lines:
                body.append(f"- **{member}**")
                body.extend(l for _, l in sorted(lines))
            else:
                body.append(f"- **{member}**: no wild encounters")
        sections.append("\n".join(body) + "\n")

        if not all_entries:
            note = old_note if not old_note.startswith(("Yes", "Post-game")) else "No"
        elif all(post for post, _ in all_entries):
            note = "Post-game only"
        else:
            flat = {e for _, ents in all_entries for e in ents}
            note = "Yes"
            if flat == {"Day"}:
                note = "Yes (day only)"
            elif flat == {"Night"}:
                note = "Yes (night only)"
            if "gift" in old_note:
                note += " / gift"
        summary.append(f"| {num} | {name} | {fam} | {note} |")

    out = head + "\n".join(summary) + "\n\n" + "\n".join(sections) + "\n" + tail
    open(DOC, "w", encoding="utf-8").write(out)


if __name__ == "__main__":
    main()
