"""bindchk.py OBJDIR SUFFIX LEAFTSV ROWS... : (W = worktree) every function a row calls, in its leaf section and its own unwind block, by name and retail address; prints the calls whose name is not the self of the row at that address.
LEAFTSV: address, self now (last column) of the kit's rows; the others come from rebuild/oracles/self_symbols.tsv and the // Leaf: lines of the tree"""
import os,sys,struct,re,glob
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; SE=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in SE:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
SS={}
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.match('[0-9a-f]{8}$',q[0]): SS[int(q[0],16)]=q[1]
src={}
for f in glob.glob('rebuild/src/compiled/00/*/*.cpp'):
    if re.search('_[0-9a-f]{8}\.cpp$',f): src[int(f[-12:-4],16)]=f
def me(a):
    if a in N: return N[a]
    if a in src:
        m=re.search(r'^// Leaf: (\?\S+)',open(src[a],errors='replace').read(),re.M)
        if m: return m[1]
    return SS.get(a)
N={}
for l in open(sys.argv[3]):
    q=l.rstrip('\n').split('\t'); N[int(q[0],16)]=q[-1]
seen=set()
for r in sys.argv[4:]:
    p='%s/%s%s'%(sys.argv[1],r,sys.argv[2]); s,y=coff(p); a=int(r,16); leaf=N.get(a) or me(a); v=[x for x in y.values() if x['name']==leaf and x['sec']>0]
    if not v: print(r,'no leaf',leaf); continue
    k=v[0]['sec']-1; b=rd(a,70000)
    for ra,i,t in s[k]['rel']:
        nm=y[i]['name'].replace('??_E','??_G',1)
        w=(struct.unpack('<I',b[ra:ra+4])[0]+(a+ra+4 if t==20 else 0))&0xffffffff
        if not(0x401000<=w<0x1230000) or nm.startswith(('__ehhandler','$','__except','.','??_C')): continue
        g=me(w)
        if g!=nm and (nm,w) not in seen: seen.add((nm,w)); print(r,'calls %08x'%w,nm,'| self:',g)
