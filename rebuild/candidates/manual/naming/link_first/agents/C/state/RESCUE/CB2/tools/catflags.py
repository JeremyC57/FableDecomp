"""catflags.py CATALOG_EDITS.tsv : apply CompilerFlags lines to rebuild/build_candidates.ps1 of the current tree (same code as mktab.sh)"""
import sys,re
p='rebuild/build_candidates.ps1'; b=open(p,'rb').read()
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t')
    if len(q)<4 or q[1]!='CompilerFlags': continue
    i=b.index(b"Address = '%s'"%q[0].encode()); e=b.index(b'\n    }',i); blk=b[i:e]; m=re.search(rb"\r?\n        CompilerFlags = '([^']*)'",blk)
    assert (m.group(1).decode() if m else '-')==q[2],(q,m)
    nl=b'\r\n' if b'\r\n' in blk else b'\n'; new=b"        CompilerFlags = '%s'"%q[3].encode()
    if m: blk=blk[:m.start()]+(nl+new if q[3]!='-' else b'')+blk[m.end():]
    else: j=blk.index(b'        PassPattern'); blk=blk[:j]+new+nl+blk[j:]
    b=b[:i]+blk+b[e:]; print('flags',q[0],q[3])
open(p,'wb').write(b)
