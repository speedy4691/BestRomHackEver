#!/usr/bin/env python3
"""BestRomHackEver Feature Plan Core #70: route completion AIDES.

Run from the repo root:  python3 tools/route_completion.py [--report report.md]

For every Hoenn map with wild POKeMON (src/data/wild_encounters.json, plus the Core #59 encounter areas) it:
  1. keeps a row in src/data/route_completion.h: the map and its vitamin (reward flag = the row number, so rows are
     never reordered or removed; new maps are added at the end),
  2. adds a BIRCH's AIDE object to the map's map.json (if the map has none yet), near the main entrance,
  3. prints (or writes with --report) a Markdown table: map, number of species (Y), vitamin, AIDE position.
An AIDE already in a map.json (script RouteCompletion_EventScript_Aide) is never moved, so positions can be
changed by hand in Porymap. A row's vitamin is only picked when the row is first added; edit it by hand after.

Vitamin rule (Core #70 d): the stat with the highest total EV yield across the map's species; any tie -> HP UP.
AIDE placement: near the main entrance (routes: the edge towards the town/route you usually arrive from, see
ROUTE_FROM; towns/cities: the POKeMON CENTER door; caves and buildings: warp 0), on plain ground next to a wall or
tree, at least 3 steps in, and never where it would cut a path in two. If there is no ground nearby the AIDE
stands in the water as a SWIMMER.
The species counted in game come from WildEncounter_GetMapDexNums (src/wild_encounter.c); keep the two in step.
"""
import argparse
import json
import os
import re
import struct
from collections import deque

TABLE_PATH = 'src/data/route_completion.h'
AIDE_SCRIPT = 'RouteCompletion_EventScript_Aide'
AIDE_FLAG = 'FLAG_ROUTE_COMPLETION_STARTED'
FIELDS = ['land_mons', 'water_mons', 'rock_smash_mons', 'fishing_mons', 'headbutt_mons']
VITAMINS = ['ITEM_HP_UP', 'ITEM_PROTEIN', 'ITEM_IRON', 'ITEM_CARBOS', 'ITEM_CALCIUM', 'ITEM_ZINC']  # HP ATK DEF SPE SPA SPD
EV_KEYS = ['HP', 'Attack', 'Defense', 'Speed', 'SpAttack', 'SpDefense']
STAND_OK = {'MB_NORMAL', 'MB_SAND', 'MB_SHORT_GRASS', 'MB_CAVE', 'MB_FOOTPRINTS', 'MB_DEEP_SAND', 'MB_MOUNTAIN_TOP',
            'MB_INDOOR_ENCOUNTER', 'MB_SHALLOW_WATER'}
WATER = {'MB_POND_WATER', 'MB_DEEP_WATER', 'MB_INTERIOR_DEEP_WATER', 'MB_OCEAN_WATER', 'MB_SEMI_DEEP_WATER',
         'MB_SOOTOPOLIS_DEEP_WATER'}
ROUTE_FROM = {
    'MAP_ROUTE101': 'MAP_LITTLEROOT_TOWN', 'MAP_ROUTE102': 'MAP_OLDALE_TOWN', 'MAP_ROUTE103': 'MAP_OLDALE_TOWN',
    'MAP_ROUTE104': 'MAP_PETALBURG_CITY', 'MAP_ROUTE105': 'MAP_ROUTE104', 'MAP_ROUTE106': 'MAP_DEWFORD_TOWN',
    'MAP_ROUTE107': 'MAP_DEWFORD_TOWN', 'MAP_ROUTE108': 'MAP_ROUTE107', 'MAP_ROUTE109': 'MAP_SLATEPORT_CITY',
    'MAP_ROUTE110': 'MAP_SLATEPORT_CITY', 'MAP_ROUTE111': 'MAP_MAUVILLE_CITY', 'MAP_ROUTE112': 'MAP_ROUTE111',
    'MAP_ROUTE113': 'MAP_ROUTE111', 'MAP_ROUTE114': 'MAP_FALLARBOR_TOWN', 'MAP_ROUTE115': 'MAP_RUSTBORO_CITY',
    'MAP_ROUTE116': 'MAP_RUSTBORO_CITY', 'MAP_ROUTE117': 'MAP_MAUVILLE_CITY', 'MAP_ROUTE118': 'MAP_MAUVILLE_CITY',
    'MAP_ROUTE119': 'MAP_ROUTE118', 'MAP_ROUTE120': 'MAP_FORTREE_CITY', 'MAP_ROUTE121': 'MAP_ROUTE120',
    'MAP_ROUTE122': 'MAP_ROUTE121', 'MAP_ROUTE123': 'MAP_ROUTE118', 'MAP_ROUTE124': 'MAP_LILYCOVE_CITY',
    'MAP_ROUTE125': 'MAP_MOSSDEEP_CITY', 'MAP_ROUTE126': 'MAP_ROUTE124', 'MAP_ROUTE127': 'MAP_MOSSDEEP_CITY',
    'MAP_ROUTE128': 'MAP_ROUTE127', 'MAP_ROUTE129': 'MAP_ROUTE128', 'MAP_ROUTE130': 'MAP_ROUTE129',
    'MAP_ROUTE131': 'MAP_PACIFIDLOG_TOWN', 'MAP_ROUTE132': 'MAP_PACIFIDLOG_TOWN', 'MAP_ROUTE133': 'MAP_ROUTE132',
    'MAP_ROUTE134': 'MAP_ROUTE133',
    'MAP_SAFARI_ZONE_NORTH': 'MAP_SAFARI_ZONE_SOUTH', 'MAP_SAFARI_ZONE_SOUTHWEST': 'MAP_SAFARI_ZONE_SOUTH',
    'MAP_SAFARI_ZONE_SOUTHEAST': 'MAP_SAFARI_ZONE_SOUTH', 'MAP_SAFARI_ZONE_NORTHWEST': 'MAP_SAFARI_ZONE_SOUTHWEST',
    'MAP_SAFARI_ZONE_NORTHEAST': 'MAP_SAFARI_ZONE_SOUTHEAST',
}


