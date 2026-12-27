import sys,os,struct,subprocess,tempfile
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in sec:
        if va<=a-0x400000<va+max(vs,rs): return d[rp+a-0x400000-va:][:k]
for x in sys.argv[1:]:
    a,k=x.split(':'); a=int(a,16)
    if k[0]=='d': print('%08x:'%a,' '.join('%08x'%v for v in struct.unpack('<%dI'%int(k[1:]),rd(a,4*int(k[1:]))))); continue
    f=tempfile.mktemp(); open(f,'wb').write(rd(a,int(k))); print('== %08x'%a)
    print('\n'.join(l for l in subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--adjust-vma=0x%x'%a,f],capture_output=True,text=True).stdout.splitlines()[7:])); os.unlink(f)
