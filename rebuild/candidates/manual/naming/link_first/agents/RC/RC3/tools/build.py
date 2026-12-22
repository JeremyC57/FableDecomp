import mg, pickle, json
from mg import V,U,E,T,P,CP,R_,CR,KP,C,mem,tfn,pair,alloc,vec,lst,less,tree,CS,WS,FT,mclear,verase,allocate
LS='std'
def li(t,k='_Nonconst_traits'): return U(T('_List_iterator',t,U(T(k,t),LS)),LS)
def terase(k,v):
    t,p=tree(k,v); return mem('_M_erase',(t,LS),'X',[P(U(T('_Rb_tree_node',p),LS))],cc='AAE')
def tdtor(k,v): return mem('',(tree(k,v)[0],LS),None,[],special='?1')
def lclear(t): return mem('clear',(T('_List_base',t,alloc(t)),LS),'X',[])
def push(t): return mem('push_back',vec(t)[1:],'X',[CR(t)])
def fill(t): return tfn('fill',[P(t),t],'X',[P(t),P(t),CR(t)])
def linsert(t): return mem('insert',lst(t)[1:],li(t),[li(t),CR(t)])
def linsert_range(t):
    x=mg.X(); c=mg.X('insert'); ct=li(t,'_Const_traits')
    h='??$insert@'+c.ty(ct)+'@'+''.join(x.name(n) for n in lst(t)[1:])+'@QAE'
    return h+'X'+x.pars([li(t),ct,ct])
def aac(t):
    x=mg.X(); c=mg.X('_M_allocate_and_copy')
    return '??$_M_allocate_and_copy@'+c.ty(CP(t))+'@'+''.join(x.name(n) for n in vec(t)[1:])+'@IAE'+x.ty(P(t))+x.pars(['I',CP(t),CP(t)])
def find(t,k): 
    x=mg.X(); c=mg.X('find'); it=li(t)
    return '??$find@'+c.ty(it)+c.ty(k)+'@std@@YI?A'.replace('std@',x.name('std'))+x.ty(it)+x.pars([it,it,('ptr','AB',('ptr','QB',k[2]))])
N={}
CE=V('CEngineTextureMorph')
EHL=V('CEmbeddedHighlight','CSubtitleRenderer')
DTB=V(T('CDefPointer',C(V('CThingBaseDef'))))
IPT=V(T('CIntelligentPointer',V('CThing')))
def ip(n): return V(T('CIntelligentPointer',V(n)))
if __name__=='__main__':
    # model checks against landed spellings
    from lib3 import T as SELF
    def chk(a,s):
        l=SELF[a][0]; print('OK ' if l==s else 'BAD',a,s if l==s else '\n  built '+s+'\n  landed '+l)
    chk('0042ab8a',linsert(P(V('CComponent','NUISystem'))) .replace('@@ABPAV','@@ABQAV') )
    chk('0042ab33',linsert('J'))
    chk('00432ff0',aac(CS)); chk('00456344',aac(V('CEntry','CTextureReplacementDef')))
    chk('005354e0',mem('erase',vec(V(T('CCountedPointer',V('CComponent','NUISystem'))))[1:],P(V(T('CCountedPointer',V('CComponent','NUISystem')))),[P(V(T('CCountedPointer',V('CComponent','NUISystem'))))]))
    chk('006d4970',push(pair(CS,'J')))
    chk('0042b7d7',tdtor('J',E('EEngine2DLayer')))
    chk('005b9de7',allocate(CE))
    chk('0062f650',linsert_range(V(T('CCountedPointer',V('CStrikeEvent','CCombatActionBase')))))
    chk('0053c8d0',find(P(V('CList','NUISystem')),P(V('CList','NUISystem'))).replace('ABQB','ABQA'))
    from lib3 import T as TT
    for a in sorted(TT):
        if '_List_base' in (TT[a][0] or '') and '?clear@' in TT[a][0] and TT[a][1] in('agree_std','agree_pdb') : print(a,TT[a][0]); break
    for r in ('?fill@','?_M_clear@?$vector@V'):
        for a in sorted(TT):
            if r in (TT[a][0] or '') .replace('??$fill','?fill') and TT[a][1] =='agree_std': print(a,TT[a][0]); break
    print(fill(V('CNavigationLayer','CNavQuadTree'))); print(mclear(V('CScriptThing')))
