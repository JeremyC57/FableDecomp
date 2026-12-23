"""cmp.py DIR ADDR ... : compiles each row of the worktree and compares the code of its Leaf symbol with Fable.exe, relocated words masked; prints the relocation targets with retail's address"""
import os,re,struct,subprocess,sys,glob
W=os.environ['W'];D=sys.argv[1]; d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
bad=0
for a in sys.argv[2:]:
    f=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; leaf=re.search(r'// Leaf: (\S+)',open(f).read())[1]; ob='%s/%s.n.obj'%(D,a)
    q=subprocess.run([sys.executable,'-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,ob]+(re.findall(r'// Flags: (.+)',open(f).read())[:1] or [''])[0].split(),capture_output=True,text=True,timeout=100,stdin=subprocess.DEVNULL)
    if not os.path.exists(ob): print(a,'NO OBJECT',q.stdout[-500:],q.stderr[-200:]); bad+=1; continue
    b=open(ob,'rb').read(); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; ho=20+struct.unpack_from('<H',b,16)[0]
    nm=lambda x: b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0].decode() if x[:4]==b'\0'*4 else x.rstrip(b'\0').decode()
    sy=[];i=0
    while i<ns: p=so+18*i; x=(nm(b[p:p+8]),)+struct.unpack_from('<IhHBB',b,p+8); sy+=[x]+[None]*x[5]; i+=1+x[5]
    h=[x for x in sy if x and x[0]==leaf and x[2]>0]
    if len(h)!=1: print(a,'NO SYMBOL',leaf); bad+=1; continue
    _,v,s,*_=h[0]; vs,va,rs,rp,rl,_,nr=struct.unpack_from('<IIIIIIH',b,ho+40*(s-1)+8); code=bytearray(b[rp+v:rp+rs]); ret=bytearray(rd(int(a,16),len(code))); R=[]
    for k in range(nr):
        ra,si,ty=struct.unpack_from('<IIH',b,rl+10*k); w=struct.unpack_from('<I',ret,ra-v)[0]; R.append('%s=%08x'%(sy[si][0][:40],w if ty==6 else (int(a,16)+ra-v+4+w)&0xffffffff)); code[ra-v:ra-v+4]=ret[ra-v:ra-v+4]=b'\0'*4
    ok=code==ret; bad+=not ok; print(a,'EQ  ' if ok else 'DIFF',len(code),'next',rd(int(a,16)+len(code),1).hex(),leaf,' '.join(R))
print(bad,'bad')
