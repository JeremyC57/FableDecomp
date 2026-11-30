#!/usr/bin/env python3
"""emit513.py <wd> <SYMS.tsv> <out.tsv>: NF515 item 1. For each object defining a ??_7CCreatureAction_<X>@@6B@ of the nine classes: the
table's slot count (its COMDAT section size / 4), how many slots relocate to symbols scoped to X, and how the row gets the class: header
(includes engine/CCreatureAction_<X>.h, with the opt-in macros it defines) or a local class definition in its own text. No bytes."""
import sys, os, re, csv, glob
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'hp18tools'))
import pk_all as K
ROOT = '/home/user/FableDecomp'
wd, symp, outp = sys.argv[1:4]
txt = open(ROOT + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
src = {m.group(1): m.group(2) for m in re.finditer(r"Address = '([0-9a-f]{8})'\s*\n\s*Module = '[^']*'\s*\n\s*Source = '([^']*)'", txt)}
CL = ['GiveItemToThing', 'HeroLoadRangedWeapon', 'ShowItemToThing', 'PlayIntoLoopOutOfAnimation', 'LearnExpression', 'Drink', 'DowseFire', 'SitDown', 'GetInBed']
o = open(outp, 'w'); o.write('class\temitter\tslots\tslots_scoped_X\tmodel\topt_ins\n')
for r in csv.DictReader(open(symp), delimiter='\t'):
    m = re.match(r'\?\?_7CCreatureAction_(\w+)@@6B@$', r['symbol'])
    if not m or m.group(1) not in CL or r['def'] != 'def': continue
    X = 'CCreatureAction_' + m.group(1); a = r['address']
    ob = f'{wd}/{a[0:2]}/{a[2:4]}/{a}/{a}.obj'
    syms, secs, raw, relocs = K.coff(ob)
    e = [s for s in syms.values() if s['name'] == r['symbol'] and s['sec'] > 0][0]
    n = secs[e['sec']]['size'] // 4
    rl = relocs(e['sec']); scoped = sum(1 for off, nm, ty in rl if ('@' + X + '@@') in nm)
    t = open(ROOT + '/rebuild/src/compiled/' + src[a], encoding='utf-8', errors='replace').read()
    hdr = f'"engine/{X}.h"' in t
    local = re.search(r'\b(class|struct)\s+' + X + r'\s*(:[^;{]*)?\{', t) is not None
    ops = sorted(set(re.findall(r'#define\s+(FABLE_RETAIL_\w*(?:' + m.group(1).upper() + r'|GIVE_ITEM)\w*)', t)))
    model = ('header' if hdr else '') + ('+' if hdr and local else '') + ('local' if local else '') or 'other-include'
    o.write(f'{X}\t{a}\t{n}\t{scoped}\t{model}\t{",".join(ops) or "-"}\n')
o.close()
