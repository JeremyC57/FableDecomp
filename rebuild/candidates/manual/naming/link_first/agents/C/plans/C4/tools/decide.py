#!/usr/bin/env python3
"""decide.py: which name stands at each home; writes tmp/decide.tsv (i home dir X N P why).
Order: a name in a PDB name set; else a real form (every type in it is a type of the PDBs or of STLport, STLport containers and algorithms with their full
template arguments, no address or placeholder word); else the landed name. With two of the same standing the landed name wins.
  decide.py --test : the deliberate mistakes"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
from decor import parse
os.chdir(W); sys.path.insert(0,W+'/tools/decomp_pipeline'); import naming_status as NS
STRIP=re.compile(r'(_?Retail|_?Methods|_Begin|_Finish|_?Native(View)?|_Model|_Local|_Layout|_UpdateUVs|_OnPostRelocation|(?<=Map)(Link|Unlink)|_[0-9a-f]{8}|_T_[0-9a-f]{8})+$')
def ident(s):
    """(class word, function word) with stand-in endings, namespaces and the spelling of destructors taken away"""
    m=re.match(r'\?\?(_[GE]|[01])(?:\?\$)?(\w+?)@',s)
    if m: return STRIP.sub('',m[2]),{'_G':'sdd','_E':'sdd','1':'dtor','0':'ctor'}[m[1]]
    m=re.match(r'\?(?:\?\$)?(\w+)@(?:\?\$)?(\w*)@',s)
    if not m: return '',s
    f,c=m[1],m[2]
    if re.match(r'(scalar|vec(tor)?)?_?deleting_?destructor$',f,re.I): f='sdd'
    elif f.lower() in('dtor','destruct','destructor'): f='dtor'
    g=re.match(r'(\w+?)_?(composite)?_?(scalar_?deleting_?destructor|deleting_?destructor|scalardtor|dtor|destructor|ctor|constructor)(_[0-9a-f]{8})?$',f,re.I)
    if g and '@@Y' in s: c,f=g[1],'ctor' if g[3][0].lower()=='c' else 'sdd' if 'eleting' in g[3].lower() or g[3][0]=='s' else 'dtor'
    elif '@@Y' in s:
        g=re.match(r'(\w+?)_(\w+)$',f)
        if g and re.match(r'C[A-Z0-9]|S[A-Z]|N[A-Z]',g[1]): c,f=g[1],g[2]
    return STRIP.sub('',c),STRIP.sub('',f)
_K=None
DEM=json.load(open(T+'/tmp/dem.json'))
STD=set('pair less greater vector list map multimap set multiset deque _Rb_tree _Rb_tree_node _Rb_tree_node_base _Rb_tree_iterator _Rb_tree_base _Rb_tree_base_iterator _List_base _List_node _List_node_base _List_iterator _List_iterator_base _Vector_base _Select1st _Identity _Nonconst_traits _Const_traits allocator __true_type __false_type random_access_iterator_tag bidirectional_iterator_tag forward_iterator_tag input_iterator_tag output_iterator_tag _STLP_alloc_proxy _Rep_type unary_function binary_function'.split())
QT=json.load(open(T+'/tmp/types.json')) if os.path.exists(T+'/tmp/types.json') else {}
KEYS=json.load(open(T+'/tmp/keys.json')) if os.path.exists(T+'/tmp/keys.json') else {}
def wrongkey(s):
    """types whose class / struct letter contradicts every PDB"""
    u=DEM.get(s) or demangle([s]).get(s,'') or ''; r=[]
    for k,q in re.findall(r'\b(class|struct) ((?:\w+::)*\w+)',u)+re.findall(r'\b(class|struct) (\w+(?:<[^<>]*>)?(?:::\w+(?:<[^<>]*>)?)+)',u):
        q=re.sub(r'<[^<>]*>','',q)
        if not q.startswith('std::') and KEYS.get(q,k)!=k: r.append(q)
    return r
def standing(s,pdb):
    """4 in a PDB; 3 real form: an STLport instance with all its template arguments, or a constructor / destructor / operator= of a PDB class, every type known
    to the PDBs in its full scope; 2 the class and every type known in their scope, the member's own name in no PDB; 1 a type or scope no PDB knows; 0 stand-in"""
    if pdb.get(s): return 4
    if NS.STANDIN.search(s) or not s.startswith('?'): return 0
    if wrongkey(s): return 1
    p=parse(s); u=DEM.get(s) or demangle([s]).get(s,'')
    if not p or not u: return 1
    std='@std@@' in p['q']
    ty=[q for q in re.findall(r'\b(?:class|struct|union|enum) ((?:\w+::)*\w+)',u)]
    m=re.search(r'__(?:thiscall|fastcall|stdcall|cdecl) (?:operator )?((?:[\w]+::)+)',re.sub(r'<.*?>(?=::)','',u))
    if m: ty.append(m[1][:-2])
    for q in ty:
        if q.startswith('std::') and q.split('::')[1] in STD or q=='std' or q in QT: continue
        return 1
    from decor import piece
    for m in re.finditer(r'\?\$(vector|list|_List_base|_Vector_base|deque|set|multiset|map|multimap|_Rb_tree)@',s):
        try: e=piece(s,m.start())
        except Exception: return 1
        if '$allocator@' not in s[m.start():e]: return 1
    if std: return 1 if p['free'] and not p['fn'].startswith('?$') else 3
    if p['free']: return 1
    return 3 if re.match(r'\?[014](?!\w)|\?[014]$|\?[014]\?',p['fn']) and p['l'] not in 'YZ' else 2
