#!/usr/bin/env python3
"""Works out every beach's tiles for each tide ahead of time (run by make, see json_data_rules.mk).

Reads src/data/tide_beaches.json and each beach's map.bin, writes src/data/tide_tiles.h for src/tides.c.
A beach's normal map is HIGH tide. With N rows exposed the sand reaches N tiles further into the sea. The game only copies
these tiles into the map, so nothing has to be worked out while walking between maps.
"""
import json
import re
import struct
import sys

MAX_ROWS = 2
GENERAL = "data/tilesets/primary/general/metatile_attributes.bin"
MB_WATER, MB_SAND = "MB_OCEAN_WATER", "MB_SAND"

# Rocks in the sea (gTileset_General). The sand never reaches them.
SEA_ROCKS = set(range(0x150, 0x154)) | {0x158, 0x159} | set(range(0x172, 0x177)) | set(range(0x17B, 0x17F)) | set(range(0x182, 0x185))

# gTileset_General's beach. The shoreline is drawn on the sea tiles, except to the north, where it's on the sand.
# "LAND_E" = the sand is to the east of this sea tile.
WATER = 0x170
LAND_E_TOP, LAND_E, LAND_NE, LAND_N, LAND_NW, LAND_W, LAND_W_TOP, LAND_N_E, LAND_N_W = SHORE = [
    0x11B, 0x123, 0x12B, 0x12C, 0x12D, 0x125, 0x11D, 0x145, 0x146]
SAND, SAND_N_EDGE, SAND_NW_CORNER, SAND_NE_CORNER = SANDS = [0x124, 0x11C, 0x13D, 0x13E]

# Wet (darker) versions, also in gTileset_General (palette 4) so they look right from every connected map.
WET_SHORE = [0x10E, 0x10F, 0x116, 0x117, 0x11E, 0x11F, 0x126, 0x127, 0x12E]   # SHORE, the sea's edge next to wet sand
WET_SAND = [0x12F, 0x135, 0x136, 0x137]                                       # SANDS
WET_DRY_EDGE = [0x13B, 0x13C, 0x13F, 0x143, 0x144, 0x160, 0x161, 0x17F, 0x183] # SHORE again: the high-tide line
WET_DRY_N_EDGE = [0x187, 0x18B, 0x18C]                                        # SANDS without the first

ELEVATION_WATER, ELEVATION_SAND = 1, 3


def behaviors():
    text = open("include/constants/metatile_behaviors.h").read()
    names = re.findall(r"^\s+(MB_\w+)\s*,", text, re.M)
    data = open(GENERAL, "rb").read()
    return [names[v & 0xFF] for v, in struct.iter_unpack("<H", data)]


