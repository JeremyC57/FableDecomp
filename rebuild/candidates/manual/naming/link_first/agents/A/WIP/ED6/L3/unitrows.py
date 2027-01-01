"""unitrows.py [ROW_OBJ_DIR] : every row of the tree that compiles a file of CodaContext.cpp's unit (by include line, through any number of steps), and what the unit's new object has for it, against Fable.exe:
an ordinary row: its function, bytes outside the address fields and the target of each call; an unwind row: the block at its own address, found by bytes, with its offset, the function whose unwind data hold it, and targets"""
import os,re,glob,struct,sys
S=os.environ['S']; W=S+'/wt_ed2/'; N=S+'/lanes/ED2/n1/'; s=open(N+'w/q4.py').read(); exec(s[:s.index("Y='??0")]); E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(n)]
def rd(a,z):
    for vs,va,rs,ro in SC:
        if va<=a-0x400000<va+rs: return E[ro+a-0x400000-va:ro+a-0x400000-va+z]
T={}
for f,i,j in (('self_symbols',0,1),('reloc_bindings',1,0)):
    for l in open(W+'rebuild/oracles/%s.tsv'%f,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: T.setdefault(q[j],set()).add(q[i].lower())
T.setdefault('?SetError@CCodaContext@@QAEXH@Z',set()).add('00c3d090')
roots={'00c3dfd0','00c3db80','00c3dde0','00c3d090','00c3da00','00c3da60','00c3dcd0','00c3df10'}; inc={}
for p in glob.glob(W+'rebuild/**/*.cpp',recursive=True):
    for m in re.findall(rb'^[ \t]*#[ \t]*include[ \t]*"[^"\n]*?_([0-9a-f]{8})\.cpp"',open(p,'rb').read(),re.M): inc.setdefault(m.decode(),set()).add(p[len(W):])
seen=set(roots); todo=list(roots); by={}
while todo:
    a=todo.pop()
    for p in inc.get(a,()):
        by.setdefault(p,set()).add(a); b=p[-12:-4]
        if '/src/compiled/' in p and b not in seen: seen.add(b); todo.append(b)
kit=set(open(os.environ['S']+'/codex_review/kits/C_ONE_LEFT3/rows.txt').read().split()); other=sorted(p for p in by if '/src/compiled/' not in p and not p.startswith('rebuild/candidates/'))   # rebuild/candidates: notes and old kits, nothing is built from them
o=N+'w/LEFT3/on/obj/00c3dfd0.obj'; F=funcs(o); b=open(o,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; Y={}; i=0; asc={}
while i<nn:
    q=ps+18*i; x=b[q:q+8]; nm=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8); Y[i]=(nm,v,sc)
    if c==3 and ax and v==0 and sc>0 and nm.startswith('.') and sc not in asc: asc[sc]=(struct.unpack_from('<H',b,q+18+12)[0],b[q+18+14])
    i+=1+ax
def sec(k): q=20+oh+40*(k-1); z,r,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]; return b[q:q+8].rstrip(b'\0'),b[r:r+z],[(struct.unpack_from('<I',b,rr+10*j)[0],Y[struct.unpack_from('<I',b,rr+10*j+4)[0]],struct.unpack_from('<H',b,rr+10*j+8)[0]) for j in range(nr)]
XS={k:sec(k) for k in range(1,ns+1)}; owner={v[2]:v[0] for v in Y.values() if v[2]>0 and v[0][:1]=='?' and XS[v[2]][0]==b'.text'}
def same(ad,c,R):
    r=bytearray(rd(ad,len(c))); d=bytearray(c)
    for o_,_,_ in R: r[o_:o_+4]=d[o_:o_+4]=b'\0\0\0\0'
    return r==d
def targets(ad,R,c):
    bad=[]; ok=0
    for o_,y,ty in R:
        x=struct.unpack('<I',rd(ad+o_,4))[0]; x=(x+ad+o_+4)&0xffffffff if ty==0x14 else x
        add=struct.unpack_from('<i',c,o_)[0]; x=(x-add)&0xffffffff   # the number in the address field counts from the symbol
        if y[0][:12]=='__ehhandler$' and y[2]>0 and same(x-y[1],XS[y[2]][1],XS[y[2]][2]): ok+=1   # the handler stands in the unwind block that Fable.exe has there
        elif y[0]=='___CxxFrameHandler' and x==0xbfeb34: ok+=1   # VC7.1's library function, the same address in every block of Fable.exe read here
        elif y[0][:2]=='$T' and y[2]>0 and same(x-y[1],XS[y[2]][1],XS[y[2]][2]): ok+=1   # the unwind data that Fable.exe has there
        elif y[0] in T and '%08x'%x in T[y[0]]: ok+=1
        elif y[0] in T: bad.append('%s -> %08x'%(y[0],x))
        else: bad.append('no line for %s (Fable.exe: %08x)'%(y[0][:60],x))
    return '%d targets right'%ok+(', '+'; '.join(bad) if bad else '')
bad=0
for a in sorted(seen):
    src=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; ad=int(a,16); k='kit' if a in kit else 'NOT IN THE KIT'; via=' '.join(sorted(by.get(src[len(W):],{'-'})))
    if a>='01210000':
        H=[(q,off) for q,(nm,c,R) in XS.items() if nm==b'.text$x' for off in range(len(c)) if len(c)>=off+11 and off%11==0 and same(ad,c[off:off+(21 if off+21==len(c) else 11)],[(x-off,y,z) for x,y,z in R if off<=x<off+(21 if off+21==len(c) else 11)])]
        H=[(q,off) for q,off in H if rd(ad-off,1) is not None and same(ad-off,XS[q][1],XS[q][2])]; r=[]; par=[re.search(rb'^// Leaf:\s*(\S+)',open(glob.glob((N+'w/LEFT3/' if z in kit else W)+'rebuild/src/compiled/*/*/*_%s.cpp'%z)[0],'rb').read(),re.M)[1].decode() for z in by[src[len(W):]]]; H=[(q,off) for q,off in H if owner.get(asc.get(q,(0,0))[0]) in par]   # small blocks look alike: only that of the row's own function
        for q,off in H:
            r.append('block of %d bytes at %08x, offset +%x, of %s; whole block equal; %s'%(len(XS[q][1]),ad-off,off,owner.get(asc.get(q,(0,0))[0],'?')[:60],targets(ad-off,XS[q][2],XS[q][1])))
        print(a,'unwind row |',k,'| includes',via,'|',' || '.join(r) or 'NO BLOCK'); bad+=not r
    else:
        L=re.search(rb'^// Leaf:\s*(\S+)',open(N+'w/LEFT3/'+src[len(W):] if a in kit else src,'rb').read(),re.M); nm=L[1].decode()
        ss=next((v[2] for v in Y.values() if v[0]==nm and v[2]>0),0); nm_,c,R=XS[ss] if ss else ('',b'',[]); e=ss and same(ad,c,R); bad+=not e; print(a,'row |',k,'| includes',via,'|',nm[:70],len(c),'bytes','EQUAL' if e else 'DIFFERENT OR MISSING',targets(ad,R,c) if ss else '')
print('files outside src/compiled that include one of them:',other or 'none'); print('rows',len(seen),'not equal',bad,'not in the kit',sorted(seen-kit))
