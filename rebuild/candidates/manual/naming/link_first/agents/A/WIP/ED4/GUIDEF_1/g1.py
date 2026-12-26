"""E4_GUIDEF_1: CPlayerGui::PGuiDef (0x013B878C, private CDefPointer<const CPlayerGuiDef>) and CDefinitionManager::GetDef<CPlayerGuiDef> (0x0043FF30) by their names, through the shared headers"""
import os,sys,re,subprocess; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def show(f): return subprocess.run(['git','show',os.environ.get('BASE','HEAD')+':'+f],capture_output=True,check=True).stdout
H='rebuild/include/engine/CPlayerGui.h'; open(H,'wb').write(show(H)); t,n=rd(H)
a='public:\n    static CDefPointer<const CPlayerGuiDef> PGuiDef;                     // 0x013B878C\n'; assert t.count(a)==1
t=t.replace(a,'private:\n    static CDefPointer<const CPlayerGuiDef> PGuiDef;                     // 0x013B878C (?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A in Ego_r.pdb / FableWin.pdb)\npublic:\n')
a='#if defined(FABLE_RETAIL_PLAYER_GUI_DEF_CACHE) && !defined(FABLE_RETAIL_CPLAYERGUI_MEMBERS)\n    static CDefPointer<const CPlayerGuiDef> PGuiDef;\n'; assert t.count(a)==1
t=t.replace(a,a.replace('    static','private:\n    static')+'public:\n'); wr(H,t,n)
fresh('00438570'); s,_=rd(path('00438570')); i=s.index('#define FABLE_RETAIL_CCHARSTRING'); j=s.index('const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()')
PRE=s[i:j]; BODY='''// ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ (home 0x00438570), expanded here: load the "PLAYER_GUI_PC" definition on the first use.
FABLE_FORCEINLINE const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *PGuiDef;
}

'''
SW={'00438990':'#define FABLE_RETAIL_CPLAYERGUI_ABILITYBUTTONS_DRAW\n','00438a20':'#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27\n'}
def conv(a,first,body,rep):
    fresh(a); t,n=rd(path(a)); i=t.index(first); j=t.index(body)
    t=t[:i]+SW.get(a,'')+PRE+BODY+t[j:]
    for x,y in rep: assert x in t,(a,x); t=t.replace(x,y)
    wr(path(a),t,n)
conv('00438770','#include "fable_compiler.h"\n','void NPlayerGui::CScreenMessage::Update()',[('GetPlayerGuiDef()->MessageCharactersPerFrame','CPlayerGui::PeekGuiDef().NumberOfCharactersScreenMessageAddsPerFrame')])
conv('00438990','#include "fable_compiler.h"\n','long CPlayerGui::GetAbilityButton(',[('GetPlayerGuiDef()->NumAbilityButtons()','PeekGuiDef().AbilityButtons.size()')])
conv('00438a20','#include "fable_compiler.h"\n','void CPlayerGui::SetAbilityButton(',[('GetPlayerGuiDef()->NumAbilityButtons()','PeekGuiDef().AbilityButtons.size()')])
fresh('01228b70'); t,n=rd(path('01228b70')); i=t.index('class CDefPointeeBase { public:')
t=t[:i]+'#define FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF\n'+PRE+'CDefPointer<const CPlayerGuiDef> CPlayerGui::PGuiDef;   // 0x013B878C\n'; wr(path('01228b70'),t,n)
# rows with a local view of CPlayerGui: the member and its accessor go into that view, definition classes from the shared headers
DEFS='''#define FABLE_RETAIL_CCHARSTRING
%s#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#include "stlport/fable_containers.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CGameDefinitionManager.h"
'''
MEMB='''private:
    static CDefPointer<const CPlayerGuiDef> PGuiDef;       // 0x013B878C
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();    // home 0x00438570
'''
def cut(t,a,b,new=''):
    assert t.count(a)==1,(a,t.count(a)); i=t.index(a); j=t.index(b,i); return t[:i]+new+t[j:]
def local(a,start,stop,gui,body,rep,extra=''):
    fresh(a); t,n=rd(path(a)); t=cut(t,start,stop,DEFS%extra)
    i=t.index(gui); assert t.count(gui)==1; i=t.index('\n',i)+1; t=t[:i]+MEMB+t[i:]
    j=t.index(body); t=t[:j]+BODY+t[j:]
    for x,y in rep: assert x in t,(a,x); t=t.replace(x,y)
    wr(path(a),t,n)
