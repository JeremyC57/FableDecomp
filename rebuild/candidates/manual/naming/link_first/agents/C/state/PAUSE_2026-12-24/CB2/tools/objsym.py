"""objsym.py OBJ REGEX: matching .text COMDATs of an object: size and relocation targets"""
import sys,struct,re
d=open(sys.argv[1],'rb').read(); n,=struct.unpack_from('<H',d,2); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
def nm(o):
    if d[o:o+4]==b'\0\0\0\0':
        p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
    return d[o:o+8].rstrip(b'\0').decode('latin1')
S=[];i=0
while i<ns: S.append((i,nm(st+18*i),*struct.unpack_from('<IhHBB',d,st+18*i+8))); i+=1+S[-1][-1]
N={s[0]:s[1] for s in S}
for s in S:
    if s[5]==2 and s[3]>0 and re.search(sys.argv[2],s[1]):
        o=20+40*(s[3]-1); sz,rp,rr=struct.unpack_from('<III',d,o+16); nr,=struct.unpack_from('<H',d,o+32)
        print(s[1],sz,[N[struct.unpack_from('<II',d,rr+10*k)[1]] for k in range(nr)])
