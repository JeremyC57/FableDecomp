"""catapply.py EDITS (address field old new, no header): apply catalog edits to rebuild/build_candidates.ps1 as land_check step 1b does"""
import re,sys
p='rebuild/build_candidates.ps1'; raw=open(p,'rb').read(); t=raw.decode('utf-8-sig')
for l in open(sys.argv[1]).read().splitlines():
    a,f,old,new=l.split('\t')[:4]
    if a=='address': continue
    m=re.search(r"\[pscustomobject\]@\{(\r?\n)        Address = '%s'\r?\n"%a,t); nl=m[1]; s=m.start(); e=t.index('    }',m.end()); b=t[s:e]
    c=re.search(r"^        %s = '([^']*)'\r?$"%f,b,re.M)
    if old=='-': assert c is None,l; i=b.index('        PassPattern'); b=b[:i]+"        %s = '%s'"%(f,new)+nl+b[i:]
    else: assert c and c[1]==old,l; b=b[:c.start(1)]+new+b[c.end(1):]
    t=t[:s]+b+t[e:]
open(p,'wb').write((b'\xef\xbb\xbf' if raw[:3]==b'\xef\xbb\xbf' else b'')+t.encode()); print('catalog applied')
