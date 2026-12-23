# rdiff.py OBJ ADDR SYMSUB : unified disassembly diff of retail bytes at ADDR and the object's function whose name contains SYMSUB (addresses masked)
import sys,os,struct,subprocess,re,difflib,tempfile
exec(open('LANEROOT/p9_b7/tools/objdiff.py').read().split('(a,ua)')[0])
o,a,s=sys.argv[1:4]; F,_=rd(o); n=[x for x in F if s in x][0]; sel,b,rl=F[n]
e=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',e,0x3c)[0]; ns=struct.unpack_from('<H',e,pe+6)[0]; oh=struct.unpack_from('<H',e,pe+20)[0]; va=int(a,16)-0x400000; r=b''
for i in range(ns):
    vs,v,rs,rp=struct.unpack_from('<IIII',e,pe+24+oh+40*i+8)
    if v<=va<v+max(vs,rs): r=e[rp+va-v:rp+va-v+len(b)+24]
def dis(b,rl):
    t=tempfile.mktemp(dir='SCRATCH'); open(t,'wb').write(b); q=subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--no-show-raw-insn',t],capture_output=True,text=True).stdout; os.remove(t); L=[]
    for l in q.split('\n'):
        m=re.match(r'\s+([0-9a-f]+):\s+(.*)',l)
        if m: L.append((int(m[1],16),m[2].strip()))
    return L
def norm(L): return [re.sub(r'\s+',' ',re.sub(r'(call|j\w+) +0x[0-9a-f]+',r'\1 X',re.sub(r'0x(1[0-9a-f]{6}|[4-9a-f][0-9a-f]{5})\b','ADDR',re.sub(r'(ds:|push |,)0x0\b',r'\1ADDR',t)))) for _,t in L]
R=dis(r,0); B=dis(b,0); k=len(B); R=[x for x in R if x[0]<len(b)+0]; print(n[:100],'size',len(b))
D=list(difflib.unified_diff(norm(R),norm(B),'retail','built',lineterm='',n=int(sys.argv[4]) if len(sys.argv)>4 else 2)); print('\n'.join(D[:140]))
