"""slotnote.py KIT...: every "slot N of table 0xT" in DESCRIPTIVE.tsv and spec.tsv against Fable.exe: the word at T+4N is the row's address (or a jump to it), code stores T, and no other stored address lies between T and T+4N"""
import os,re,struct,sys
L=os.environ['L']; b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]; tx=b[S[0][3]:S[0][3]+S[0][2]]
def rd(a):
    for vs,va,rs,ro in S:
        if va+0x400000<=a<va+0x400000+rs: return struct.unpack_from('<I',b,ro+a-va-0x400000)[0]
st={}
def stored(a):
    if a not in st: st[a]=struct.pack('<I',a) in tx
    return st[a]
for k in sys.argv[1:]:
    n=bad=0
    for f in (L+'/k/%s/DESCRIPTIVE.tsv'%k,L+'/k/%s.spec.tsv'%k):
        if not os.path.exists(f): continue
        for l in open(f,encoding='utf-8'):
            m=re.search(r'(?:^|\t)([0-9a-f]{8})\t',l)
            if not m: continue
            a=int(m[1],16)
            for s,t in re.findall(r'slot (\d+) of (?:the )?(?:class )?(?:table|vtable) 0x([0-9A-Fa-f]{8})',l):
                n+=1; s=int(s); t=int(t,16); w=[]
                if rd(t+4*s)!=a: w.append('holds %08X'%(rd(t+4*s) or 0))
                if not stored(t): w.append('table not stored by code')
                w+=['another table starts at %08X'%(t+4*i) for i in range(1,s+1) if stored(t+4*i)]
                if w: bad+=1; print('LOOK',k,m[1],'slot',s,'of %08X'%t,'; '.join(w))
    print(k,'slot notes',n,'to look at',bad)
