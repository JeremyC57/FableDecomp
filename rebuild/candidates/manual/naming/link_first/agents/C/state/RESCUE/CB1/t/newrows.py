#!/usr/bin/env python3
"""newrows.py KITDIR: the new rows of a kit, one address a line. New = the address stands in KITDIR/NEW_ROWS.tsv AND HEAD (git, BASEREF, else origin/FullDecomp-C) has no source file *_ADDR.cpp and no catalog entry for it.
A row of the list that HEAD has: message on stderr, exit 1, no address printed. No NEW_ROWS.tsv = no line, exit 0. Used by vtleft.py, step7b.sh and ready.sh (main, 2026-12-27)."""
import os,re,sys,subprocess
def new(kit):
    p=os.path.join(kit,'NEW_ROWS.tsv')
    if not os.path.exists(p): return []
    r=[l.split('\t')[0].strip().lower() for l in open(p).read().split('\n')[1:] if l.strip()]
    if not r: return []
    W=os.environ['S']+'/wt_coord'; B=os.environ.get('BASEREF') or 'origin/FullDecomp-C'; g=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True,text=True,check=True,errors='replace').stdout
    f=g('ls-tree','-r','--name-only',B,'rebuild/src/compiled'); have=set(re.findall(r'_([0-9a-f]{8})\.cpp$',f,re.M)); c=g('show',B+':rebuild/build_candidates.ps1')
    if len(have)<10000: sys.exit('newrows: STOP only %d sources read at %s'%(len(have),B))
    for a in r:
        if not re.fullmatch('[0-9a-f]{8}',a): sys.exit('newrows: STOP not an address: '+a)
        if a in have or "Address = '%s'"%a in c: sys.exit('newrows: STOP %s stands in NEW_ROWS.tsv, but HEAD (%s) has this row'%(a,B))
    return r
if __name__=='__main__': print('\n'.join(new(sys.argv[1])),end='\n' if new(sys.argv[1]) else '')
