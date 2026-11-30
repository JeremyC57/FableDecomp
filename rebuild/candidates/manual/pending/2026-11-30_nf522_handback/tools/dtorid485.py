#!/usr/bin/env python3
"""dtorid485.py <agent folder>: R481-7 destructor-identity research by script (no edits). For each (caller, target) destructor line:
the caller's catalog name (is it a deleting destructor of class D?), the target's catalog name, the vftable constants the target stores
(class owning each vftable in rebuild/manifest/rtti-vtables.tsv), whether rtti_bases.tsv makes the target's PDB class a base of D, and
the PDB name sets (Ego_r / FableWin / Ego_d) for ??1D. Also sweeps the tracker's records for every ??1 pdb_spelling bound to more than one
target (one name, several bodies). Writes <folder>/evidence/dtorid485.tsv and evidence/dtor_multi485.tsv. Prints facts only (no bytes)."""
import sys, csv, re, json, capstone, collections
A = sys.argv[1]; R = '/home/user/FableDecomp/'; csv.field_size_limit(10**9)
LINES = [('004e0d62', '004e0d7e'), ('004e422f', '004e424b'), ('006c2e90', '00a44620'), ('0073fe70', '00739e20'), ('007408c0', '00739e20'),
         ('00740990', '00739e20'), ('00868100', '00739e20'), ('008e36b0', '00739e20'), ('008e39d0', '00739e20')] + [(c, '00a0d3d0') for c in ('0048b3b0', '0048b400', '0048b440', '0048b4a0', '0048b500', '0048b540', '0048b580', '0048b660', '0048b6c0')]
need = {x for l in LINES for x in l}
cat = {}
for r in csv.DictReader(open(R + 'rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8-sig'), delimiter='\t'):
    a = r['address'].lower().replace('0x', '')
    if a in need: cat[a] = (r['name'], r['bytes'])
vt = collections.defaultdict(set)
for r in csv.DictReader(open(R + 'rebuild/manifest/rtti-vtables.tsv'), delimiter='\t'): vt[r['vtable_va'].lower()].add(r['class'])
bases = {}
for r in csv.DictReader(open(R + 'ghidra_out/rtti_bases.tsv'), delimiter='\t'):
    bases[r['class']] = [x.split('@')[0] for x in r['all'].split(';') if x]
names = {}
for f, tag in (('egor_pdb_names.tsv', 'egor'), ('fablewin_pdb_names.tsv', 'fablewin'), ('egod_carved_names.tsv', 'egod')):
    for l in open(R + 'ghidra_out/' + f, encoding='utf-8', errors='replace'):
        x = l.rstrip('\n').split('\t')
        if len(x) >= 2 and x[1].startswith('??1'): names.setdefault(x[1], set()).add(tag)
rec = json.load(open(A + '/work/trk_base_rec.json'))
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def vstores(a):
    o = []
    for i in md.disasm(bytes.fromhex(cat[a][1]), int(a, 16)):
        m = re.match(r'^dword ptr \[\w+(?: \+ 0x[0-9a-f]+)?\], (0x[0-9a-f]+)$', i.op_str)
        if i.mnemonic == 'mov' and m and '%08x' % int(m.group(1), 16) in vt: o.append('/'.join(sorted(vt['%08x' % int(m.group(1), 16)])))
    return o
def calls(a): return ['%08x' % int(i.op_str, 16) for i in md.disasm(bytes.fromhex(cat[a][1]), int(a, 16)) if i.mnemonic == 'call' and i.op_str.startswith('0x')]
def mangle_dtor(cls):
    p = cls.split('::'); return '??1' + '@'.join(reversed(p)) + '@@UAE@XZ'
out = [('caller', 'caller_catalog', 'caller_class', 'target', 'target_catalog', 'target_pdb_spelling', 'target_vftables', 'pdb_class_is_rtti_base',
        'caller_calls_target', 'caller_own_dtor_in_pdb_sets', 'verdict', 'proposed_name')]
for c, t in LINES:
    cn = cat[c][0]; tn = cat[t][0]; P = rec.get(t, {}).get('pdb_spelling', '')
    D = re.sub(r"::`(scalar|vector)[_ ]deleting[_ ]destructor'$", '', cn)
    pq = re.match(r'^\?\?1(.*?)@@', P).group(1).split('@'); pcls = '::'.join(reversed(pq))
    isbase = pcls in bases.get(D, [])
    own = mangle_dtor(D); ownsets = ','.join(sorted(names.get(own, set()))) or '-'
    vs = vstores(t)
    if isbase and (not vs or any(pcls in v for v in vs)):
        v, prop = 'BASE_DTOR_CALL: P stands (a derived deleting destructor calling its base destructor)', P
    elif not isbase and ownsets != '-':
        v, prop = 'MISLABEL: the deleting destructor of %s calls its own ~%s; %s is not an RTTI base' % (D, D.split('::')[-1], pcls), own
    else: v, prop = 'UNDECIDED', ''
    out.append((c, cn, D, t, tn, P, ';'.join(vs) or '-', str(isbase), str(t in calls(c)), ownsets, v, prop))
open(A + '/evidence/dtorid485.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
by = collections.defaultdict(list)
for t, r in rec.items():
    p = r.get('pdb_spelling') or ''
    if p.startswith('??1') and r.get('tier') == 'T1': by[p].append(t)
multi = [(p, ','.join(sorted(ts))) for p, ts in by.items() if len(ts) > 1]
open(A + '/evidence/dtor_multi485.tsv', 'w').write('pdb_spelling\ttargets\n' + ''.join('%s\t%s\n' % x for x in sorted(multi)))
for x in out: print('\t'.join(x)[:330])
print('T1 destructor spellings on more than one target:', len(multi))
