"""lists.py : every PKCTRList<T> table (slots 0-3 purecall) of Fable.exe: table, deleting destructor, destructor it calls, item types in the landed names of slots 5..15 and of the table"""
import os,struct,re,glob
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S={d[o+40*i:o+40*i+8].rstrip(b'\0').decode():struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)}
def rd(a,k):
    for vs,va,rs,rp in S.values():
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
leaf={}
for f in glob.glob('rebuild/src/compiled/00/c[0-9a-f]/*.cpp'):
    m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); leaf[f[-12:-4]]=m[1] if m else '-'
bind={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t')
    if q[0].startswith('??_7'): bind.setdefault(q[1],set()).add(q[0])
vs,va,rs,rp=S['.rdata']; D=d[rp:rp+rs]; b=va+0x400000; pc=struct.unpack('<I',rd(0x12b1bc0,4))[0]; pat=struct.pack('<I',pc)*4; i=D.find(pat); out=[]
while i>=0:
    if i%4==0 and D[i+16:i+20]!=pat[:4] and D[i-4:i]!=pat[:4]:
        v=struct.unpack_from('<16I',D,i); g=v[4]; q=rd(g,8) or b''
        t=g+8+struct.unpack('<i',q[4:8])[0] if q[3:4]==b'\xe8' else 0
        if all(0x401000<=x<0x1230000 for x in v[4:16]):
            T=sorted({m[1] for x in v[5:16] for m in [re.search(r'PKCTRList@([^@]+@@)',leaf.get('%08x'%x,''))] if m}); at='%08x'%(b+i)
            out.append(at); print(at,'G %08x %s'%(g,leaf.get('%08x'%g,'no row')[:46]),'| D',('%08x %s'%(t,leaf.get('%08x'%t,'no row')[:60]) if t else q.hex()),'|',T,'|',sorted(bind.get(at,[])))
    i=D.find(pat,i+4)
print(len(out))