local('004387f0','class CCharString { public:','enum EPlayerGuiMode {','class CPlayerGui { public:','void CPlayerGui::RenderUpdateGuiTimers(',[('const CPlayerGuiDef* def = GetPlayerGuiDef();','const CPlayerGuiDef& def = PeekGuiDef();'),('def->StatBarOpenTime','def.SecondsForStatsBarsToAppear'),('def->StatBarCloseTime','def.SecondsForStatsBarsToDisappear'),('def->QuestInfoFadeTime','def.QuestInfoSecondsToScroll')])
local('0043a380','class CCharString { public:','struct CFloatVector {','class CPlayerGui { public:','void CPlayerGui::InitialActivate()',[('GetPlayerGuiDef()->NumAbilityButtons()','PeekGuiDef().AbilityButtons.size()')])
local('0043a080','class CPlayerGuiDef { public:','class CWorld { public: static long','class CPlayerGui { public:','void CPlayerGui::Update(bool paused)',[('GetPlayerGuiDef()->MaxScreenMessageLines','PeekGuiDef().MaximumNumberOfScreenMessages')])
local('00438aa0','class CCharString { public:','class C2DBoxF { public:','class CPlayerGui { public:','void CPlayerGui::AddScreenMessage(',[('GetPlayerGuiDef()->MessageLeftMargin','PeekGuiDef().ScreenMessageTextPos.X'),('GetPlayerGuiDef()->MessageFont','PeekGuiDef().ScreenMessageFont'),('GetPlayerGuiDef()->MessageDisplaySeconds','PeekGuiDef().NumberOfSecondsScreenMessageStaysOnScreen'),('GetPlayerGuiDef()->MessageCharactersPerFrame','PeekGuiDef().NumberOfCharactersScreenMessageAddsPerFrame')],'#define FABLE_RETAIL_CWIDESTRING\n#include "fable_string.h"\n')
t,n=rd(path('00438aa0')); t=cut(t,'class CPlayerGuiDef { public:','#include "engine/CFontManager.h"')
for x in ('void* __cdecl operator new(unsigned int, void* where);\n','inline void* __cdecl operator new(unsigned int, void* where) { return where; }\n'): assert x in t; t=t.replace(x,'')
wr(path('00438aa0'),t,n)
old=show(path('00438770')).decode().replace('\r\n','\n'); i=old.index('namespace NPlayerGui { \nclass CScreenMessage'); j=old.index('void NPlayerGui::CScreenMessage::Update()')
t,n=rd(path('00438770')); t=t.replace('#define FABLE_RETAIL_CCHARSTRING\n','#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CWIDESTRING\n',1); k=t.index('void NPlayerGui::CScreenMessage::Update()'); wr(path('00438770'),t[:k]+old[i:j].rstrip()+'\n\n'+t[k:],n)
fresh('0121a360','01228b70') if False else fresh('0121a360'); p=path('0121a360'); t,n=rd(p); q=path('01228b70').split('src/compiled/')[1]
wr(p,"""// `dynamic initializer for 'CPlayerGui::PGuiDef'' -- the static pointer has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A360, 12 bytes: `push 0x01228B70 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb player_gui.obj and FableWin.pdb have `dynamic initializer for 'CPlayerGui::PGuiDef''; the exit destructor 0x01228B70 releases the pointer at 0x013B878C, which every method of CPlayerGui loads.
#include "../src/compiled/%s"
"""%q,n)
# comments that called the PDB members descriptive
def rep(a,*xy):
    t,n=rd(path(a))
    for x,y in xy: assert t.count(x)==1,(a,x,t.count(x)); t=t.replace(x,y)
    wr(path(a),t,n)
rep('00438770',('number of characters revealed per frame (descriptive name).','number of characters revealed per frame (Ego_r.pdb CPlayerGuiDef::NumberOfCharactersScreenMessageAddsPerFrame).'))
rep('004387f0',("The def's three fade times (+0x4e4/+0x4f0/+0x584) and the","The def's three fade times are Ego_r.pdb members; the"),('are named descriptively; EPlayerGuiMode','are named descriptively, EPlayerGuiMode'),('the landed __forceinline GetPlayerGuiDef helper','CPlayerGui::PeekGuiDef (home 0x00438570) expanded'))
for a in ('00438990','00438a20'): rep(a,("ability table vector sits at +0x7fc (descriptive).","ability table vector is AbilityButtons (+0x7fc, Ego_r.pdb)."))
rep('00438aa0',(' and characters per frame +0x90c (descriptive).',' and characters per frame +0x90c (members of Ego_r.pdb).'))
rep('0043a080',('message line budget +0x904 is named descriptively.','message budget +0x904 is MaximumNumberOfScreenMessages (Ego_r.pdb); retail compares the number of lines with it.'))
