"""fams.py [-v]: OTHER / AISTATE rows (without the ones other kits hold) in families of one kit each; run from wt_coord"""
import re,collections,sys
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'
taken=set(open(L+'/tt/taken.txt').read().split())
F=[('animfilter','CAnimFilter'),('shader','CShader|CVertexShader|CPixelShader|CMovableResource|CVertexBuffer|CIndexBuffer|CEnginePrimitiveRender'),
('refcount','CIVCountedPointeeBase|CDefPointeeBase|CResource$'),('file','CDiskFile|CAFile|CMemoryFile|CBankFile|CFile|CData.*Stream|CCompressor|CACompressor'),('persist','CPersistContext_|\\?\\$CPersistContext_'),
('events','CEventBase@NEntityEvents|.*@NEntityEvents'),('scriptres','CScriptGameResource|CScriptThing|CScriptModule|.*@NCameraModes|CAIGameCamera|CGameCamera'),('aistate','CAIState'),('anim3d','C3D|CAnimComponent|CBankState'),
('engine','CEngine|CLocalDetail|CIDraw|CShape|CBasicShape'),('village','CVillage'),('nav','CANav|CNav')]
T=collections.OrderedDict((k,set()) for k,_ in F); T['rest']=set(); C=collections.defaultdict(collections.Counter); own={}
for l in open(S+'/research/sweep/GROUPS2.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1]!='CB4' or p[2] not in('OTHER','AISTATE'): continue
    n=re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',p[6]).split('@@')[0]; rs=set(p[9].split(','))-taken
    if not rs: continue
    k=next((k for k,x in F if re.match('(?:'+x+')',n)),'rest')
    for r in rs: own.setdefault(r,[]).append(k)
    C[k][n]+=len(rs)
O=list(T)
for r,ks in own.items(): T[min(ks,key=O.index)].add(r)
for k in T: print(k,len(T[k]),'classes',len(C[k]),' '.join(f'{n}:{c}' for n,c in C[k].most_common(60 if '-v' in sys.argv else 9)))
print(sum(len(v) for v in T.values()))
if '-r' in sys.argv: print(' '.join(sorted(T[sys.argv[-1]])))
