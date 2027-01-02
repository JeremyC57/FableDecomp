"""calls.py ADDR SIZE : the calls of a function of FableWin.exe (debug, nothing inlined) with the source line of each, in order"""
import sys,os,struct; S=os.environ['S']; sys.path[:0]=[S+'/oc']; import srclines as Q
from capstone import *
pdb=S+'/pdb/debug tlc/FableWin.pdb'; exe=S+'/pdb/debug tlc/FableWin.exe'; A=int(sys.argv[1],16); n=int(sys.argv[2])
N={}
for l in open(os.environ['W'].rstrip('/')+'/ghidra_out/fablewin_obj_functions.tsv',encoding='latin1'):
    q=l.rstrip('\r\n').split('\t')
    if len(q)>6 and q[1].isdigit(): N[int(q[2],16)]=(q[5],q[6],q[0])
d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; k=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; base=struct.unpack_from('<I',d,pe+52)[0]
sec=[struct.unpack_from('<4I',d,o+40*i+8) for i in range(k)]
def at(v,c):
    for vs,va,rs,ro in sec:
        if va<=v-base<va+max(vs,rs): return d[ro+v-base-va:ro+v-base-va+c]
    return b''
P=Q.Pdb(pdb); seg=Q.segments(exe); m=P.modules(); ob=N[A][2].lower(); L=[]
for s,off,cb,fn,ln in P.lines(m[ob]):
    b=seg[s-1]+off
    if b==A: L+=[(A+o,l) for o,l in ln]
L.sort(); md=Cs(CS_ARCH_X86,CS_MODE_32); cur=None; i=0
for x in md.disasm(at(A,n),A):
    while i<len(L) and L[i][0]<=x.address: cur=L[i][1]; i+=1
    if x.mnemonic=='call':
        t=x.op_str
        if t.startswith('0x'):
            v=int(t,16); b=at(v,5)
            if v not in N and b[:1]==b'\xe9': v=v+5+struct.unpack('<i',b[1:])[0]
            t=N.get(v,('%08x ?'%v,))[0]
        print(cur,'%08x'%x.address,t)
