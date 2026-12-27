# controls of the eleven C_PGUI_1 tests: the function under test calls one watched function at its beginning; the test must stop with "unexpected call"
import os,sys; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import tl
from concurrent.futures import ThreadPoolExecutor
G={'00437500':'void CPlayerGui::UpdateTimer(','00438020':'NPlayerGui::CScreenMessage::CScreenMessage(const CWideString& text, long','004381b0':'bool NPlayerGui::CScreenMessage::IsHardCoded() const','00438570':'const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()',
'00438770':'void NPlayerGui::CScreenMessage::Update()','004387f0':'void CPlayerGui::RenderUpdateGuiTimers(','00438990':'long CPlayerGui::GetAbilityButton(','00438a20':'void CPlayerGui::SetAbilityButton(','00438aa0':'void CPlayerGui::AddScreenMessage(','0043a080':'void CPlayerGui::Update(bool paused)','0043a380':'void CPlayerGui::InitialActivate()'}
DECL='extern "C" void* __cdecl malloc(size_t); extern "C" int __cdecl strncmp(const char*, const char*, size_t); float g_controlFloat = 1.5f; long g_controlLong;\n'
CALL={'malloc':'g_controlLong = (long)malloc(4);','strncmp':'g_controlLong = strncmp("a", "b", 1);','ftol2':'g_controlLong = (long)g_controlFloat;'}
src0=tl.head
def one(q):
    a,n=q; X=str(tl.X)
    p=[f for f in tl.FL if f.endswith('_%s.cpp'%a)][0]; s=src0(p)
    import re
    for _ in range(3):
        m=re.search(r'#include "\.\./src/compiled/(\S+)"\n?',s)
        if not m: break
        s=s.replace(m[0],src0('rebuild/src/compiled/'+m[1]))
    i=s.index('\n'+G[a])+1; j=s.index('\n{\n',i)+3; old=s[i:j]; assert s.count(old)==1
    return a,n,tl.go(a,X+'/et/%s.cpp'%a,old,DECL+old+'    '+CALL[n]+'\n','c_'+n)
J=[(a,n) for a in (sys.argv[1:] or G) for n in CALL if n in open(str(tl.X)+'/et/%s.cpp'%a).read().split('extern "C" void Unexpected')[1].split('struct')[0].replace('_ftol2','ftol2')]
ok=0
with ThreadPoolExecutor(2) as P:
    for a,n,z in P.map(one,J): g=isinstance(z,tuple) and z[0]==2 and 'unexpected call' in z[1]; ok+=g; print('caught' if g else 'MISSED',a,n,str(z)[:160],flush=True)
print('CONTROLS',len(J),'caught',ok)
