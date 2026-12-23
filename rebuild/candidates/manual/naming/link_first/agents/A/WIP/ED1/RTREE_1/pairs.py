"""pairs.py : for each tree of rows.tsv: the _M_erase callee read in Fable.exe and its landed name, the two bodies, and the landed neighbours before each"""
import os,re,glob,struct,bisect,collections
K=os.environ['KEEP']+'/RTREE_1/'; d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
src={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp') if re.search('_[0-9a-f]{8}.cpp$',f)}; SS={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if q[1]: SS[q[0]]=q[1]
def nm(a):
    if a in SS: return SS[a]
    m=re.search(r'// Leaf: (\S+)',open(src[a],errors='replace').read()) if a in src else None; return m[1] if m else '?'
R=[l.rstrip('\n').split('\t') for l in open(K+'rows.tsv')]; new={r[0]:r[2] for r in R}; ks=sorted(src); G=collections.OrderedDict()
key=lambda s: re.sub(r'^\S*?\?\$(_Rb_tree|map|set)@','',s)
for r in R:
    a=r[0]; b=rd(int(a,16),66); c=[]
    for i in range(len(b)-5):
        if b[i]==0xe8:
            t=(struct.unpack_from('<i',b,i+1)[0]+int(a,16)+i+5)&0xffffffff
            if '%08x'%t in src or t==0xbfea14: c.append('%08x'%t)
    e=c[0]; G.setdefault(e,[]).append(a)
for e,v in G.items():
    v.sort(); en=nm(e); tree=re.match(r'\?_M_erase@(\?\$_Rb_tree@.*?@@std@@)[A-Z]{3}X',en)
    print('##',e,en[:150]); 
    for a in v:
        i=bisect.bisect_left(ks,a); same = tree is not None and new[a]=='??1'+tree[1]+'QAE@XZ'
        print('  ',a,new[a][3:11],'tree type = callee' if same else '', '| before:',ks[i-1],nm(ks[i-1])[:90],'| after:',ks[i+1],nm(ks[i+1])[:60])
print(len(G),'trees',sum(len(v)==2 for v in G.values()),'pairs')

# exact comparison: lower body = ~tree of the callee's own type; higher body: the landed constructor directly before it has the same type
print('---- exact')
good=[]
for e,v in G.items():
    en=nm(e); m=re.match(r'\?_M_erase@(.*?)@@(?:AAE|QAE|IAE)X',en); lo,hi=v; p=nm(ks[bisect.bisect_left(ks,hi)-1])
    a = bool(m) and new[lo][3:].startswith(m[1]+'@@'); b = p.startswith('??0') and p[3:].split('@@QAE@')[0]==new[hi][3:].split('@@QAE@')[0]
    print(e,lo,hi,'callee' if a else 'CALLEE '+en[:60],'ctor' if b else 'CTOR '+p[:70],'| new hi '+new[hi][3:60])
    if a and b: good.append(e)
print(len(good),'trees with both')

