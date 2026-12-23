#!/usr/bin/env python3
"""renames.py: landed rows that stand in a slot of an engine class table under a name that is not the PDB name of the slot -> tmp/RENAMES.tsv
(address, old self, new self, slots, tables, PDB sets, verdict). A function that several PDB names share (folded bodies) keeps its name when that is one of them."""
import collections, csv, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import slottab as ST, claims
def thunk(a):
    """(offset, target) when the function is an adjustor (sub ecx, n; jmp target): the slot of a second base's table; its name is ??_E<class>@@W<n>AEPAXI@Z"""
    v = int(a, 16); b = ST.E[v - 0x400000:][:12]; n = {b'\x83\xe9': 3, b'\x81\xe9': 6}.get(b[:2])
    if not n or b[n] != 0xe9: return None
    return int.from_bytes(b[2:n], 'little'), '%08x' % ((v + n + 5 + int.from_bytes(b[n + 1:n + 5], 'little')) & 0xffffffff)
def num(n): return str(n - 1) if 1 <= n <= 10 else ''.join(chr(65 + int(c, 16)) for c in '%x' % n) + '@'
fn = collections.defaultdict(lambda: dict(land=set(), pdb=set(), tabs=[], sets=set(), rel=set()))
for x in csv.DictReader(open(ST.T + '/SLOTTAB.tsv'), delimiter='\t'):
    if x['fn'] == '00bfea08' or not x['pdb'] or not x['landed'] or re.search(r'NativeView|ConstructorView|_Retail|N_00', x['table']): continue
    f = fn[x['fn']]; f['land'] |= set(x['landed'].split()); f['tabs'].append(x['table']); f['sets'] |= set(x['sets'].split()); f['rel'].add(x['relation'])
    for p in x['pdb'].split():
        m = re.match(r'\?\?1(.*@@)([UME])AE@XZ$', p); h = thunk(x['fn']) if m else None; f['pdb'].add('??_E%sW%sAEPAXI@Z' % (m[1], num(h[0])) if h else '??_G%s%sAEPAXI@Z' % (m[1], m[2]) if m else p)
        if h:                                                # the function behind the adjustor: the deleting destructor itself
            g = fn[h[1]]; g['land'] |= set(ST.selfs.get(h[1], [])); g['pdb'].add('??_G%s%sAEPAXI@Z' % (m[1], m[2])); g['tabs'].append(x['table']); g['sets'] |= set(x['sets'].split())
# slot 1 of CShaderBase, CPixelShader and CVertexShader (0x0129A030, 0x0129A054, 0x0129B3D0) is one function; no table of the list, but every COMP / PMAN gate meets it
f = fn['00987cf0']; f['land'] |= set(ST.selfs['00987cf0']); f['pdb'].add('?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ'); f['tabs'].append('??_7CShaderBase@@6B@'); f['sets'] |= {'Ego_r', 'FableWin'}
rows = []
for a, f in sorted(fn.items()):
    if f['land'] & f['pdb'] or not f['land']: continue
    e = {p.replace('??_G', '??_E', 1) for p in f['pdb'] if p.startswith('??_G')}
    if f['land'] & e: continue
    v = 'rename' if len(f['pdb']) == 1 and len(f['land']) == 1 else 'several PDB names' if len(f['pdb']) > 1 else 'several landed names'
    o = sorted(f['land'])[0]; p = sorted(f['pdb'])[0]
    if v == 'rename' and o.split('@@')[0] == p.split('@@')[0] and o[0] == '?' and p[0] == '?': v = 'rename (letters only)'
    rows.append((a, ' '.join(sorted(f['land'])), ' '.join(sorted(f['pdb'])), str(len(f['tabs'])), ' '.join(sorted(set(f['tabs']))[:14]), ' '.join(sorted(f['sets'])), v, claims.holder(a) or ''))
open(ST.T + '/RENAMES.tsv', 'w').write('address\told\tnew\tslots\ttables\tsets\tverdict\theld\n' + ''.join('\t'.join(r) + '\n' for r in rows))
print(len(rows), collections.Counter(r[6] for r in rows), collections.Counter(r[7] for r in rows))
