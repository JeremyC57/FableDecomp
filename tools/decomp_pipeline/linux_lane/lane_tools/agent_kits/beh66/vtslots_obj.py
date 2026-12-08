# vtslots_obj.py <obj> <vftable symbol> [retail vftable hex] : the slot symbols of a vftable COMDAT in a COFF object (DIR32 relocations by offset),
# each mapped to its retail address via self_symbols.tsv / reloc_bindings.tsv, side by side with the retail slot values.
import sys,struct,os
o,vs=sys.argv[1:3]; rv=int(sys.argv[3],16) if len(sys.argv)>3 else None
d=open(o,'rb').read(); nsec=struct.unpack('<H',d[2:4])[0]; symp,nsym=struct.unpack('<II',d[8:16]); opt=struct.unpack('<H',d[16:18])[0]
strt=symp+18*nsym
def nm(e):
    return d[e:e+8].split(b'\0')[0].decode() if d[e:e+4]!=b'\0\0\0\0' else d[strt+struct.unpack('<I',d[e+4:e+8])[0]:].split(b'\0')[0].decode()
syms=[];i=0
while i<nsym:
    e=symp+18*i; syms.append((nm(e),struct.unpack('<i',d[e+8:e+12])[0],struct.unpack('<h',d[e+12:e+14])[0])); aux=d[e+17]
    syms+= [None]*aux; i+=1+aux
sec=[s for s in syms if s and s[0]==vs][0][2]
sh=20+opt+40*(sec-1); rel,nrel=struct.unpack('<I',d[sh+24:sh+28])[0],struct.unpack('<H',d[sh+32:sh+34])[0]
W=os.environ['W']; m={}
for f in ('rebuild/oracles/self_symbols.tsv','rebuild/oracles/reloc_bindings.tsv'):
    for l in open(os.path.join(W,f)):
        q=l.rstrip('\n').split('\t')
        if f.endswith('self_symbols.tsv'): m.setdefault(q[1],q[0])
        else: m.setdefault(q[0],q[1])
rs=sorted((struct.unpack('<I',d[rel+10*k:rel+10*k+4])[0],struct.unpack('<I',d[rel+10*k+4:rel+10*k+8])[0]) for k in range(nrel))
ret=None
if rv:
    import subprocess
    E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack('<I',E[0x3c:0x40])[0]; ns=struct.unpack('<H',E[pe+6:pe+8])[0]; so=pe+24+struct.unpack('<H',E[pe+20:pe+22])[0]
    for k in range(ns):
        s=E[so+40*k:so+40*k+40]; v=struct.unpack('<I',s[12:16])[0]+0x400000; raw=struct.unpack('<I',s[20:24])[0]; sz=struct.unpack('<I',s[16:20])[0]
        if v<=rv<v+sz: ret=struct.unpack('<%dI'%len(rs),E[raw+rv-v:raw+rv-v+4*len(rs)])
bad=0
for k,(off,si) in enumerate(rs):
    s=syms[si][0]; a=m.get(s,'?'); r='%08x'%ret[k] if ret else '-'
    ok='OK' if a==r else 'DIFF'; bad+=ok!='OK'
    print(off//4, ok, r, a, s[:110])
print('slots',len(rs),'diff',bad)
