"""objneed.py KIT LIST OBJDIR OUT : rows of LIST whose object binds an address of plan KIT under another name than chosen. Target = what Fable.exe holds at the relocated place of the row's own function (own function = the symbol whose bytes match retail at the row's address outside relocations). Reads only."""
import sys,os,re,csv,struct
S=os.environ['S'];K,LIST,OD,OUT=sys.argv[1:5]; nn=lambda s: re.sub(r'\?A0x[0-9a-fA-F]{0,8}','?A0x',s)
CH=dict(l.rstrip('\n').split('\t')[:2] for l in open('choice.tsv') if '\t' in l); T={}
for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3):
    if len(r)>9 and (r[2]==K or K=='ALL'): T[int(r[0],16)]=CH.get(r[0],r[4])
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def off(va):
    for vs,rva,rs,rp in SEC:
        d=va-0x400000-rva
        if 0<=d<rs: return rp+d
def read(p):
    b=open(p,'rb').read(); n,ps,nsy=struct.unpack_from('<H4xII',b,2); st=ps+18*nsy
    name=lambda o: b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0] if b[o:o+4]==b'\0\0\0\0' else b[o:o+8].rstrip(b'\0')
    sy={};i=0
    while i<nsy:
        o=ps+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if b[o:o+4]==b'\0\0\0\0':
            q=st+struct.unpack_from('<I',b,o+4)[0]; nm=b[q:b.index(b'\0',q)].decode('latin1')
        else: nm=b[o:o+8].rstrip(b'\0').decode('latin1')
        sy[i]=(nm,v,s,t,c); i+=1+a
    secs=[]
    for i in range(n):
        o=20+struct.unpack_from('<H',b,16)[0]+40*i; rs,rp,rr=struct.unpack_from('<III',b,o+16); nr=struct.unpack_from('<H',b,o+32)[0]; ch=struct.unpack_from('<I',b,o+36)[0]
        secs.append((b[rp:rp+rs] if rp else b'',[struct.unpack_from('<IIH',b,rr+10*j) for j in range(nr)],ch))
    return sy,secs
F={}
for d,_,f in os.walk(S+'/lanes/ED2/snap/rebuild/src/compiled'):
    for x in f:
        if x.endswith('.cpp'): F[x[-12:-4]]=d+'/'+x
def owner(a):
    for _ in range(4):
        if os.path.exists(OD+'/'+a+'.obj'): return a
        m=re.search(r'^#include "[^"]*compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(F[a],encoding='latin1').read(),re.M) if a in F else None
        if not m: return None
        a=m[1]
out=[];noobj=[];noself=[];ok=0
for a in open(LIST).read().split():
    o_=owner(a)
    if not o_: noobj.append(a); continue
    p=OD+'/'+o_+'.obj'
    sy,secs=read(p); A=int(a,16); fo=off(A); hit=None
    for nm,v,s,t,c in sy.values():
        if s<1 or not (t&0x20 or c==2) or not secs[s-1][2]&0x20: continue
        d,rl,_=secs[s-1]; body=bytearray(d[v:]); 
        later=[x[1] for x in sy.values() if x[2]==s and x[1]>v and x[3]&0x20]; L=(min(later)-v) if later else len(body); body=body[:L]
        rt=bytearray(E[fo:fo+L]); R=[(x-v,i,ty) for x,i,ty in rl if v<=x<v+L-3]
        for x,i,ty in R: body[x:x+4]=rt[x:x+4]
        while body and body[-1] in (0x90,0xcc): body.pop(); rt.pop()
        if bytes(body)==bytes(rt) and len(body) and (hit is None or len(body)>hit[0]): hit=(len(body),d,v,R)
    if not hit: noself.append(a); continue
    ok+=1; _,d,v,R=hit
    for x,i,ty in R:
        w=struct.unpack_from('<i',E,fo+x)[0]; ad=struct.unpack_from('<i',d,v+x)[0]
        t=(A+x+4+w-ad)&0xffffffff if ty==20 else (w-ad)&0xffffffff if ty in(6,7) else None
        if t in T and sy[i][4] in (2,3) and not sy[i][0].startswith(('.','$')) and (nn(sy[i][0])!=nn(T[t]) or os.environ.get('ALLNAMES')): out.append((a,'%08x'%t,sy[i][0],T[t]))
open(OUT,'w').write(''.join('\t'.join(r)+'\n' for r in sorted(set(out))))
print('read',ok,'no object',len(noobj),'own function not matched',len(noself),'| rows with a wrong name',len({r[0] for r in out})); open(OUT+'.left','w').write('\n'.join(noobj+noself)+'\n')
