"""eqretail.py OBJ ADDR SYMREGEX: raw COMDAT bytes against retail, relocation fields masked; prints each relocation target beside retail's target"""
import sys,struct,re,os
d=open(sys.argv[1],'rb').read(); n,=struct.unpack_from('<H',d,2); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns
def nm(o):
    if d[o:o+4]==b'\0\0\0\0':
        p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
    return d[o:o+8].rstrip(b'\0').decode('latin1')
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def rd(v,c):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r<va+max(vs,rs): return x[rp+r-va:rp+r-va+c]
land={l.split('\t')[1]:l.split('\t')[0] for l in open('rebuild/oracles/self_symbols.tsv') if l.count('\t')}
A=int(sys.argv[2],16); i=0
while i<ns:
    s=nm(st+18*i); v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
    if cl in (2,3) and sec>0 and s[:1]!='.' and re.search(sys.argv[3],s):
        h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32)
        b=bytearray(d[rp:rp+sz]); r=bytearray(rd(A,sz)); L=[]
        for j in range(nr):
            off,sy,t=struct.unpack_from('<IIH',d,rr+10*j); tgt=struct.unpack_from('<i',r,off)[0]
            tgt=A+off+4+tgt if t==0x14 else tgt&0xffffffff
            t_=nm(st+18*sy); L.append((hex(off),hex(tgt),land.get(t_,'-'),t_[:70])); b[off:off+4]=r[off:off+4]=b'\0'*4
        print(s[:110],sz,'EQ' if b==r else 'NEQ','next retail bytes',rd(A+sz,8).hex()); [print('  ',*q) for q in L]
    i+=1+aux
