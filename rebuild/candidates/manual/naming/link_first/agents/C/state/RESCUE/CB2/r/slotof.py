# slotof.py ADDR.. : tables (names of the act*.tsv lists and GROUPS2) and slots that hold a function
import sys,os,struct,bisect
S='/tmp/claude-0/s/912842151751/scratchpad/'; x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
sec=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]; nm=[x[o+40*i:o+40*i+8].rstrip(b'\0') for i in range(n)]
vs,va,rs,rp=sec[nm.index(b'.rdata')]; T={}
import csv
for l in open(S+'lanes/CB2/tt/rttivt.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    for i,c in enumerate(q):
        c=c.lower().replace('0x','')
        if len(c)==8 and c[:2]=='01':
            T[int(c,16)]=q[0] if i else q[1]
k=sorted(T)
for a in sys.argv[1:]:
    b=struct.pack('<I',int(a,16)); p=x.find(b,rp,rp+rs); r=[]
    while p>=0:
        v=p-rp+va+0x400000; i=bisect.bisect_right(k,v)-1; r.append('%08X %s slot %d'%(k[i],T[k[i]],(v-k[i])//4)); p=x.find(b,p+1,rp+rs)
    print(a,'; '.join(r))
