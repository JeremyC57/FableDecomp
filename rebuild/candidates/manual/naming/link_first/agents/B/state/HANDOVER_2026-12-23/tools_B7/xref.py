# xref.py ADDR.. : retail functions (manifest starts) that call or jump to ADDR (E8/E9 rel32) or hold it as a dword
import sys,struct,bisect
d=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,pe+24+oh+40*i+8) for i in range(ns)]
F=sorted(int(l.split('\t')[0],16) for l in open('LANEROOT/p9_b7/wt2/rebuild/manifest/functions.tsv') if l[:8].strip('0123456789abcdefABCDEF')=='')
tgt={int(a,16):set() for a in sys.argv[1:]}
vs,va,rs,ro=S[0]; b=d[ro:ro+rs]; base=0x400000+va
import re
for m in re.finditer(rb'(?=[\xe8\xe9])',b):
    i=m.start()
    if i+5<=len(b):
        t=base+i+5+struct.unpack_from('<i',b,i+1)[0]
        if t in tgt: tgt[t].add(F[bisect.bisect_right(F,base+i)-1])
for t,s in tgt.items(): print('%08x <-'%t,' '.join('%08x'%x for x in sorted(s)[:14]),len(s))
