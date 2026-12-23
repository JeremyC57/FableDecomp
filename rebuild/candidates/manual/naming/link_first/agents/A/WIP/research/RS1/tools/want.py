"""want.py: for each table of TABLES.tsv retail's slots from Fable.exe (address, landed name, right name and why). Independent of SLOTS.tsv:
the method of a slot comes from the introducing class (both PDBs), the address from the exe, the spelling from the PDB name sets."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vt import *; import pdbn, json
pe = L.PE(os.environ['FABLE_EXE'])
SELF = {}; BYN = collections.defaultdict(set)
for l in open(LP + '/self.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: SELF[int(q[0], 16)] = q[1]; BYN[q[1]].add(q[0])
ESB = ['~', '?Main@%s@@%sAEXXZ', '?Init@%s@@%sAEXXZ', '?GetParentScript@%s@@%sBEPAVCScriptBase@@XZ', '?OnPersist@%s@@%sAEXAAVCPersistContext@@@Z', '?OnPredicateFail@%s@@%sAEXXZ', '?OnInterrupted@%s@@%sAEXXZ']
CSB = ['~', '?RegisterMain@%s@@%sAEXXZ', '?Main@%s@@%sAEXXZ', '?Init@%s@@%sAEXXZ', '?OnPersist@%s@@%sAEXAAVCPersistContext@@@Z']
BT = {'E': [pe.u32(0x012C3224 + 4*i) for i in range(7)], 'S': [pe.u32(0x012C1648 + 4*i) for i in range(5)]}
def fam(t, sl):
    if len(sl) == 7 and '@NScript@@6B@' in t: return 'E'
    if len(sl) == 5 and '@NScript@@6B@' in t: return 'S'
def right(t, fm, i, a):
    """(right name, reason) for a slot of an entity or level script; None when the PDBs have none"""
    base = BT[fm][i]
    if a == base: return SELF.get(a) if a != 0xbfea08 else '__purecall', 'inherited'
    p = t[4:-5].rstrip('@')
    if i == 0: c = ['??_G%s@@UAEPAXI@Z' % p]
    else: c = [(ESB if fm == 'E' else CSB)[i] % (p, x) for x in 'EMU']
    h = [x for x in c if pdbn.sets(x)]
    if len(h) == 1: return h[0], 'override ' + '+'.join(pdbn.sets(h[0]))
    return (c[0] if i == 0 else None), 'override, no PDB name' if not h else 'several'
if __name__ == '__main__':
    T = rd(ME + '/TABLES.tsv'); C = rd(S + '/lanes/LK2/out4/vft/vft_copies.tsv'); ts = {t['table'] for t in T}
    at = collections.defaultdict(set)
    for c in C:
        if c['table'] in ts: at[c['table']].add((c['retail'], c['retail_slots']))
    out = {}; n = collections.Counter(); bad = []
    for t in sorted(ts):
        for ra, k in at[t]:
            for r1 in ra.split():
                if not r1 or not k.isdigit(): n['no address'] += 1; continue
                sl = [pe.u32(int(r1, 16) + 4*i) for i in range(int(k))]; fm = fam(t, sl); rows = []
                for i, a in enumerate(sl):
                    ln = '__purecall' if a == 0xbfea08 else SELF.get(a)
                    w, why = right(t, fm, i, a) if fm else (None, '')
                    if fm:
                        st = 'agree' if w == ln else 'landed other' if w else 'no pdb'; n[(fm, why.split()[0], st)] += 1
                        if st != 'agree': bad.append((t, i, '%08x' % a, ln, w, why))
                    rows.append(('%08x' % a, ln, w, why))
                out.setdefault(t, {})[r1] = dict(fam=fm, slots=rows)
    json.dump(out, open(ME + '/work/want.json', 'w'), indent=0)
    for k, v in sorted(n.items(), key=str): print(v, k)
    print('tables with several retail addresses', [(t, list(v)) for t, v in out.items() if len(v) > 1][:10]); print('no address', [t for t in ts if t not in out])
    with open(ME + '/work/rowbad.tsv', 'w') as f:
        for b in bad: f.write('\t'.join(str(x) for x in b) + '\n')
