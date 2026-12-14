import os,struct,subprocess,sys,tempfile
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]; sec=pe+24+opt
S=[]
for i in range(n):
    o=sec+40*i; vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8); S.append((va+0x400000,vs,ro,rs))
def rd(va,n):
    for a,vs,ro,rs in S:
        if a<=va<a+max(vs,rs): return d[ro+va-a:ro+va-a+n]
def dis(va,n):
    f=tempfile.NamedTemporaryFile(suffix='.bin',delete=False); f.write(rd(va,n)); f.close()
    out=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--adjust-vma=%#x'%va,f.name],capture_output=True,text=True).stdout
    os.unlink(f.name); return '\n'.join(out.split('\n')[7:])
if __name__=='__main__':
    if sys.argv[1]=='vt': print([hex(x) for x in struct.unpack('<%dI'%int(sys.argv[3]),rd(int(sys.argv[2],16),4*int(sys.argv[3])))])
    else: print(dis(int(sys.argv[1],16),int(sys.argv[2],0)))
