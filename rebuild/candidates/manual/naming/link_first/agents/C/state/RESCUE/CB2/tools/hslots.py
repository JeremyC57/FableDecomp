"""hslots.py KIT [WRITE_ROOT..] : headers of r/KIT/inc whose first lines say 'the own functions carry their slot below': writes '// slot N 0xADDR' behind each own virtual function without one.
Slot from the class table in a trial object of the kit (name at each offset), address from the table in Fable.exe. With further roots (folders that hold include/engine) the same text goes there."""
import sys,re,glob,os,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/'+K+'/'
E=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; oh=struct.unpack_from('<H',E,pe+20)[0]
sec=[struct.unpack_from('<IIII',E,pe+24+oh+40*i+8) for i in range(n)]
def dw(va):
    r=va-0x400000
    for vs,v,rs,ro in sec:
        if v<=r<v+rs: return struct.unpack_from('<I',E,ro+r-v)[0]
def tab(p,want):
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; Y=[]; i=0; names={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; q=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); v,s=struct.unpack_from('<Ih',b,o+8); names[i]=(q.decode('latin-1'),v,s); i+=1+b[o+17]
    for i,(q,v,s) in names.items():
        if q==want and s>0:
            h=20+40*(s-1); rp,nr=struct.unpack_from('<I',b,h+24)[0],struct.unpack_from('<H',b,h+32)[0]
            return {(struct.unpack_from('<I',b,rp+10*k)[0]-v)//4:names[struct.unpack_from('<I',b,rp+10*k+4)[0]][0] for k in range(nr) if struct.unpack_from('<I',b,rp+10*k)[0]>=v}
objs=[p for d in ('cc/new','e','cmp') for p in glob.glob(R+d+'/*.obj') if 'head' not in p]
for h in sorted(glob.glob(R+'inc/engine/*.h')):
    t=open(h,encoding='latin-1',newline='').read()
    if 'the own functions carry their slot below' not in t: continue
    c=re.search(r'(?m)^class (\w+) : public',t)[1]; ta=int(re.search(r'Table (0x[0-9A-F]{8})',t)[1],16); T=None
    for p in objs:
        if ('??_7%s@@6B@'%c).encode() in open(p,'rb').read(): T=tab(p,'??_7%s@@6B@'%c)
        if T: break
    if not T: print('NO TABLE',c); continue
    out=[]; ch=0
    for l in t.split('\n'):
        m=re.match(r'\s*virtual .*?(~?\w+)\(',l)
        if m and not re.search(r'slot \d+',l):
            w='??_G' if m[1][0]=='~' else '?%s@%s@@'%(m[1],c); s=[i for i,q in T.items() if q.startswith(w)]
            if len(s)!=1: print('LOOK',c,m[1],s,[T[i] for i in s])
            else:
                l=l.rstrip('\r'); a=dw(ta+4*s[0]); l=(l+'   // slot %d 0x%08X'%(s[0],a)) if '//' not in l else l.replace('//','// slot %d 0x%08X,'%(s[0],a),1); ch+=1; print(c,l.strip())
        out.append(l)
    if ch:
        u='\n'.join(out); open(h,'w',encoding='latin-1',newline='').write(u)
        for r in sys.argv[2:]:
            q=r+'/include/engine/'+os.path.basename(h); assert open(q,encoding='latin-1',newline='').read()==t,q; open(q,'w',encoding='latin-1',newline='').write(u)
