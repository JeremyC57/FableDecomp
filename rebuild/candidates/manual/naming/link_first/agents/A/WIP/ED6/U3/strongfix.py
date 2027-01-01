import os,re,glob,shutil,sys
S=os.environ['S']; D='w/U3sf/'; shutil.rmtree(D,ignore_errors=True); os.makedirs(D); shutil.copytree('w/USED3A/rebuild/src',D+'rebuild/src'); F=lambda a: glob.glob(D+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; W=S+'/wt_ed2/'
H=lambda a: '#include "../src/compiled/%s"\n'%glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0].split('/compiled/')[1]
def ed(a,f): p=F(a); t=open(p,encoding='latin1').read(); u=f(t); assert u!=t; open(p,'w',encoding='latin1',newline='').write(u)
def cut(t,a,b): i=t.index(a); j=t.index(b,i); return t[:i],t[i:j],t[j:]
def e1(t):
    x,_,y=cut(t,'inline float __fastcall GFFloatRandom','void CThingAICreature::'); x=x.replace('#include <math.h>\n',H('004978a0')); x=re.sub(r'float __fastcall GFFloatRandom[^\n]*\n|long  __fastcall GFROR13[^\n]*\n','',x); return x.rstrip('\n')+'\n\n'+y
def e2(t):
    i=t.index('#define FABLE_RETAIL_CIENGINE_SCREENPOS'); j=t.index('void NShape::CClosedShapeBase::EditorDraw'); return t[:i]+H('00761280')+'\n'+t[j:]
def e3(t): return t.replace('inline void COpinionReactionManager::GetOpinions','void COpinionReactionManager::GetOpinions')
def e4(t):
    i=t.index('inline void CTCContainerRewardHero::GetRewardItems'); i=t.rindex('\n//',0,i)+1; j=t.index('bool CTCContainerRewardHero::RewardHeroWithItems'); u=t[:i]+'extern template bool CDefClassBase::GetSubDef<CGoldDef>(CDefPointer<const CGoldDef>*) const;   // 0x006AE320\n'+H('0074e860')+'\n'+t[j:]
    return u.replace('#include "engine/CObjectFamilyDef.h"\n','')
def e5(t): return t.replace('typedef std::list<CQuestManager::CBoast> CBoastList;','template<> bool CDefinitionManager::GetDef<CThingObjectDef>(long, CDefPointer<const CThingObjectDef>*) const;   // 0x0042B040\ntypedef std::list<CQuestManager::CBoast> CBoastList;',1)
for a,f in (('00830260',e1),('00761560',e2),('00701750',e3),('0074ee90',e4),('005e4430',e5)):
    try: ed(a,f)
    except Exception as x: print(a,repr(x))
open(D+'rows','w').write('00701750\n0074ee90\n')
