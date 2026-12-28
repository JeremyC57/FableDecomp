# fchk.py [OBJDIR] : for every row: each call in Fable.exe to a filter constructor or a filter user, against the name our object calls at the same offset
import struct,re,sys
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1/'
eb=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',eb,60)[0]; so=pe+24+struct.unpack_from('<H',eb,pe+20)[0]; vs,va,rs,rp=struct.unpack_from('<IIII',eb,so+8)
W={0x6af290:'IsTargettedAtThing',0x6af2b0:'IsOriginatedByThing'}
for a in open(R+'in.txt').read().split():
    leaf=re.search(r'(?m)^// Leaf: *(\S+)',open(R+'e/%s.cpp'%a,encoding='latin-1').read()); leaf=leaf and leaf[1]
    b=open(R+'%s/%s.obj'%(sys.argv[1] if sys.argv[1:] else 'e',a),'rb').read(); ns,_,sp,ny=struct.unpack_from('<HIII',b,2); st=sp+18*ny
    def nm(i):
        q=b[sp+18*i:sp+18*i+8]; 
        if q[:4]==b'\0\0\0\0': o=struct.unpack_from('<I',q,4)[0]; return b[st+o:b.index(b'\0',st+o)].decode()
        return q.rstrip(b'\0').decode()
    sel=None; i=0
    while i<ny:
        v,sec,ty,cl,ax=struct.unpack_from('<IhHBB',b,sp+18*i+8); n=nm(i)
        if ty==0x20 and sec>0 and cl==2 and (n==leaf or leaf is None and a in n): sel=(sec,v,n)
        i+=1+ax
    if not sel: print(a,'NO LEAF',leaf); continue
    q=20+40*(sel[0]-1); rel,nr=struct.unpack_from('<I',b,q+24)[0],struct.unpack_from('<H',b,q+32)[0]; good=bad=0; seen=[]
    for k in range(nr):
        o,s,t=struct.unpack_from('<IIH',b,rel+10*k)
        if t!=0x14: continue
        ad=int(a,16)+o-sel[1]; x=rp+ad-0x400000-va; T=(ad+4+struct.unpack_from('<i',eb,x)[0])&0xffffffff; n=nm(s)
        kind=[w for w in W.values() if '??0CMessageEventFilter_'+w in n]
        if T in W or kind:
            ok=T in W and kind==[W[T]]; good+=ok; bad+=not ok; seen.append('+%x %08x %s'%(o,T,W.get(T,'?') if ok else 'WRONG '+n[:60]))
        elif 'Filter' in n: seen.append('+%x %08x %s'%(o,T,re.sub(r'VCMessageEventFilter_','',n)[:110]))
    print(a,'filter constructors right',good,'wrong',bad); print('   '+'\n   '.join(seen))