def voids(P,X):
    """the landed name has a bare `void *` where the used one has a type of its own"""
    a,b=parse(P),parse(X)
    return bool(a and b and len(a['args'])==len(b['args']) and any(q in('PAX','PBX') and r not in('PAX','PBX') for q,r in zip(a['args'],b['args'])))
def choose(P,xs,pdb):
    """(name, why). xs: [(used name, callers)]"""
    a=standing(P,pdb); sp=lambda s: bool(re.match(r'\?\?(_[GE]|[01])',s))
    if a<4 and not sp(P):      # a function that only the compiler names: `K_dtor(K*)` or K::ScalarDeletingDestructor cannot be it
        z=[x for x,_ in xs if sp(x) and not NS.STANDIN.search(x) and ident(x)==ident(P)]
        if len(z)==1 and not pdb.get(z[0]): return z[0],"used name is the compiler's own form, the landed one is not, same class and function word"
    r=sorted(((standing(x,pdb),len(c),x) for x,c in xs),reverse=True); b,_,N=r[0]; same=ident(N)==ident(P); sev=', several such' if sum(z[0]==b for z in r)>1 else ''
    w=', same class and function word' if same else ', other word'
    if b==4 and a<4: return N,'used name is in PDB '+'+'.join(sorted(pdb[N]))+w+sev
    if b==3 and a<3: return N,'used name is the real STLport / PDB form, the landed one is not'+w+sev
    if b==2 and a==0: return N,'landed name is a stand-in, the used one has a PDB class and PDB types'+w+sev
    if b==2 and a==1 and same: return N,'landed name has a type or scope that no PDB knows, the used one has the PDB\'s'+w+sev
    if a==1 and b>=2 and wrongkey(P): return N,'landed name has the class/struct letter wrong for '+wrongkey(P)[0]+', the used one has the PDB\'s'+w+sev
    if a==b and a in(2,3) and same and voids(P,N): return N,'landed name has void* where the used one has the PDB type'+w+sev
    return P,{4:'landed name is in PDB '+'+'.join(sorted(pdb.get(P,()))),3:'landed name has the real form; nothing proven against it',2:'landed name has PDB class and types; nothing proven against it',1:'landed name stands; nothing proven against it',0:'landed name is a stand-in, no better one among the uses; it stands'}[a]
if __name__=='__main__':
    pdb=NS.pdb_sets()
    if '--test' in sys.argv:
        A='??1CEngineLayerRenderer@@UAE@XZ'; assert pdb.get(A)
        assert choose('?Foo_00b29780@@YIXXZ',[(A,['x'])],pdb)[0]==A                      # PDB over stand-in
        assert choose('?Initialise@CVertexShaderInputStatic@@QAEXK_N@Z',[('?Initialise@CVertexShaderInputStatic@N3DPrimitive@@QAEXK_N@Z',['x'])],pdb)[0].count('N3DP')==1   # scope proven by the PDB
        assert choose(A,[('?Foo_00b29780@@YIXXZ',['x'])],pdb)[0]==A                      # never the reverse
        assert choose('?Sort_SElement16_00a841f0@@YIXPAUSElement16@@0USCompare@@@Z',[('??$sort@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@0V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z',['x'])],pdb)[0][:7]=='??$sort'
        assert choose('?clear@?$_List_base@VCNavRegion@@V?$allocator@VCNavRegion@@@std@@@std@@QAEXXZ',[('?clear@?$_List_base@VCNavRegion@@@std@@QAEXXZ',['x'])],pdb)[0].count('allocator')==1   # a container without allocator does not win
        assert choose('?resize@?$vector@VC3DTriangle2@@@std@@QAEXIABVC3DTriangle2@@@Z',[('?resize@?$vector@VMadeUp99@@V?$allocator@VMadeUp99@@@std@@@std@@QAEXIABVMadeUp99@@@Z',['x'])],pdb)[0].startswith('?resize@?$vector@VC3DTr')   # unknown element type does not win
        assert choose('?LowerBound@?$CVectorMap@KVC3DVector@@U?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QBEPBU?$pair@KVC3DVector@@@std@@ABK@Z',[('?LowerBound@?$CVectorMap@KVC3DVector@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QBEPBU?$pair@KVC3DVector@@@std@@ABK@Z',['x'])],pdb)[0].count('V?$CParticleUpdateCC')==1   # the PDB's class letter wins
        print('decide.py: 7 deliberate cases right'); sys.exit()
    E=entries(); H=C.defaultdict(list)
    for i,e in enumerate(E): H[e['home']].append((i,e))
    OV={r['home']:r for r in tsv(T+'/tools/overrides.tsv')}; out=[]; k=C.Counter(); mem=C.Counter()
    for h,L in H.items():
        P=L[0][1]['P']; N,why=choose(P,[(e['X'],e['callers']) for _,e in L],pdb); mem[why]+=1
        if h in OV:
            assert pdb.get(OV[h]['name']) or h in('00be9140','00be9150') or OV[h]['name']==P,h
            N=OV[h]['name']; why=OV[h]['evidence'] if N==P else 'neither name is right, PDB name found: '+OV[h]['evidence']
        for i,e in L: d='row' if e['X']==N else 'both' if h in OV and N!=P else 'use'; k[d,why]+=1; out.append([str(i),h,d,e['X'],N,P,why])
    out.sort(key=lambda r:int(r[0])); open(T+'/tmp/decide.tsv','w').write('i\thome\tdir\tX\tN\tP\twhy\n'+''.join('\t'.join(r)+'\n' for r in out))
    for x,v in sorted(C.Counter((a,b[:60]) for (a,b),n in k.items() for _ in range(n)).items(),key=lambda z:-z[1]): print(v,x)
