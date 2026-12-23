"""rdis.py ADDR.. : retail body up to ret / tail jump"""
import struct,subprocess,sys
d=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(va,l):
    r=va-0x400000
    for vs,v,rs,p in S:
        if v<=r<v+rs: return d[p+r-v:p+r-v+l]
for a in sys.argv[1:]:
    a=int(a,16); l=400; t='SCRATCH/x.bin'; open(t,'wb').write(rd(a,l)); print('== %08x'%a)
    for x in subprocess.run(['objdump','-D','-b','binary','-mi386','--adjust-vma=0x%x'%a,t],capture_output=True,text=True).stdout.split('\n'):
        if '\t' in x:
            q=x.split('\t'); print(q[0].strip(),q[-1])
            if q[-1].startswith('ret') or (q[-1].startswith('jmp') and not a<=int(q[-1].split()[1],16)<a+l): break
