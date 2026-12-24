# atx.py LIST: exit procedure -> object, initializer that registers it (push imm32), its row file, statics in it
import os,struct,sys,glob,re,subprocess
L=os.environ['L'];H=L+'/headtree';d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def va(f):
    for vs,v,rs,rp in S:
        if rp<=f<rp+rs: return f-rp+v+0x400000
F={re.search('_([0-9a-f]{8}).cpp',f)[1]:f for f in subprocess.check_output(['git','-C',H,'ls-files','rebuild/src/compiled'],text=True).split() if re.search('_([0-9a-f]{8}).cpp',f)}
A=sorted(int(a,16) for a in F)
import bisect
for a in open(sys.argv[1]).read().split():
    p=b'\x68'+struct.pack('<I',int(a,16)); i=-1; R=[]
    while (i:=d.find(p,i+1))>=0: R.append(va(i))
    for r in R:
        s=A[bisect.bisect_right(A,r)-1]; f=F['%08x'%s]; t=open(H+'/'+f,errors='replace').read()
        print(a,'push at %08x row %08x'%(r,s),f.split('/')[-1],'|',' ; '.join(x.strip()[:150] for x in t.split('\n') if x and not x.startswith(('//','#','class','struct','typedef'))and re.search(r'\w+\s*(\(|=|;)',x))[:260])
    if not R: print(a,'no push')
