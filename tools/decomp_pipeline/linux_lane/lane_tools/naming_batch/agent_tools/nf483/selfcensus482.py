#!/usr/bin/env python3
"""selfcensus482.py [--refs <out REFS.tsv> --exclude a,b,..] <objdir_glob> <symbol...>: for each compiled HEAD census object (work/g/<a>_D/<a>.obj), every external symbol
(DEF / UND, nf.ext_syms) and every relocation target naming one of the given symbols (the old self spellings a class port would
flip QAE -> UAE). Prints one line per hit; no hit for a symbol = no landed census object binds or defines it."""
import sys, os, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
args = sys.argv[1:]; refs = excl = None
if args[0] == '--refs': refs, excl, args = args[1], set(args[3].split(',')), args[4:]
objs = sorted(o for o in glob.glob(args[0]) if not excl or os.path.basename(o)[:-4] not in excl); want = set(args[1:]); hits = {w: [] for w in want}
for o in objs:
    a = os.path.basename(o)[:-4]
    for s in nf.ext_syms(o):
        k, n = s.split(' ', 1)
        if n in want: hits[n].append('%s:%s' % (a, k))
    secs, sl = nf.coff(o)
    for x in secs:
        for off, sym, t in x['rel']:
            if sym in want and x['name'].startswith('.rdata'): hits[sym].append('%s:RDATA_RELOC' % a)
print('objects', len(objs))
for w in sorted(want): print(w, 'NONE' if not hits[w] else ' '.join(sorted(set(hits[w]))))
if refs:   # finalize480 / finalize482 census format (ref_scan480 REFS.tsv): symbol, status NONE / REFS, addresses
    os.makedirs(os.path.dirname(refs), exist_ok=True)
    open(refs, 'w').write('symbol\tstatus\taddresses\n' + ''.join('%s\t%s\t%s\n' % (w, 'REFS' if hits[w] else 'NONE', ','.join(sorted({h.split(':')[0] for h in hits[w]}))) for w in sorted(want)))
