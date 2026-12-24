"""catflag.py CATALOG_EDITS.tsv : sets CompilerFlags in the trial tree's catalog (cwd)"""
import sys,re
p='rebuild/build_candidates.ps1'; b=open(p,'rb').read()
for l in open(sys.argv[1]):
    q=l.rstrip('\n').split('\t')
    if len(q)<4 or q[1]!='CompilerFlags': continue
    i=b.index(b"Address = '%s'"%q[0].encode()); e=b.index(b'\n    }',i); blk=b[i:e]; m=re.search(rb"\r?\n        CompilerFlags = '([^']*)'",blk); new=b"        CompilerFlags = '%s'"%q[3].encode()
    if m and m.group(1).decode()==q[3]: print('has',q[0]); continue
    assert not m and q[2]=='-',(q,m); j=blk.index(b'        PassPattern'); blk=blk[:j]+new+b'\r\n'+blk[j:]; b=b[:i]+blk+b[e:]; print('set',q[0],q[3])
open(p,'wb').write(b)
