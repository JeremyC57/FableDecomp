"""dis.py ROW [own]: disassembly of retail (and own) side by side as diff"""
import sys,os,re,subprocess,difflib,struct
sys.argv[0]='x'; r=sys.argv[1]; L='SCRATCH/lanes/CD2/'; sys.path.insert(0,L+'x5')
os.environ['FABLE_EXE']=subprocess.run(['bash','-c','source %sht.sh >/dev/null 2>&1; echo $FABLE_EXE'%L],capture_output=True,text=True).stdout.strip()
import fn,capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
b=open(os.environ.get("OBJ",L+f"x24/obj/n/{r}.obj"),"rb").read()
NM=dict(l.rstrip('\n').split('\t')[:2] for l in open(L+'x24/decided.tsv')); 
t=open(L+f'x24/src/{r}.cpp',encoding='latin-1').read(); s=NM.get(r) or re.search(r'^// Leaf: *(\S+)',t,re.M)[1]
if '?A0x@@' in s or not fn.fn(os.environ.get("OBJ",L+f"x24/obj/n/{r}.obj"),s):
    m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=b[sp+18*ns:].split(b'\0'); k=s.split('?A0x')[0]
    s=[x.decode() for x in st if x.decode('latin1').startswith(k)][0]
d,R=fn.fn(os.environ.get("OBJ",L+f"x24/obj/n/{r}.obj"),s); e=fn.rd(int(r,16),len(d)+int(sys.argv[2]) if len(sys.argv)>2 else len(d)); rel={o:n for o,n,_ in R}
def D(x,own):
    o=[]
    for i in md.disasm(bytes(x),0):
        a=i.mnemonic+' '+i.op_str
        if i.mnemonic=='call' or i.mnemonic[0]=='j': a=re.sub(r'0x[0-9a-f]+$','T',a)
        a=re.sub(r'\[0x[0-9a-f]{6,8}\]','[M]',a)
        a=re.sub(r'0x1[23][0-9a-f]{5}\b','0',a)
        if own:
            for q in range(i.address,i.address+i.size):
                if q in rel: a=re.sub(r'\[0(x0)?\]','[M]',a)
        o.append(a)
    return o
A,B=D(e,0),D(d,1)
print(r,'retail',len(e),'own',len(d)); 
for l in difflib.unified_diff(A,B,'retail','own',lineterm='',n=3): print(l)
