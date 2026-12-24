# dis2.py ADDR LEN OBJ LEAFPART: retail beside the object's function
import os,sys,struct,subprocess
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
a=int(sys.argv[1],16); n=int(sys.argv[2]); d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; k=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
for i in range(k):
    vs,va,rs,rp=struct.unpack_from('<4I',d,o+40*i+8)
    if va<=a-0x400000<va+rs: R=d[rp+a-0x400000-va:][:n]
s,y=DC.read(sys.argv[3]); Q=[bytes(s[i]['raw']) for q,i in DC._key(s).items() if sys.argv[4] in str(q[2])][0]
def dis(b):
    open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/nv/d.bin','wb').write(b)
    return [l.split('\t')[-1].strip() for l in subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/nv/d.bin'],capture_output=True,text=True).stdout.splitlines() if ':\t' in l]
A,B=dis(R),dis(Q)
for i in range(max(len(A),len(B))): print('%-46s | %s'%(A[i] if i<len(A) else '',B[i] if i<len(B) else ''))
