"""dbgdis.py NAME_PART MODULE_PART [EXE PDB]: a function of the debug build with the names of what it calls (public symbols of the PDB)"""
import sys,struct,bisect; S='@SCRATCH@'; sys.path.insert(0,S+'/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb'); import msf
from capstone import *
D=S+'/pdb/debug tlc/'; X=sys.argv[3] if len(sys.argv)>3 else 'FableWin.exe'; P=sys.argv[4] if len(sys.argv)>4 else 'FableWin.pdb'
e=open(D+X,'rb').read(); pe=struct.unpack_from('<I',e,60)[0]; k=struct.unpack_from('<H',e,pe+6)[0]; base=struct.unpack_from('<I',e,pe+52)[0]; h=pe+24+struct.unpack_from('<H',e,pe+20)[0]; sec=[struct.unpack_from('<IIII',e,h+40*j+8) for j in range(k)]
ns,out,read=msf.streams(D+P); d=read(3); rec=struct.unpack_from('<H',d,20)[0]; R=read(rec); N={}; p=0
while p+4<=len(R):
    l,t=struct.unpack_from('<HH',R,p)
    if t in(0x110e,0x1009):
        o,s=struct.unpack_from('<IH',R,p+8); n=R[p+14:R.index(b'\0',p+14)] if t==0x110e else R[p+15:p+15+R[p+14]]
        if 0<s<=k: N.setdefault(base+sec[s-1][1]+o,n.decode('latin1'))
    p+=l+2
def rd(a,n):
    for vs,v,rs,r in sec:
        if v<=a-base<v+max(vs,rs): return e[r+a-base-v:][:n]
    return b''
def nm(a):
    for _ in range(3):
        if a in N: return N[a]
        c=rd(a,5)
        if c[:1]==b'\xe9': a=(a+5+struct.unpack_from('<i',c,1)[0])&0xffffffff
        else: break
    return N.get(a,'?%x'%a)
import subprocess,re
if len(sys.argv)>1 and sys.argv[1][0]=="=":
    nn=sys.argv[1][1:]; A=[a for a,n in N.items() if n==nn]; a=A[0]; n=int(sys.argv[2])
else:
    q=subprocess.run(['python3',S+'/lanes/CB3/research/tools/pdbfun.py',D+P,sys.argv[2],sys.argv[1]],capture_output=True,text=True).stdout; m=re.search(r'^FUNC .* len (\d+) off (\w+) seg (\d+)',q,re.M); n,o,s=int(m[1]),int(m[2],16),int(m[3]); a=base+sec[s-1][1]+o
for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(rd(a,n),a):
    t=i.op_str; x=''
    if i.mnemonic in('call','jmp') and re.fullmatch('0x[0-9a-f]+',t): x=nm(int(t,16)) if i.mnemonic=='call' else ''
    else:
        for y in re.findall('0x[0-9a-f]{7,8}',t):
            y=int(y,16)
            if y in N: x=N[y]
            else:
                z=rd(y,40).split(b'\0')[0]; x=repr(z.decode('latin1')) if len(z)>2 and all(32<=c<127 for c in z) else x
    print('+%03x %s %s%s'%(i.address-a,i.mnemonic,t,'   ; '+x if x else ''))
