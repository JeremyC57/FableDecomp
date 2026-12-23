"""rdis.py ADDR LEN ... : disassembles Fable.exe bytes to the screen only"""
import os,struct,sys,subprocess,tempfile
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
A=sys.argv[1:]
for a,k in zip(A[::2],A[1::2]):
    a=int(a,16); k=int(k)
    for i in range(n):
        vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8)
        if va+0x400000<=a<va+0x400000+max(vs,rs): b=d[rp+a-0x400000-va:rp+a-0x400000-va+k]
    f=tempfile.NamedTemporaryFile(dir=os.environ['L'],suffix='.bin'); f.write(b); f.flush()
    print('== %08x'%a); print('\n'.join(l.split('\t')[0].strip()+' '+l.split('\t')[2] for l in subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--adjust-vma=0x%x'%a,f.name],capture_output=True,text=True).stdout.splitlines() if l.count('\t')>=2))
