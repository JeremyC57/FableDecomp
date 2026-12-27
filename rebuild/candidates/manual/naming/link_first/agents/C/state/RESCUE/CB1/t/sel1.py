"""sel1.py OBJ SYMBOL...: COMDAT selection of the section that holds SYMBOL (1 strong, 2 pick-any)"""
import sys,struct
b=open(sys.argv[1],'rb').read(); ps,ns=struct.unpack('<II',b[8:16]); st=ps+18*ns; i=0; sel={}; sy={}
while i<ns:
    r=b[ps+18*i:ps+18*i+18]; n=b[st+struct.unpack('<I',r[4:8])[0]:].split(b'\0')[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0'); v,s,t,c,a=struct.unpack('<IhHBB',r[8:])
    if c==3 and a and s>0 and v==0 and s not in sel: sel[s]=b[ps+18*(i+1)+14]
    elif s>0: sy[n.decode()]=s
    i+=1+a
for x in sys.argv[2:]: print(sys.argv[1].split('/')[-1],x,sel.get(sy.get(x)))
