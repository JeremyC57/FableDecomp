# xref.py ADDR... : retail references to each address: E8 / E9 rel32 (call / jmp) from executable sections, and absolute dwords
# (vftable slots and other data), each absolute hit tagged when rtti.tsv lists it as a vftable slot.
import sys, struct, os, collections
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]
so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SEC=[]
for i in range(ns):
    q=so+40*i; vsz,va,rs,rp=struct.unpack_from('<IIII',E,q+8); ch=struct.unpack_from('<I',E,q+36)[0]
    SEC.append((va+0x400000,rs,rp,bool(ch&0x20000000)))
vts=collections.defaultdict(list)
for l in open(S+'/p4a/tv/rtti.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]!='class': vts[int(q[1],16)+4*int(q[2])].append(q[0])
T=[int(a,16) for a in sys.argv[1:]]; ts=set(T)
hits=collections.defaultdict(list)
for va,rs,rp,x in SEC:
    d=E[rp:rp+rs]
    if x:
        for i in range(len(d)-5):
            if d[i] in (0xe8,0xe9):
                tgt=va+i+5+struct.unpack_from('<i',d,i+1)[0]
                if tgt in ts: hits[tgt].append(('call' if d[i]==0xe8 else 'jmp','%08x'%(va+i)))
    for i in range(0,len(d)-3):
        v=struct.unpack_from('<I',d,i)[0]
        if v in ts:
            at=va+i; hits[v].append(('vft:'+vts[at][0] if at in vts else 'abs','%08x'%at))
for a in T:
    h=hits[a]; c=collections.Counter(k.split(':')[0] for k,_ in h)
    print('%08x\t%s\t%s'%(a,dict(c),' '.join('%s@%s'%x for x in h if not x[0].startswith('vft'))[:300]))
