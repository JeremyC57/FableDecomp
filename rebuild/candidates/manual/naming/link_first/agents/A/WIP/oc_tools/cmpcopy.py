import sys,struct
# compare one function's section in OBJ with Fable.exe at ADDR; relocated dwords: check only that rel32/abs places are reloc places
obj,sym,addr,exe=sys.argv[1],sys.argv[2],int(sys.argv[3],16),sys.argv[4]
d=open(obj,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; ps,ns=struct.unpack_from('<II',d,8); st=ps+18*ns
def nm(e):
    r=d[e:e+8]
    if r[:4]==b'\0\0\0\0':
        o=st+struct.unpack_from('<I',r,4)[0]; return d[o:d.index(b'\0',o)].decode()
    return r.rstrip(b'\0').decode()
names=[];i=0;t=None
while i<ns:
    e=ps+18*i; s=nm(e); v,sec=struct.unpack_from('<Ih',d,e+8); 
    names.append(s)
    if s==sym and sec>0:t=(sec,v)
    a=d[e+17]; names+= ['']*a; i+=1+a
print('found',t)
h=20+40*(t[0]-1); sz,raw,rel=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]
b=d[raw:raw+sz]; x=open(exe,'rb').read(); pe=struct.unpack_from('<I',x,0x3c)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
for j in range(k):
    vs,va,rs,rp=struct.unpack_from('<IIII',x,o+40*j+8)
    if va+0x400000<=addr<va+0x400000+vs: off=addr-0x400000-va+rp
r=x[off:off+sz]; m=bytearray(sz)
for j in range(nr):
    p,s,ty=struct.unpack_from('<IIH',d,rel+10*j)
    for q in range(4): m[p+q]=1
    if ty==20: print(hex(addr+p),'calls',hex((addr+p+4+struct.unpack_from('<i',r,p)[0])&0xffffffff),names[s][:90])
print('size',sz,'different bytes outside relocations',[hex(i) for i in range(sz) if not m[i] and b[i]!=r[i]][:9])
