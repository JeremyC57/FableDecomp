"""fwlines.py OBJ-END NAME [raw] : the FableWin.exe body of one function with its source line numbers and the names of its calls (raw: every instruction)"""
import sys,struct; sys.path[:0]=['/tmp/claude-0/s/912842151751/scratchpad/research/venv/lib/python3.13/site-packages']
import capstone
S='/tmp/claude-0/s/912842151751/scratchpad/'; p=S+'wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/srclines.py'; G={'__name__':'x'}; exec(compile(open(p).read(),p,'exec'),G)
D=S+'pdb/debug tlc/FableWin'; P=G['Pdb'](D+'.pdb'); d=open(D+'.exe','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; base=struct.unpack_from('<I',d,pe+52)[0]
X=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(a,m):
    a-=base
    for vs,va,rs,rp in X:
        if va<=a<va+max(vs,rs): return d[rp+a-va:rp+a-va+m]
N={}
for l in open(S+'wt_coord/ghidra_out/_fablewin_api.tsv',encoding='latin-1'): q=l.rstrip('\n').split('\t'); N[q[0]]=q[-1]
def th(a): b=rd(a,5); return a+5+struct.unpack('<i',b[1:])[0] if b and b[0]==0xe9 else a
for l in open(S+'wt_coord/ghidra_out/fablewin_obj_functions.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>5 and q[0].lower().endswith(sys.argv[1].lower()) and q[5]==sys.argv[2]:
        A=int(q[2],16); Z=int(q[3]); lines={}
        for m,x in P.modules().items():
            if m.endswith(sys.argv[1].lower()):
                for seg,off,size,f,ls in P.lines(x):
                    a=base+X[seg-1][1]+off
                    if a<=A<a+max(size,1): lines={a+y:z for y,z in ls}
        print(q[6] if len(q)>6 else q[5],hex(A),Z)
        for x in capstone.Cs(3,4).disasm(rd(A,Z),A):
            if x.address in lines: print('L%d'%(lines[x.address]&0xffffff))
            s=x.op_str
            if x.mnemonic=='call' and s.startswith('0x'): t=int(s,16); u=th(t); s=N.get('%08x'%u) or N.get('%08x'%t) or s
            if len(sys.argv)>3 or x.mnemonic=='call': print('   ',x.mnemonic,s[:170])