class Beach:
    def __init__(self, info, layouts, behavior):
        self.map = json.load(open("data/maps/%s/map.json" % info["map"]))
        self.layout = layouts[self.map["layout"]]
        if self.layout["primary_tileset"] != "gTileset_General":
            sys.exit("tide_beaches.json: %s doesn't use gTileset_General" % info["map"])
        self.info, self.behavior = info, behavior
        self.width, self.height = self.layout["width"], self.layout["height"]
        data = open(self.layout["blockdata_filepath"], "rb").read()
        self.blocks = struct.unpack("<%dH" % (len(data) // 2), data)

    def block(self, x, y):
        inside = 0 <= x < self.width and 0 <= y < self.height
        return self.blocks[y * self.width + x] if inside else WATER | ELEVATION_WATER << 12

    def base(self, x, y):
        return self.block(x, y) & 0x3FF

    def kind(self, x, y):
        metatile = self.base(x, y)
        return self.behavior[metatile] if metatile < len(self.behavior) else None

    def is_rock(self, x, y):
        return self.base(x, y) in SEA_ROCKS

    def is_exposed(self, x, y, rows):
        i = self.info
        if not (i["left"] <= x <= i["right"] and i["top"] <= y <= i["bottom"]) or self.kind(x, y) != MB_WATER:
            return False
        if [x, y] in i.get("stays_sea", []):
            return False
        if any(self.is_rock(x + dx, y + dy) for dx, dy in ((-1, 0), (1, 0), (0, -1), (0, 1))):
            return False
        reach = range(-rows, rows + 1)
        return rows > 0 and any(self.kind(x + dx, y + dy) == MB_SAND for dy in reach for dx in reach)

    def is_land(self, x, y, rows):
        if self.kind(x, y) == MB_WATER:
            return self.is_exposed(x, y, rows)
        return not self.is_rock(x, y)

    def shore(self, x, y, rows):
        n, ne, nw, e, w = (self.is_land(x + dx, y + dy, rows) for dx, dy in ((0, -1), (1, -1), (-1, -1), (1, 0), (-1, 0)))
        if self.is_land(x, y, rows):
            return SAND if n else SAND_NW_CORNER if ne else SAND_NE_CORNER if nw else SAND_N_EDGE
        if e:
            return LAND_N_E if n else LAND_E if ne else LAND_E_TOP
        if w:
            return LAND_N_W if n else LAND_W if nw else LAND_W_TOP
        return LAND_N if n else LAND_NE if ne else LAND_NW if nw else WATER

    def wet(self, x, y, rows, shore):
        base, sea = self.base(x, y), self.kind(x, y) == MB_WATER
        if not self.is_land(x, y, rows):
            near = any(self.is_exposed(x + dx, y + dy, rows) for dy in (-1, 0, 1) for dx in (-1, 0, 1))
            return WET_SHORE[SHORE.index(shore)] if near and shore in SHORE else shore
        if sea:
            if shore == SAND and base in SHORE:
                return WET_DRY_EDGE[SHORE.index(base)]
            return WET_SAND[SANDS.index(shore)]
        if shore == SAND and base in SANDS[1:]:
            return WET_DRY_N_EDGE[SANDS.index(base) - 1]
        return shore

    def tiles(self):
        """(x, y, [block at 0, 1, 2... rows]) for every tile that any tide changes."""
        out = []
        for y in range(self.info["top"], self.info["bottom"] + 1):
            for x in range(self.info["left"], self.info["right"] + 1):
                if self.kind(x, y) not in (MB_WATER, MB_SAND):
                    continue
                entries = [self.block(x, y)]
                for rows in range(1, MAX_ROWS + 1):
                    shore = self.shore(x, y, rows)
                    if shore == self.shore(x, y, 0) and shore == self.wet(x, y, rows, shore) \
                            and self.is_land(x, y, rows) == self.is_land(x, y, 0):
                        entries.append(entries[0])
                        continue
                    elevation = ELEVATION_SAND if self.is_land(x, y, rows) else ELEVATION_WATER
                    entries.append(self.wet(x, y, rows, shore) | elevation << 12)
                if any(e != entries[0] for e in entries):
                    out.append((x, y, entries))
        return out


def main():
    layouts = {l["id"]: l for l in json.load(open("data/layouts/layouts.json"))["layouts"] if "id" in l}
    behavior = behaviors()
    out = ["// Generated by tools/tides/gen_tide_tiles.py from src/data/tide_beaches.json and the beaches' maps. Don't edit.", ""]
    rows = []
    for info in json.load(open("src/data/tide_beaches.json"))["beaches"]:
        beach = Beach(info, layouts, behavior)
        tiles = beach.tiles()
        name = "sTideTiles_" + info["map"]
        out.append("static const struct TideTile %s[] =\n{" % name)
        out += ["    { %d, %d, { %s } }," % (x, y, ", ".join("0x%04X" % e for e in entries)) for x, y, entries in tiles]
        out.append("};\n")
        rows.append("    { %s, ARRAY_COUNT(%s), %s }," % (beach.map["id"], name, name))
    out += ["static const struct TideBeach sTideBeaches[] =", "{"] + rows + ["};", ""]
    open(sys.argv[1], "w").write("\n".join(out))


if __name__ == "__main__":
    main()
