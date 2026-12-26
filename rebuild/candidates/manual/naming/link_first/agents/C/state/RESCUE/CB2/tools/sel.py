"""sel.py OBJ.. : name, size and COMDAT selection (1 strong, 2 pick-any, - no COMDAT) of every function an object defines."""
import sys,struct
for p in sys.argv[1:]:
    d=open(p,'rb').read(); ns,_,so,n=struct.unpack_from('<HIII',d,2); st=so+18*n; sel={}; F=[]; i=0
    def nm(b): return b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1')
    oh=struct.unpack_from('<H',d,16)[0]
    size={k+1:struct.unpack_from('<I',d,20+oh+40*k+16)[0] for k in range(ns)}
    while i<n:
        o=so+18*i; v,sec,ty,sc,aux=struct.unpack_from('<IhHBB',d,o+8); name=nm(d[o:o+8])
        if sc==3 and aux and v==0 and sec>0 and name.startswith('.'): sel[sec]=d[o+18+14]
        elif sec>0 and ty==0x20: F.append((name,sec))
        i+=1+aux
    print(p.split('/')[-1]); [print('  %-60s %5d sel %s'%(a[:110],size[s],sel.get(s) or '-')) for a,s in F]
