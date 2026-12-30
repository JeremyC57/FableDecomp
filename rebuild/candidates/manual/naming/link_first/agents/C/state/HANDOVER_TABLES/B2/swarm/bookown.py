"""bookown.py INPUT OBJDIR [NAME=ADDR ..] : every NOHOME_BOOK.tsv line of the input (addr:) against the copies in the kit's OWN new objects: bytes with relocated fields masked, size to the next int3 or function not judged, and every relocation whose symbol has one home. Extra NAME=ADDR are judged too. Last line BOOKOWN bad n."""
import sys,struct,os
S='SCRATCH/'; sys.path.insert(0,'/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import objeq_rename as OQ
I,D=sys.argv[1:3]; X=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]; vs,va,rs,rp=struct.unpack_from('<IIII',X,so+8)
rd=lambda a,n:X[rp+a-0x400000-va:rp+a-0x400000-va+n]
B=[]
for l in (open(I+'/NOHOME_BOOK.tsv',encoding='latin1').read().split('\n')[1:] if os.path.exists(I+'/NOHOME_BOOK.tsv') else []):
    q=l.split('\t')
    if len(q)>1 and q[1][:5]=='addr:': B.append((q[0],int(q[1][5:13],16)))
B+=[(x.rsplit('=',1)[0],int(x.rsplit('=',1)[1],16)) for x in sys.argv[3:]]
home={}
R='/home/user/FableDecomp/rebuild/oracles/'
for p,i,j in((R+'reloc_bindings.tsv',0,1),(R+'self_symbols.tsv',1,0),(I+'/HAND.tsv',2,3)):
    for l in open(p,encoding='latin1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>max(i,j): home.setdefault(q[i],set()).add(q[j].lower())
bad=0
for n,a in B:
    ok=[];no=[]
    for f in sorted(os.listdir(D)):
        if not f.endswith('.obj'): continue
        s,y=OQ.coff(D+'/'+f)
        for t in y.values():
            if t['name']!=n or t['sec']<1: continue
            c=s[t['sec']-1]; w=bytearray(c['raw']); g=bytearray(rd(a,len(w))); r=''
            for o,si,ty in c['rel']:
                v=struct.unpack_from('<i',g,o)[0]; e=struct.unpack_from('<i',w,o)[0]; tg='%08x'%((a+o+4+v-e if ty==20 else v-e)&0xffffffff); h=home.get(y[si]['name'],set())
                if h and tg not in h: r+=' %s goes to %s, home %s'%(y[si]['name'][:80],tg,sorted(h)[:3])
                w[o:o+4]=g[o:o+4]=b'\0\0\0\0'
            if w!=g: r=' bytes differ (%d)'%len(w)+r
            (no if r else ok).append(f[:8]+r)
    bad+=len(no); print('%08x'%a,n[:90],'EQ',len(ok),'DIFFERENT',len(no),*no[:12],sep=' | ')
print('BOOKOWN bad',bad)
