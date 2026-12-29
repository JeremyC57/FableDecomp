import sys,struct
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
_,vs,v,rs,p=struct.unpack_from('<8sIIII',d,o)
b=open(sys.argv[2],'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; N={};D={}; i=0
while i<n:
    q=b[ps+18*i:ps+18*i+8]; val,s,ty,c,x=struct.unpack_from('<IhHBB',b,ps+18*i+8)
    m=(b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0')).decode('latin1'); N[i]=m
    if s>0 and c in(2,3) and m[0] not in '.$': D[m]=s
    i+=1+x
for a in sys.argv[3:]:
    m,t=a.rsplit('=',1); s=D[m]; T=int(t,16); h=20+struct.unpack_from('<H',b,16)[0]+40*(s-1); sz,raw,rl,_,nr=struct.unpack_from('<IIIIH',b,h+16)
    w=bytearray(b[raw:raw+sz]); r=bytearray(d[p+T-0x400000-v:p+T-0x400000-v+sz]); R=[]
    for k in range(nr):
        va,sy,ty=struct.unpack_from('<IIH',b,rl+10*k); x=struct.unpack_from('<I',r,va)[0]; R.append((N[sy],hex((x+T+va+4)&0xffffffff if ty==20 else x))); w[va:va+4]=r[va:va+4]
    print(m,t,'EQUAL' if w==r else 'DIFFERENT',sz,R)
