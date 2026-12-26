import os,struct,re
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
for i in range(n):
    nm=d[o+40*i:o+40*i+8]; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8)
    if nm.startswith(b'.text'): T=d[rp:rp+rs]; B=0x400000+va; break
def show(a,l=11): i=a-B; print(hex(a),'mod16',a%16,'before',T[i-3:i].hex(),'bytes',T[i:i+l].hex())
for tgt in (0x4dd42f,0x4dd2b1):
    for m in re.finditer(b'\xe9',T):
        i=m.start()
        if i+5<=len(T) and B+i+5+struct.unpack_from('<i',T,i+1)[0]==tgt: print('jmp to',hex(tgt)); show(B+i)
for m in re.finditer(re.escape(b'\xc7\x01'+struct.pack('<I',0x1230ba0)+b'\xe9'),T):
    i=m.start(); print('mov [ecx],1230ba0; jmp ->',hex(B+i+11+struct.unpack_from('<i',T,i+7)[0])); show(B+i)
