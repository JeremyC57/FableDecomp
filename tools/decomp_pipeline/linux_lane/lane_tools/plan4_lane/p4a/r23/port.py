#!/usr/bin/env python3
# port.py WT ADDR PDBSYM OUTDIR : move a row's CThingSearchToolsMethods member template onto CThingSearchTools's own const member template
import re, sys, os, glob
WT, A, PDB, OUT = sys.argv[1:5]
src = glob.glob(f'{WT}/rebuild/src/compiled/00/{A[2:4]}/*_{A}.cpp')[0]
t = open(src, newline='').read(); nl = '\r\n' if '\r\n' in t else '\n'
L = t.split(nl)
for i in range(len(L)-1):
    if re.match(r'template \w+ CThingSearchToolsMethods::', L[i]) and L[i].rstrip().endswith(','):
        L[i] = L[i].rstrip() + ' ' + L[i+1].strip(); L[i+1] = None
L = [l for l in L if l is not None]
inst = [i for i, l in enumerate(L) if re.match(r'template \w+ CThingSearchToolsMethods::(\w+)<', l)]
assert len(inst) == 1, inst
F = re.match(r'template \w+ CThingSearchToolsMethods::(\w+)<', L[inst[0]]).group(1)
DECL = {'GetAllThings': 'ALLTHINGS_DECL', 'GetPFirstThing': 'FIRSTTHING_DECL', 'GetPBestThing': 'BESTTHING_DECL',
        'GetAllLeafThings': 'ALLLEAFTHINGS_DECL', 'GetPFirstLeafThing': 'FIRSTLEAFTHING_DECL', 'GetPBestLeafThing': 'BESTLEAFTHING_DECL'}[F]
leaf = 'Leaf' in F
# blocks: each Methods definition (comment lines above + template line + body to a column-0 '}')
def blocks():
    out = []
    for i, l in enumerate(L):
        m = re.match(r'(\w[\w\s\*]*?)\s*CThingSearchToolsMethods::(\w+)\(', l)
        if m and i > 0 and L[i-1].startswith('template'):
            s = i - 1
            while s > 0 and L[s-1].startswith('//'): s -= 1
            e = i
            while L[e] != '}': e += 1
            out.append((s, i, e, m.group(2)))
    return out
B = blocks()
assert F in [b[3] for b in B], (F, B)
# struct
ss = [i for i, l in enumerate(L) if l.startswith('struct CThingSearchToolsMethods')]
assert len(ss) == 1
se = ss[0]
while L[se] != '};': se += 1
others_used = False
new = []
drop = set(range(ss[0], se + 1))
if ss[0] > 0 and L[ss[0]-1].startswith('//'):
    k = ss[0]-1
    while L[k].startswith('//'): drop.add(k); k -= 1
for s, i, e, g in B:
    if g != F: drop.update(range(s, e + 1))
for i, l in enumerate(L):
    if i in drop: continue
    m = re.match(r'(\w[\w\s\*]*?)\s*CThingSearchToolsMethods::' + F + r'\((.*)\)\s*$', l)
    if m:
        l = l.replace('CThingSearchToolsMethods::', 'CThingSearchTools::').rstrip() + ' const'
    elif re.match(r'template \w+ CThingSearchToolsMethods::', l):
        assert l.rstrip().endswith(');'), l
        l = l.replace('CThingSearchToolsMethods::', 'CThingSearchTools::').rstrip()[:-1] + ' const;'
    if leaf and 'PeekTypeList(TThing::ThingListType)' in l:
        l = l.replace('PeekTypeList(TThing::ThingListType)', 'const_cast<CThingList*>(reinterpret_cast<const CThingList*>(&PeekTypeList(TThing::ThingListType)))')
    if l.startswith('#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST') or (l.startswith('#include "engine/CThingSearchTools.h"') and not any(x.startswith('#define FABLE_RETAIL_CTHINGSEARCHTOOLS_' + DECL) for x in new)):
        new.append('#define FABLE_RETAIL_CTHINGSEARCHTOOLS_' + DECL)
        if leaf: new.append('#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKTYPELIST')
    new.append(l)
# collapse blank-line runs left by removed blocks
out = []
for l in new:
    if l.strip() == '' and out and out[-1].strip() == '': continue
    out.append(l)
t2 = nl.join(out)
assert 'CThingSearchToolsMethods' not in re.sub(r'//.*', '', t2), [l for l in out if 'CThingSearchToolsMethods' in re.sub(r'//.*','',l)]
# header comment: full Leaf line + a name-fix note after the first comment block's Leaf line
note = ('// Name fix (P4A round 23, CThingSearchTools template unit): Ego_r.pdb / FableWin.pdb ' + PDB[:3] + F + '@..@CThingSearchTools@@QBE..@Z: the const' + nl +
        '//   member template is CThingSearchTools\'s own (flattened-branch opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_' + DECL + '), was the derived stand-in' + nl +
        '//   CThingSearchToolsMethods (QAE)' + ('; the list getter 0x0049C780 is the PDB CThingSearchTools::PeekTypeList(long) const (opt-in _PEEKTYPELIST, the' + nl +
        '//   S2_CST-7 route), was the stand-in\'s CThingList* PeekTypeList(long)' if leaf else '') + '. The unused stand-in members of the row went with it.')
lines = t2.split(nl)
li = [i for i, l in enumerate(lines) if l.startswith('// Leaf:')]
if li:
    lines[li[0]] = '// Leaf: ' + PDB
    lines.insert(li[0] + 1, note)
else:
    lines.insert(1, '// Leaf: ' + PDB); lines.insert(2, note)
os.makedirs(OUT, exist_ok=True)
open(os.path.join(OUT, os.path.basename(src)), 'w', newline='').write(nl.join(lines))
print(A, F, DECL, 'leaf' if leaf else '', os.path.basename(src))
