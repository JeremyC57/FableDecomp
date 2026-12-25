"""fnsz.py PART OBJ...: size and bytes (32) of each function whose symbol contains PART"""
import sys,struct
def fn(p,part):
    d=open(p,'rb').read(); n=struct.unpack('<H',d[2:4])[0]; ps,ns=struct.unpack('<II',d[8:16]); st=d[ps+18*ns:]; i=0; out=[]
    while i<ns:
        e=d[ps+18*i:ps+18*i+18]; nm=e[:8]; nm=st[struct.unpack('<I',nm[4:])[0]:].split(b'\0')[0] if nm[:4]==b'\0'*4 else nm.rstrip(b'\0'); v,s,t,c,a=struct.unpack('<IhHBB',e[8:])
        if part in nm.decode() and s>0 and c==2:
            h=d[20+40*(s-1):20+40*s]; sz,ro=struct.unpack('<II',h[16:24]); out.append((nm.decode(),sz,d[ro:ro+min(sz,40)].hex()))
        i+=1+a
    return out
if __name__=='__main__':
    for p in sys.argv[2:]:
        for x in fn(p,sys.argv[1]): print(p.rsplit('/',1)[1],x[1],x[2],x[0][:90])
