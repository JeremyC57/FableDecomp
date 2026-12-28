import sys,struct,os
sys.path[:0]=[]
d=open(sys.argv[1],'rb').read(); n=struct.unpack_from('<H',d,2)[0]; ps,ns=struct.unpack_from('<II',d,8); st=ps+ns*18
def nm(o):
    if d[o:o+4]==b'\0\0\0\0':
        q=st+struct.unpack_from('<I',d,o+4)[0]; return d[q:d.index(b'\0',q)].decode()
    return d[o:o+8].rstrip(b'\0').decode()
i=0; syms=[]
while i<ns:
    o=ps+i*18; v,s,t,c,a=struct.unpack_from('<IhHBB',d,o+8); syms.append((nm(o),v,s)); i+=1+a
e=open(sys.argv[2],'rb').read(); pe=struct.unpack_from('<I',e,0x3c)[0]; so=pe+24+struct.unpack_from('<H',e,pe+20)[0]
t=struct.unpack_from('<8sIIII',e,so); txt=e[t[4]:t[4]+t[3]]; va=0x400000+t[2]
import re
for nme,v,s in syms:
    if s>0 and os.environ['KEY'] in nme:
        h=20+(s-1)*40; sz,rp=struct.unpack_from('<II',d,h+16); rl=struct.unpack_from('<I',d,h+24)[0]; nr=struct.unpack_from('<H',d,h+32)[0]
        b=bytearray(d[rp:rp+sz]); m=set()
        for k in range(nr):
            r=struct.unpack_from('<I',d,rl+k*10)[0]; m|=set(range(r,r+4))
        pat=b''.join(b'.' if j in m else re.escape(bytes([b[j]])) for j in range(sz))
        print(nme,sz,b.hex(),'relocs',nr,[hex(va+x.start()) for x in re.finditer(pat,txt,re.S)][:6])
