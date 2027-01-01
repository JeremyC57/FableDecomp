"""anysec.py OBJ ADDR.. : is there a code section in OBJ (static functions too) equal to Fable.exe at ADDR, relocated fields masked; prints its size, the symbols in it and wrong call targets where the symbol is known by name only"""
import os,sys,struct
src=open(os.environ['S']+'/keep/ED6/survey.py').read(); a0=sys.argv[1:]; sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')])
b=open(a0[0],'rb').read(); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; nm=collections.defaultdict(list); i=0
while i<ns:
    o=so+18*i; n=b[o:o+8].rstrip(b'\0').decode('latin1') if b[o:o+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,o+4)[0]:].split(b'\0',1)[0].decode('latin1')
    s=struct.unpack_from('<h',b,o+12)[0]; nm[s].append(n) if s>0 and not n.startswith('.') else None; i+=1+b[o+17]
for a in a0[1:]:
    hit=0
    for s in range(struct.unpack_from('<H',b,2)[0]):
        h=20+40*s; sz,ra,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
        if not struct.unpack_from('<I',b,h+36)[0]&0x20 or sz<5: continue
        d=bytearray(b[ra:ra+sz]); x=bytearray(rd(int(a,16),sz))
        for k in range(nr):
            q=struct.unpack_from('<I',b,rp+10*k)[0]
            for z in range(4): d[q+z]=x[q+z]=0
        if d==x: hit=1; print(a,'EQUAL',sz,'bytes',nm[s+1][:3])
    if not hit: print(a,'no equal section')
