"""dbg.py [-e] REGEX [MAX] : code of the functions of FableWin.exe (-e: ego_r.exe) whose name matches, with the names of the call targets; whole functions, calls only with -c"""
import sys,re,os,struct
A=sys.argv[1:]; E='-e' in A; C='-c' in A; A=[a for a in A if a[0]!='-']; sys.argv=['x']*3; sys.path[:0]=[os.environ['S']+'/oc/pyemu']
from capstone import *
W=os.environ['W'].rstrip('/')+'/'; d=open(os.environ['S']+'/pdb/debug tlc/'+('ego_r.exe' if E else 'FableWin.exe'),'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; B=struct.unpack_from('<I',d,pe+52)[0]
SE=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(ns)]
def rd(a,n):
    for _,vs,v,rs,p in SE:
        if B+v<=a<B+v+rs: return d[p+a-B-v:p+a-B-v+n]
    return b''
FN={}; L=[]
for l in open(W+'ghidra_out/%s_obj_functions.tsv'%('egor' if E else 'fablewin'),errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>6 and re.fullmatch('[0-9a-f]+',p[2]): FN[int(p[2],16)]=p[6]; L.append((int(p[2],16),int(p[3]),p[6],re.split(r'[\\/]',p[0])[-1]))
def tgt(t):
    if t in FN: return FN[t]
    b=rd(t,5)
    if b[:1]==b'\xe9': t=t+5+struct.unpack_from('<i',b,1)[0]
    return FN.get(t,hex(t))
md=Cs(CS_ARCH_X86,CS_MODE_32); mx=int(A[1]) if len(A)>1 else 8
for a,n,q,ob in [x for x in L if re.search(A[0],x[2])][:mx]:
    print('##',hex(a),n,ob,q[:200])
    for k in md.disasm(rd(a,n),a):
        c=k.mnemonic in('call','jmp') and k.op_str.startswith('0x')
        if c: print('  ',k.mnemonic,tgt(int(k.op_str,16))[:150])
        elif not C: print('  ',k.mnemonic,k.op_str)
