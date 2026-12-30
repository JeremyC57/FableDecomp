"""inflightkit.py ROWFILE... : rows of a kit that still stand on the local in-flight lists (ship_c.sh refuses them). Needs a claim line with 'taken from EDn, given by A 2026-12-27 21:07'."""
import sys,re,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'
L={f.split('/')[-1][:-4]:set(open(f).read().lower().split()) for f in glob.glob(S+'p7_inflight/*.txt')}
for f in sys.argv[1:]:
    r=set(re.findall(r'\b[0-9a-f]{8}\b',open(f).read().lower()))
    for n,s in sorted(L.items()):
        if r&s: print(f.split('/')[-2]+'/'+f.split('/')[-1],n,' '.join(sorted(r&s)))
