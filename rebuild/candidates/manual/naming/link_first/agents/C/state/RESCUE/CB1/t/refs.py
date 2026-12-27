"""refs.py ADDR...: every absolute pointer and every call/jump rel32 (E8 E9 0F8x) to the address in Fable.exe"""
import os,sys,re,struct
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack('<I',b[60:64])[0]; n=struct.unpack('<H',b[pe+6:pe+8])[0]; o=pe+24+struct.unpack('<H',b[pe+20:pe+22])[0]
for T in [int(x,16) for x in sys.argv[1:]]:
    print('==',hex(T))
    for i in range(n):
        q=b[o+40*i:o+40*i+40]; nm=q[:8].rstrip(b'\0').decode(); vs,va,rs,ra=struct.unpack('<4I',q[8:24]); d=b[ra:ra+rs]; va+=0x400000; p=struct.pack('<I',T); j=d.find(p)
        while j>=0: print('pointer',nm,hex(va+j)); j=d.find(p,j+1)
        if nm=='.text':
            for m in re.finditer(rb'(?=[\xe8\xe9]|\x0f[\x80-\x8f])',d):
                k=m.start(); e=1 if d[k] in(0xe8,0xe9) else 2
                if k+e+4<=len(d) and va+k+e+4+struct.unpack('<i',d[k+e:k+e+4])[0]==T: print('call/jump',hex(va+k))
