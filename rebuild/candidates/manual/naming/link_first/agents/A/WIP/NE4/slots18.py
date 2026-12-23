"""slots18.py TABLE[:N] ... : the slots of class tables with the landed names (Leaf lines)"""
import os,struct,re,glob,sys
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
leaf={}
for f in glob.glob('rebuild/src/compiled/00/*/*.cpp'):
    if f.split('/')[4][0] not in 'cb9': continue
    m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); leaf[f[-12:-4]]=m[1] if m else '-'
bind={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.split('\t')
    if q[0].startswith('??_7'): bind.setdefault(q[1],set()).add(q[0])
for t in sys.argv[1:]:
    t,_,k=t.partition(':'); v=struct.unpack('<%dI'%int(k or 18),rd(int(t,16),4*int(k or 18))); print(t,sorted(bind.get(t,[])))
    for i,x in enumerate(v): print('  %2d %08x %s'%(i,x,leaf.get('%08x'%x,'')[:150]))
