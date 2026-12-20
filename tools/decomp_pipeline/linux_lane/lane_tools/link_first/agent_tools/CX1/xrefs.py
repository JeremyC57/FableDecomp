#!/usr/bin/env python3
"""xrefs.py ADDR... : retail call/jmp rel32 sites and abs32 references to each target, each mapped to the containing landed row
(nearest row start <= site in the committed tree REV of $W, default HEAD). Exe-based: independent of the census cache."""
import os,sys,struct,re,subprocess,bisect
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
sh=pe+24+so; base=0x400000; secs=[]
for k in range(ns):
    nm,vs,va,rs,ro=struct.unpack_from('<8sIIII',d,sh+40*k); secs.append((nm.rstrip(b'\0').decode(),va+base,vs,ro,rs))
def f2v(o):
    for n,va,vs,ro,rs in secs:
        if ro<=o<ro+rs: return va+o-ro,n
    return None,None
W=os.environ.get('W'); REV=os.environ.get('REV','HEAD')
files=subprocess.run(['git','-C',W,'ls-tree','-r','--name-only',REV,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
starts=sorted({int(m.group(1),16) for f in files for m in [re.search(r'_([0-9a-f]{8})\.cpp$',f)] if m})
def row(v):
    i=bisect.bisect_right(starts,v)-1; return '%08x'%starts[i] if i>=0 else '?'
tx=[s for s in secs if s[0]=='.text'][0]
for a in sys.argv[1:]:
    t=int(a,16); out=[]
    n,va,vs,ro,rs=tx
    for i in range(ro,ro+rs-5):
        if d[i] in (0xE8,0xE9) and struct.unpack_from('<i',d,i+1)[0]+va+(i-ro)+5==t:
            s=va+(i-ro); out.append(('call' if d[i]==0xE8 else 'jmp',s))
    pat=struct.pack('<I',t); i=d.find(pat)
    while i>=0:
        v,sn=f2v(i)
        if v: out.append(('abs:'+sn,v))
        i=d.find(pat,i+1)
    print('==',a,len(out))
    for k,s in out: print('  %-10s %08x row %s'%(k,s,row(s) if k in('call','jmp','abs:.text') else '-'))
