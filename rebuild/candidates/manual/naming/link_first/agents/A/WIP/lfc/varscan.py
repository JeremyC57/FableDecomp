# varscan.py EXE functions.tsv CLAIMS VAR..: every row of the manifest whose code holds the variable's address, with the names its landed source file uses and its newest claim
import sys,struct,re,bisect,glob,os
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
va,rs,rp=[(a,b,c) for v,a,b,c in (struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n))][0]; t=d[rp:rp+rs]
s=sorted({int(l[:8],16) for l in open(sys.argv[2],errors='replace') if re.match('[0-9a-fA-F]{8}\t',l)}); last={}
for l in open(sys.argv[3],errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>4:
        for a in p[2].lower().split(','): last[a.strip()]=p[1]+' '+p[4]
for v in sys.argv[4:]:
    b=struct.pack('<I',int(v,16)); r={}; p=t.find(b)
    while p>=0:
        a=0x400000+va+p; i=bisect.bisect_right(s,a)-1; r[s[i]]=r.get(s[i],0)+1; p=t.find(b,p+1)
    print(v,len(r),'rows')
    for a,k in sorted(r.items()): print('  %08x x%d %s'%(a,k,last.get('%08x'%a,'free')))
