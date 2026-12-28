import os,sys,re,glob; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
import pr
from pr import rep,S
U=open(glob.glob(S+'/codex_review/kits/C_UNDEADFELLOW_1/stage/rebuild/src/compiled/00/ef/*00ef87d0.cpp')[0]).read()
pr.SRC['00ef87d0']=U
A2='CPredicate_And<CIsThingAlive, CIsThingAlive>'
FO=re.search(r'template<> FABLE_FORCEINLINE NScript::CPredicate_And.*\n',U).group(0)
SPAWN=U[U.index('#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\ntemplate<> FABLE_FORCEINLINE CSpawnedFunc1'):U.index('namespace NScript {\nvoid CPersonalScript')]
REF='''
inline NScript::CPersonalScript_EmptyScript::CUndeadFellow::CUndeadFellow(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CEmptyData*)data; }
CEntityScriptBase* ZMake(NScript::CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me) { return new NScript::CPersonalScript_EmptyScript::CUndeadFellow(parent, data, me); }
'''
G='namespace NScript { CPredicateBase* ZG(const CScriptThing& t) { return new CIsThingAlive(t); } }\n'
H='void ZH() { CScriptGameResourceObjectScriptedThingBase h; }\n'
E2='#pragma inline_depth(0)\nnamespace NScript { typedef %s ZA2; void ZE2(ZA2& a) { a.ZA2::~ZA2(); } }\n#pragma inline_depth()\n'%A2
EV='#pragma inline_depth(0)\nnamespace NScript { typedef %s ZA2; struct ZS { virtual void N(ZA2& a) { a.ZA2::~ZA2(); } }; ZS* ZM() { return new ZS; } }\n#pragma inline_depth()\n'%A2
def mk(inl=1,force=0,g=1,h=0,e='',opt=0):
    t=U
    if not force: t=t.replace(FO,'')
    if not opt: t=t.replace('#pragma optimize("g", on)\n','')
    if inl: t=t.replace('namespace NScript {\nvoid CPersonalScript','namespace NScript {\ninline void CPersonalScript')
    t=t.replace('namespace NScript {\n'+('inline ' if inl else '')+'void CPersonalScript',(G if g else '')+(H if h else '')+e+'namespace NScript {\n'+('inline ' if inl else '')+'void CPersonalScript')
    return t+(REF if inl else '')
F0=['/O2','/Oy','/W3']; F8=F0+['/Og-','/d2vol8']
if __name__=='__main__':
    J=[]
    for f in (0,1):
      for k,e in (('',''),('E2',E2),('EV',EV)):
        for h in (0,1):
          J.append(('u_i_f%dh%d%s'%(f,h,k),'00ef87d0',mk(1,f,1,h,e),F0))
          J.append(('u_i8_f%dh%d%s'%(f,h,k),'00ef87d0',mk(1,f,1,h,e,1),F8))
      J.append(('u_s8_f%d'%f,'00ef87d0',mk(0,f,1,0,'',1),F8)); J.append(('u_s8_f%dE'%f,'00ef87d0',mk(0,f,1,0,E2,1),F8))
    rep(J)
