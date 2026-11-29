#!/usr/bin/env python3
"""shape_census.py <DECLARED.tsv> <out.tsv>: no-compile shape of each made-up-class row (item 1): how the landed row spells its self
class relative to the real class. Shapes: methods_sub (a local `struct|class K : [public] Real {` stand-in subclass, the self defined
as K::Name), same_class_local (the row defines Real::Name on its own local model of Real), header_same (the row already includes the
header and defines Real::Name: the spelling differs elsewhere), standin_other (any other stand-in class), not_landed. Repo root, -I -B."""
import sys, csv, re, collections
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows()
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
out = []; c = collections.Counter()
for r in csv.DictReader(open(argv[0]), delimiter='\t'):
    a = r['address']; e = ent.get(a); s = scr[a]; k = s['klass'] or '?'; real = r['class']; mem = r['member']
    if not e: shape = 'not_landed'; src = ''
    else:
        src = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read()
        hdr = r['header'].replace('rebuild/include/', '')
        inc = ('"' + hdr + '"') in src
        if k != real and re.search(r'(?:struct|class)\s+' + re.escape(k) + r'\s*:\s*(?:public\s+)?' + re.escape(real) + r'\b', src): shape = 'methods_sub'
        elif k == real and re.search(r'^\s*(?:class|struct)\s+' + re.escape(real) + r'\s*(?::[^;{]*)?\{', src, re.M): shape = 'same_class_local'
        elif k == real and inc: shape = 'header_same'
        elif k == real: shape = 'same_class_other'
        else: shape = 'standin_other'
    nsc = 'y' if 'FABLE_RETAIL_NSCRIPT' in src else 'n'
    c[(r['state'], shape)] += 1
    out.append((a, r['stream'], r['screen'], real, mem, r['state'], shape, k, nsc, s['self_spelling'], s['target_symbol']))
with open(argv[1], 'w') as o:
    o.write('address\tstream\tscreen\tclass\tmember\tstate\tshape\tself_class\tnscript\tself\ttarget\n')
    for x in out: o.write('\t'.join(x) + '\n')
for k, v in sorted(c.items()): print(k, v)
