# slots.py ADDR... : every place in Fable.exe data that holds ADDR, with the class table (start by RTTI locator) and slot
from lib import *
def rtti(t):
    c=dw(t-4)
    if not c or not rd(c,20): return None
    td=dw(c+12); v=rd(td+8,200) if td else None
    if not v or not v.startswith(b'.?A'): return None
    return v.split(b'\0')[0].decode(),dw(c+4)
def places(a):
    b=struct.pack('<I',int(a,16)); d=exe()['d']; i=d.find(b); o=[]
    while i>=0:
        for vs,v,rs,ro in exe()['s']:
            if ro<=i<ro+rs:
                va=0x400000+v+i-ro
                if va>=0x122d000 and va%4==0:
                    t=va
                    for k in range(200):
                        r=rtti(t)
                        if r: o.append((r[0],r[1],'%08x'%t,(va-t)//4)); break
                        t-=4
                    else: o.append(('?',0,'%08x'%va,0))
        i=d.find(b,i+1)
    return o
if __name__=='__main__':
    for a in sys.argv[1:]: print(a,places(a))