def load_maps():
    maps = {}
    groups = json.load(open('data/maps/map_groups.json'))
    for grp in groups['group_order']:
        for name in groups[grp]:
            path = os.path.join('data/maps', name, 'map.json')
            if os.path.exists(path):
                maps[json.load(open(path))['id']] = (name, path)
    return maps


def load_species_info():
    natdex, evy, cur = {}, {}, None
    for root, _, files in os.walk('src/data/pokemon/species_info'):
        for fn in sorted(files):
            if not fn.endswith('.h'):
                continue
            for line in open(os.path.join(root, fn), encoding='utf-8', errors='replace'):
                m = re.match(r'\s*\[(SPECIES_\w+)\]\s*=', line)
                if m:
                    cur = m.group(1)
                    evy.setdefault(cur, [0] * 6)
                    continue
                if cur is None:
                    continue
                m = re.search(r'\.natDexNum\s*=\s*(NATIONAL_DEX_\w+)', line)
                if m:
                    natdex[cur] = m.group(1)
                for i, key in enumerate(EV_KEYS):
                    m = re.search(r'\.evYield_%s\s*=\s*(\d+)' % key, line)
                    if m:
                        evy[cur][i] = int(m.group(1))
    return natdex, evy


def map_species(maps):
    wild = json.load(open('src/data/wild_encounters.json'))
    groups = {g['label']: g for g in wild['wild_encounter_groups']}
    species, order = {}, []
    for e in groups['gWildMonHeaders']['encounters']:
        mapc = e.get('map')
        # Hoenn tables only (FireRed/LeafGreen tables are 's..._FireRed' and their maps aren't in this hack).
        if not mapc or mapc not in maps or not e['base_label'].startswith('g') or 'Unused' in e['base_label']:
            continue
        if mapc == 'MAP_ALTERING_CAVE' and not re.fullmatch(r'gAlteringCave1(_\w+)?', e['base_label']):
            continue  # in game: the current set only
        if mapc not in species:
            species[mapc] = []
            order.append(mapc)
        for f in FIELDS:
            for mon in e.get(f, {}).get('mons', []):
                species[mapc].append(mon['species'])
    areas = {e['base_label']: e for e in groups['gWildMonAreaHeaders']['encounters']}
    for m in re.finditer(r'\{\s*MAP_GROUP\((MAP_\w+)\),[^}]*\}', open('src/data/wild_encounter_areas.h').read()):
        for label in re.findall(r'&(g\w+?)_(?:Land|Fishing)MonsInfo', m.group(0)):
            for f in FIELDS:
                for mon in areas.get(label, {}).get(f, {}).get('mons', []):
                    species.setdefault(m.group(1), []).append(mon['species'])
    return species, order


def dedupe(species, natdex):
    out, seen = [], set()
    for s in species:
        key = natdex.get(s, s)
        if s != 'SPECIES_NONE' and key not in seen:
            seen.add(key)
            out.append(s)
    return out


def pick_vitamin(species, evy):
    totals = [0] * 6
    for s in species:
        for i in range(6):
            totals[i] += evy.get(s, [0] * 6)[i]
    best = max(totals)
    return 'ITEM_HP_UP' if totals.count(best) > 1 else VITAMINS[totals.index(best)]


