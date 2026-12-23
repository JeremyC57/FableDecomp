#!/usr/bin/env python3
"""shift.py <pid> retail|build2 [show]: moves the recorded inputs that are still waiting so that the next one is due 20 frames from now"""
import os,sys
S=os.environ['S']; t=open(S+'/log/wframe.py').read().rstrip().rsplit('\n',1)[0]; t=t.replace("'rb',0)","'r+b',0)"); exec(t)
def w(a,v): m.seek(a); m.write(struct.pack('<i',v))
P=0x13b8388
if which!='retail': P=u(int(rows['0041674a'],16)+body(0x41674a,0x80).index(struct.pack('<I',P)))
im=u(P); a,b=u(im+0x4c),u(im+0x50); i=u(im+0x58); n=(b-a)//0x30; sf=u(u(G)+0x48); T=[u(a+0x30*k+12) for k in range(n)]
print('loading',rd(im+0x38,2).hex(),'packages',n,'next',i,'due',T[i:i+3],'server frame',sf,'world frame',u(F))
if len(sys.argv)<4:
    while i<n and T[i]<100+T[2]-T[2] : i+=1
    if len({*T[i:i+3]})==1 or T[i]==T[i+1]:
        c=T[i]
        while T[i]==c: i+=1
    w(im+0x58,i); print('goes on at package',i,'frame',T[i]); d=sf+20-T[i]
    for k in range(i,n): w(a+0x30*k+12,T[k]+d)
    print('shifted by',d)
