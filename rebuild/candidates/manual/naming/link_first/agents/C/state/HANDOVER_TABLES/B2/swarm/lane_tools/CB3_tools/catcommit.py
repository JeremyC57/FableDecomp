# catcommit.py CATALOG_EDITS.tsv: puts its CompilerFlags lines into the tree's catalog (the caller makes the LOCAL throwaway commit); HEAD's value must be the stated old one
import sys,os
sys.path.insert(0,os.environ['LT']+'/coordinator/kit'); import catalog_edits as C
p='rebuild/build_candidates.ps1'; R=[r for r in C.rows(sys.argv[1]) if r['field']=='CompilerFlags']; raw=open(p,'rb').read(); bom=raw[:3]==b'\xef\xbb\xbf'
t=C.edit(raw.decode('utf-8-sig'),R); open(p,'wb').write(('\ufeff' if bom else '').encode()+t.encode('utf-8')); print('flags of',[r['address'] for r in R])
