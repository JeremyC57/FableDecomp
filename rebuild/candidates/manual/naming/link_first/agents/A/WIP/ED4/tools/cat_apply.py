"""cat_apply.py CATALOG_EDITS.tsv : puts the CompilerFlags lines into the worktree's catalog; HEAD's value must be the stated old one"""
import re,sys
p='rebuild/build_candidates.ps1'; b=open(p,'rb').read(); n=0
for l in open(sys.argv[1]).read().splitlines()[1:]:
    a,f,o,w=l.split('\t')
    if f=='Module': continue   # the gate applies it from the kit's CATALOG_EDITS.tsv
    assert f in('CompilerFlags','PassPattern'); i=b.index(b"Address = '%s'"%a.encode()); j=b.index(b'    }',i); e=b[i:j]; m=re.search(rb"%s = '([^']*)'"%f.encode(),e); assert (m[1].decode() if m else '-')==o,(a,o)
    if m: e2=e.replace(m[0],b"%s = '%s'"%(f.encode(),w.encode()))
    else: assert f=='CompilerFlags'; k=e.index(b'        PassPattern'); nl=b'\r\n' if b'\r\n' in e else b'\n'; e2=e[:k]+b"        CompilerFlags = '%s'"%w.encode()+nl+e[k:]
    b=b[:i]+e2+b[j:]; n+=1
open(p,'wb').write(b); print('catalog lines applied:',n)