class Tiles:
    def __init__(self):
        self.layouts = {l['id']: l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
        self.mb, idx = {}, 0
        for line in open('include/constants/metatile_behaviors.h'):
            m = re.match(r'\s*(MB_\w+)\s*(=\s*(\w+))?\s*,', line)
            if m:
                if m.group(3):
                    idx = int(m.group(3), 0)
                self.mb[idx] = m.group(1)
                idx += 1
        headers = open('src/data/tilesets/headers.h').read()
        metatiles = open('src/data/tilesets/metatiles.h').read()
        files = dict(re.findall(r'const u16 (gMetatileAttributes_\w+)\[\] = INCBIN_U16\("([^"]+)"\)', metatiles))
        self.attr_path = {}
        for m in re.finditer(r'const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};', headers, re.S):
            a = re.search(r'\.metatileAttributes = (\w+)', m.group(2))
            if a and a.group(1) in files:
                self.attr_path[m.group(1)] = files[a.group(1)]

    def attrs(self, tileset):
        path = self.attr_path.get(tileset)
        if not path or not os.path.exists(path):
            return ()
        data = open(path, 'rb').read()
        return struct.unpack('<%dH' % (len(data) // 2), data)


def place_aide(mapc, j, tiles):
    lay = tiles.layouts[j['layout']]
    w, h = lay['width'], lay['height']
    blocks = struct.unpack('<%dH' % (w * h), open(lay['blockdata_filepath'], 'rb').read()[:w * h * 2])
    prim, sec = tiles.attrs(lay['primary_tileset']), tiles.attrs(lay['secondary_tileset'])

    def info(x, y):
        b = blocks[y * w + x]
        mid = b & 0x3FF
        attr = (prim[mid] if mid < len(prim) else 0) if mid < 512 else (sec[mid - 512] if mid - 512 < len(sec) else 0)
        return tiles.mb.get(attr & 0xFF, 'MB_?'), (b >> 10) & 3, b >> 12

    def passable(x, y):
        return 0 <= x < w and 0 <= y < h and info(x, y)[1] == 0

    occupied = {(o['x'], o['y']) for o in (j.get('object_events') or []) + (j.get('coord_events') or []) + (j.get('bg_events') or [])}
    warps = [(o['x'], o['y']) for o in j.get('warp_events') or []]
    near_warp = {(x + dx, y + dy) for (x, y) in warps for dx in (-1, 0, 1) for dy in (-1, 0, 1, 2)}

    # Main entrance.
    entrance, why = None, ''
    conns = j.get('connections') or []
    if j.get('map_type') in ('MAP_TYPE_CITY', 'MAP_TYPE_TOWN'):
        for wv in j.get('warp_events') or []:
            if 'POKEMON_CENTER_1F' in wv['dest_map']:
                entrance, why = (wv['x'], wv['y'] + 1), 'POKEMON CENTER door'
                break
    if entrance is None and conns:
        target = ROUTE_FROM.get(mapc)
        c = next((c for c in conns if c['map'] == target), None) or \
            next((c for c in conns if 'TOWN' in c['map'] or 'CITY' in c['map']), conns[0])
        d = c['direction']
        if d in ('up', 'down'):
            y = 0 if d == 'up' else h - 1
            xs = [x for x in range(w) if passable(x, y)]
            entrance = (xs[len(xs) // 2] if xs else w // 2, y)
        else:
            x = 0 if d == 'left' else w - 1
            ys = [y for y in range(h) if passable(x, y)]
            entrance = (x, ys[len(ys) // 2] if ys else h // 2)
        why = 'edge to ' + c['map']
    if entrance is None and warps:
        entrance, why = warps[0], 'warp 0 (to ' + j['warp_events'][0]['dest_map'] + ')'
    if entrance is None:
        entrance, why = (w // 2, h // 2), 'map centre (no warps or connections)'

    # Steps from the entrance over passable tiles.
    ex, ey = entrance
    start = min(((x, y) for y in range(h) for x in range(w) if passable(x, y)),
                key=lambda p: abs(p[0] - ex) + abs(p[1] - ey), default=None)
    dist = {}
    if start:
        dist[start] = 0
        q = deque([start])
        while q:
            x, y = q.popleft()
            for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if p not in dist and passable(*p):
                    dist[p] = dist[(x, y)] + 1
                    q.append(p)

    def cuts_path(x, y):
        n4 = [p for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if passable(*p)]
        if len(n4) < 2:
            return False
        ring = {p for p in ((x - 1, y - 1), (x, y - 1), (x + 1, y - 1), (x + 1, y), (x + 1, y + 1), (x, y + 1),
                            (x - 1, y + 1), (x - 1, y)) if passable(*p)}
        comp, todo = {n4[0]}, [n4[0]]
        while todo:
            cx, cy = todo.pop()
            for p in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                if p in ring and p not in comp:
                    comp.add(p)
                    todo.append(p)
        return any(p not in comp for p in n4)

    def best_spot(allowed, hug, reachable_only):
        best = None
        for y in range(1, h - 1):
            for x in range(1, w - 1):
                if (x, y) in occupied or (x, y) in near_warp or not passable(x, y):
                    continue
                behavior, _, elev = info(x, y)
                if behavior not in allowed or elev == 15:
                    continue
                steps = dist.get((x, y))
                if steps is None:
                    if reachable_only:
                        continue
                    steps = abs(x - ex) + abs(y - ey) + 20
                if steps < 3 or cuts_path(x, y):
                    continue
                walls = sum(1 for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if not passable(*p))
                if hug and walls == 0:
                    continue
                score = abs(steps - 4) * 2 - walls
                if best is None or score < best[0]:
                    best = (score, x, y)
        return best

    for allowed, hug, reachable in ((STAND_OK, True, True), (STAND_OK, False, True), (WATER, False, True),
                                    (STAND_OK, False, False), (WATER, False, False)):
        spot = best_spot(allowed, hug, reachable)
        if spot:
            break
    if not spot:
        return None, entrance, why
    _, x, y = spot
    behavior, _, elev = info(x, y)
    return dict(x=x, y=y, elevation=elev, water=behavior in WATER), entrance, why


def read_table():
    rows = []
    if os.path.exists(TABLE_PATH):
        for m in re.finditer(r'\{ MAP_GROUP\((MAP_\w+)\), MAP_NUM\(\1\), (ITEM_\w+) \}', open(TABLE_PATH).read()):
            rows.append([m.group(1), m.group(2)])
    return rows


def write_table(rows, counts):
    out = ['// BestRomHackEver Feature Plan Core #70: route completion rewards, one row per map with wild POKeMON.',
           '// Made by tools/route_completion.py; the vitamin can be edited by hand. A row\'s reward flag is its row',
           '// number (RouteCompletion_GetRewardFlag in src/route_completion.c), so never reorder or remove rows: add new',
           '// maps at the end. Y = the number of species when the table was last generated (the game counts them itself).',
           '',
           'static const struct RouteCompletionMap sRouteCompletionMaps[] =',
           '{']
    for i, (mapc, item) in enumerate(rows):
        out.append('    { MAP_GROUP(%s), MAP_NUM(%s), %s }, // %d: Y = %s' % (mapc, mapc, item, i, counts.get(mapc, '?')))
    out += ['};', '']
    open(TABLE_PATH, 'w').write('\n'.join(out))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--report', help='write the Markdown map list here')
    args = ap.parse_args()

    maps = load_maps()
    natdex, evy = load_species_info()
    species, order = map_species(maps)
    tiles = Tiles()

    rows = read_table()
    known = {r[0] for r in rows}
    counts = {}
    report = ['| # | Map | Species (Y) | Vitamin | AIDE (x, y) | Entrance used |', '|---|---|---|---|---|---|']
    for mapc in order:
        sp = dedupe(species[mapc], natdex)
        counts[mapc] = len(sp)
        if mapc not in known:
            rows.append([mapc, pick_vitamin(sp, evy)])
            known.add(mapc)
    for i, (mapc, item) in enumerate(rows):
        name, path = maps[mapc]
        text = open(path, encoding='utf-8').read()
        j = json.loads(text)
        objs = j.get('object_events') or []
        aide = next((o for o in objs if o.get('script') == AIDE_SCRIPT), None)
        why = 'kept (already placed)'
        if aide is None:
            spot, entrance, why = place_aide(mapc, j, tiles)
            if spot is None:
                report.append('| %d | %s | %s | %s | none found | %s |' % (i, mapc, counts.get(mapc, '?'), item, why))
                continue
            aide = {
                'graphics_id': 'OBJ_EVENT_GFX_SWIMMER_M' if spot['water'] else 'OBJ_EVENT_GFX_SCIENTIST_1',
                'x': spot['x'],
                'y': spot['y'],
                'elevation': spot['elevation'],
                'movement_type': 'MOVEMENT_TYPE_FACE_DOWN',
                'movement_range_x': 0,
                'movement_range_y': 0,
                'trainer_type': 'TRAINER_TYPE_NONE',
                'trainer_sight_or_berry_tree_id': '0',
                'script': AIDE_SCRIPT,
                'flag': AIDE_FLAG,
            }
            objs.append(aide)
            j['object_events'] = objs
            open(path, 'w', encoding='utf-8').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')
            why = 'near ' + why
        swim = ' (SWIMMER, in the water)' if aide['graphics_id'] == 'OBJ_EVENT_GFX_SWIMMER_M' else ''
        report.append('| %d | %s | %s | %s | (%d, %d)%s | %s |' % (i, mapc, counts.get(mapc, '?'), item.replace('ITEM_', ''),
                                                                 aide['x'], aide['y'], swim, why))
    write_table(rows, counts)
    text = '\n'.join(report) + '\n'
    if args.report:
        open(args.report, 'w').write(text)
    else:
        print(text)


if __name__ == '__main__':
    main()
