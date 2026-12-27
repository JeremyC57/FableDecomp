import sys,glob,re; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
D='#define FABLE_RETAIL_'; H='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/rebuild/src/compiled/'
def src(r):
    g=glob.glob(L+f'in/out/{r}.k*.cpp') or glob.glob(L+f'in/out/{r}.cpp') or glob.glob(H+f'*/*/*_{r}.cpp'); return open(g[0]).read()
def put(r,*subs,cuts=()):
    t=src(r)
    for c in cuts: t=cut(t,*c)
    for a,b in subs: assert a in t,(r,a); t=t.replace(a,b)
    open(L+f'in/C_R3HDR_0/src/{r}.cpp','w').write(t)
TG=D+'CCHARSTRING\n'+D+'CCLASS\n'+D+'DEF_CLASS_BASE\n'+D+'CTCTAVERNGAME\n'+D+'CTCTAVERNGAME_DESTROYGAMEPIECE\n#include "engine/CTCTavernGame.h"\n'
open(L+'in/C_R3HDR_0/src/005e9a60.cpp','w').write('''// CTCTavernGame::DestroyGamePiece(CThingObject*) -- destroys a piece of the game at once: piece->Kill(true)
// Leaf: ?DestroyGamePiece@CTCTavernGame@@QAEXPAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9A60. Callee: CThing::Kill(bool) 0x004C9B80. `this` is not read.
// Name: Ego_r.pdb 0x00647490 and FableWin.pdb 0x022D1A60; in Ego_r.pdb it stands directly before NewGame 0x006474A0, as here before 0x005E9A70.
//   Landed callers: 0x007D4DE0, 0x007D5F60, 0x007D8E20, 0x008F20F0, each with a game piece.
'''+TG+'''
void CTCTavernGame::DestroyGamePiece(CThingObject* piece)
{
    ((CThing*)piece)->Kill(true);
}
''')
for r in ('007d5f60','007d4de0'):
    put(r,('CTCTavernGame::KillThing','CTCTavernGame::DestroyGamePiece'),('((CTCTavernGame*)this)->KillThing(','DestroyGamePiece('),('    CThing* m_pCardThing; ','    CThingObject* m_pCardThing; '),('\nclass CThing;\n','\n'+TG),
     ('struct CTCTavernGameCardBase {','struct CTCTavernGameCardBase : public CTCTavernGame {'),('    unsigned char _pad[0x140 - 4];      // +0x04 (after the vptr)','    unsigned char _pad[0x140 - 0xf0];   // +0xf0'),cuts=[('class CTCTavernGame {','')])
put('008f20f0',('CTCTavernGame::KillThing(CThing*)','CTCTavernGame::DestroyGamePiece(CThingObject*)'),('    void KillThing(CThing* thing);              //','    void DestroyGamePiece(class CThingObject* piece);   //'),('KillThing(card->Thing)','DestroyGamePiece((CThingObject*)card->Thing)'))
put('007d8e20',('    void KillThing(CThing* thing);                // 0x005E9A60 (CTCTavernGame)\n',''),('KillThing((CThing*)KnickKnacks[i].Thing)','DestroyGamePiece((CThingObject*)KnickKnacks[i].Thing)'),(D+'CTCTAVERNGAME\n',D+'CTCTAVERNGAME\n'+D+'CTCTAVERNGAME_DESTROYGAMEPIECE\n'))
RO=D+'CTHINGBODYREORIENTER_STILLCHECKING\n#include "engine/CThingBodyReorienter.h"\n'
open(L+'in/C_R3HDR_0/src/00863260.cpp','w').write('''// CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool) -- stores StillCheckingForNewBodyReorientationAngle (+0x08)
// Leaf: ?SetStillCheckingForReorientationAngle@CThingBodyReorienter@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00863260. Its callers 0x006622D0 and 0x00836260 pass the thing's BodyReorienter.
// Name: Ego_r.pdb 0x00832050 and FableWin.pdb 0x028341E0; in both it stands directly after IsUpdateNeeded, as here after 0x00863250.
'''+D+'CINTELLIGENTPOINTER\n'+RO+'''
void CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool checking)
{
    StillCheckingForNewBodyReorientationAngle = checking;
}
''')
for r,i in (('006622d0',D+'CINTELLIGENTPOINTER\n'),('00836260',D+'CTHINGBODYREORIENTER_PASS\n')):
    t=src(r); m=re.search(r'\(\(CTCPhysicsNavigator\*\)(BodyReorienter\.(?:get\(\)|px))\)->EnableNavigator\(',t)
    put(r,(m[0],'BodyReorienter->SetStillCheckingForReorientationAngle('),cuts=[('class CTCPhysicsNavigator {',''),('class CThingBodyReorienter {',(i if r=='006622d0' else D+'CINTELLIGENTPOINTER\n')+RO)])
put('006e8400',cuts=[('class CCombatManager {',D+'CCHARSTRING\n'+D+'CCOMBATMANAGER_UPDATECURRENTACTION\n#include "engine/CCombatManager.h"\n')])
put('00862780',cuts=()) if 0 else None
RO=D+'CTHINGBODYREORIENTER_STILLCHECKING\n'+D+'CHECK_BODY_REORIENTATION_PASS30\n#include "engine/CThingBodyReorienter.h"\n'
for r in ('006622d0','00836260'):
    t=src(r); m=re.search(r'\(\(CTCPhysicsNavigator\*\)(BodyReorienter\.(?:get\(\)|px))\)->EnableNavigator\(',t)
    put(r,(m[0],'BodyReorienter->SetStillCheckingForReorientationAngle('),cuts=[('class CTCPhysicsNavigator {',''),('class CThingBodyReorienter {',D+'CINTELLIGENTPOINTER\n'+RO)])
CMM=''.join(D+x+'\n' for x in 'BASE_OBJECT CCLASS DEF_CLASS_BASE CCHARSTRING CDEFSTRINGTABLE CTCBASE CTHING CTHING_STATEACCESS CINTELLIGENTPOINTER CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CCOMBATSEQUENCEBASE CCOMBATMANAGER_UPDATECURRENTACTION'.split())
g=open(glob.glob(H+'*/*/*_006621c0.cpp')[0]).read()
put('006e8400',cuts=[('class CThingCreatureBase {',''),('class CCombatManager {',CMM+'#include "engine/CThingCreatureBase.h"\n#include "engine/CDefString.h"\n#include "engine/CCombatManager.h"\n')])
p=P('R2P4.orig','C_R3HDR_0')
MM='#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS\n#define FABLE_RETAIL_CMODEBASE_VIRTUALS\n#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26\n#define FABLE_RETAIL_CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS\n#include "engine/NCreatureMode.h"\n#include "engine/CTCCreatureModeManager.h"\n'
p('00862780',('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)','#include "engine/ETCInterfaceType.h"'),
 ('namespace NCreatureMode { enum EMode { EMODE_NONE = 0 }; }\nusing NCreatureMode::EMode;\n',''),('class CTCCreatureModeManager { public: class CModeBase; };\n',MM),('GetModeType','GetType'),
 ('(CThingAICreature*)ParentThing;','(CThingAICreature*)&ParentThing;'),('CThing* thing = ParentThing;','CThing* thing = &ParentThing;'),cuts=[('class CTCCreatureModeManager::CModeBase {','')])
put('0089aff0',('enum EWeaponClass { };','enum EWeaponClass { };'),cuts=[('class CTCCombat {',''.join(D+x+'\n' for x in 'CTCBASE CTCCOMBAT CTCCOMBAT_SETBLOCKPERCENTAGECHANCE'.split())+'#include "engine/CTCCombat.h"\n')])
put('005fe830',cuts=[('class CTCInventoryMap {',D+'CTCINVENTORYMAP_FINDFORACTIVEREGION_DECLS\n#include "engine/CTCInventoryMap.h"\n')])
put('006f9720',(D+'UPDATE_ACTION_ANIMATION_PASS29\n',D+'UPDATE_ACTION_ANIMATION_PASS29\n'+D+'NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS\n'))
put('00862780',cuts=()) if 0 else None
MB=''.join(D+x+'\n' for x in 'CCLASS BASE_OBJECT DEF_CLASS_BASE CTCBASE CTHING CTCCREATUREMODEMANAGER_NO_CONTAINERS CMODEBASE_VIRTUALS CMODEBASE_ORIGINAL_GETTYPE_PASS26 CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS'.split())
IM=''.join(D+x+'\n' for x in 'CCHARSTRING CWIDESTRING CCLASS DEF_CLASS_BASE CTCBASE CTCINVENTORYMAP_FINDFORACTIVEREGION_DECLS'.split())+'class CPersistContext;\n#include "stlport/fable_containers.h"\n#include "fable_string.h"\n#include "engine/CTCInventoryMap.h"\n'
put('005fe830',cuts=[('class CTCInventoryMap {',IM)])
CB='#include "engine/CThing.h"\n'
put('0089aff0',cuts=[('class CTCCombat {',''.join(D+x+'\n' for x in 'CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTCCOMBAT CTCCOMBAT_SETBLOCKPERCENTAGECHANCE'.split())+'#include "engine/ECombatAbilityDataType.h"\n#include "engine/CTCCombat.h"\n')])
put('006e8400',(LH:='class CThingCreatureBase { public:',''.join(D+x+'\n' for x in 'CCHARSTRING CCLASS DEF_CLASS_BASE CINTELLIGENTPOINTER CCOMBATMANAGER_UPDATECURRENTACTION'.split())+'#include "engine/CCombatManager.h"\n'+LH) if 0 else ('class CThingCreatureBase { public:',''.join(D+x+'\n' for x in 'CCHARSTRING CCLASS DEF_CLASS_BASE BASE_OBJECT CINTELLIGENTPOINTER CCOMBATMANAGER_UPDATECURRENTACTION'.split())+'#include "engine/CCombatManager.h"\nclass CThingCreatureBase { public:'),cuts=[('class CCombatManager {','')])
put('0064dae0'); put('00bdda80')
NS=D+'CPSCSPLINEBASE_NO_CONTAINERS\n'
put('00b20b60',(NS,NS+D+'CPSCSPLINEBASE_NO_CONTAINERS_NESTED\n#include "engine/CArray.h"\n'),('// The shared header only declares the nested class in this view.\n',''),('namespace NParticleEngine {\n}\n',''),('m_flagB','ResetEachFrame'),('m_flagA','OffsetOnlyAtStartup'),('m_keysA','SplinePosOffsetLimits'),('m_keysB','SplinePosOffsetSpeed'),cuts=[('class CPSCSplineBase::CSplineRandomOffsetData {','')])
t=src('00b20b10'); i=t.index('//\n// ---- shared retail model'); k=t.index('class CDataOutputStream {'); e=t.index('};',k)+3; j=t.index('#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23')
b=t[k:e].replace('    void WriteMatrix3x4(const CMatrix3x4& m);           // 0x00994070\n','').replace('    void WriteNullTerminatedString(const CCharString& s); // 0x00995AE0\n','')
n=t[:i]+'#include "engine/C3DVector.h"\n#include "engine/CArray.h"\n'+b+t[j:]
n=n.replace(NS,NS+D+'CPSCSPLINEBASE_NO_CONTAINERS_NESTED\n').replace('// The shared header only declares the nested class in this view.\n','')
n=cut(n,'class CPSCSplineBase::CSplinePosParamData {','').replace('namespace NParticleEngine {\n}\n','').replace('SplinePosParam.Size()','SplinePosParam.size()')
open(L+'in/C_R3HDR_0/src/00b20b10.cpp','w').write(n)
LD=''.join(D+x+'\n' for x in 'CDATAINPUTSTREAM CMEMORYDATAINPUTSTREAM CMOVABLERESOURCE C3DVECTOR CLOCALDETAILCACHEMAP_SUBOBJECTS CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION CLOCALDETAILCACHEMAP_RENDERUPDATE'.split())+'#include "stlport/fable_containers.h"\n#include "engine/CLocalDetailCacheMap.h"\n'
put('00bdd930',('if (RenderEnabled)','if (RenderUpdateNeeded)'),('PTypeCollections','ObjectTypeCollections'),('collection->PNext','collection->Next'),cuts=[('class CLocalDetailCacheMap {',LD)])
GP=D+'GPU_SCRATCH_RESOURCES_PASS29\n'+D+'CGPUSCRATCHBUFFERTEXTUREMANAGER_RESOURCEPAGE\n'
t=src('00f38410'); i=t.index('struct CResourcePage'); 
open(L+'in/C_R3HDR_0/src/00f38410.cpp','w').write(t[:i].replace(D+'CGPUSCRATCHBUFFERTEXTUREMANAGER\n',GP)+'''namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __value)
{
    if (__p != 0)
        new (__p) _T1(__value);
}
template void __fastcall _Construct(CGPUScratchBufferTextureManager::CResourcePage*, const CGPUScratchBufferTextureManager::CResourcePage&);
}
''')
put('009d52d0',('struct _RTL_CRITICAL_SECTION { unsigned char bytes[0x18]; };\n',D+'CBANKFILEASYNC_DATA\n'+D+'CBANKFILEASYNC_POOLALLOCFLAGS\n#include "engine/CBankFileAsync.h"\n'),cuts=[('class CBankFileAsync {','')])
put('009d52d0',cuts=[('class CBankFileAsync {',D+'STATICBLOCKS_TEXTURE_HELPERS\n'+D+'CBANKFILEASYNC_POOLALLOCFLAGS\n#include "engine/CBankFileAsync.h"\n')])
f=L+'in/C_R3HDR_0/src/00f38410.cpp'; t=open(f).read(); a='#include "engine/CGPUScratch'; open(f,'w').write(t.replace(a,'#include "engine/C2DExtentsI.h"\n#include "engine/CPixelFormat.h"\n'+a,1))
MB=''.join(D+x+'\n' for x in 'CCLASS BASE_OBJECT DEF_CLASS_BASE CTCBASE CTHING CTCCREATUREMODEMANAGER_NO_CONTAINERS CMODEBASE_VIRTUALS CMODEBASE_ORIGINAL_GETTYPE_PASS26 CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS'.split())
f=L+'in/C_R3HDR_0/src/00862780.cpp'; t=open(f).read(); i=t.index('#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS'); j=t.index('#include "engine/NCreatureMode.h"'); t=t[:i]+MB+t[j:]; open(f,'w').write(t)
f=L+'in/C_R3HDR_0/src/00862780.cpp'; t=open(f).read(); t=t.replace(MB,''.join(D+x+'\n' for x in 'CTCCREATUREMODEMANAGER_NO_CONTAINERS CMODEBASE_VIRTUALS CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS'.split())); open(f,'w').write(t)
t=src('009d52d0'); k=t.index(D); t=t[:k]+D+'STATICBLOCKS_TEXTURE_HELPERS\n'+D+'CBANKFILEASYNC_POOLALLOCFLAGS\n'+t[k:]; open(L+'in/C_R3HDR_0/src/009d52d0.cpp','w').write(cut(t,'class CBankFileAsync {','#include "engine/CBankFileAsync.h"\n'))
t=src('00f38410'); i=t.index('#include'); h=t[:i]
open(L+'in/C_R3HDR_0/src/00f38410.cpp','w').write(h+D+'STLP_CONSTRUCT_FASTCALL\n'+GP+'#include "stlport/fable_containers.h"\n#include "engine/C2DExtentsI.h"\n#include "engine/CPixelFormat.h"\n#include "engine/ESurfacePool.h"\n#include "engine/CGPUScratchBufferTextureManager.h"\n\ntemplate void __fastcall std::_Construct(CGPUScratchBufferTextureManager::CResourcePage*, const CGPUScratchBufferTextureManager::CResourcePage&);\n')
f=L+'in/C_R3HDR_0/src/00862780.cpp'; t=open(f).read().replace('IdleAnims(GetType())','IdleAnims((NCreatureMode::EMode)GetType())').replace('WaveAnims(GetType())','WaveAnims((NCreatureMode::EMode)GetType())'); open(f,'w').write(t)
CI=''.join(D+x+'\n' for x in 'CCHARSTRING CCHARSTRING_GETASLOWERCASE STLP_MAP STLP_TREE_MFIND_DECL CCONSOLE_REGISTEREDINPUTS'.split())
def head(r,stop):
    t=src(r); return t[:t.index(stop)]
o=lambda r: open(L+f'in/C_R3HDR_0/src/{r}.cpp','w')
o('009eb220').write(head('009eb220','#include "fable_compiler.h"')+CI+'#include "engine/CConsole.h"\n'+'''
CConsoleInputBase* CConsole::GetRegisteredConsoleInput(const CCharString& name)
{
    std::map<CCharString, CCountedPointer<CConsoleInputBase> >::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
    if (it != RegisteredConsoleInputs.end())
        return it->second.Get();
    return 0;
}
''')
o('009eac80').write(head('009eac80','namespace std {')+D+'CCHARSTRING\n'+D+'STLP_ADVANCE\n'+D+'STLP_LIST\n'+D+'STLP_LIST_SIZE_DISTANCE\n'+D+'CCONSOLE_HISTORYLISTS\n#include "engine/CConsole.h"\n'+'''
void CConsole::ScrollToHistoryBeginning()
{
    VisibleHistoryStart = VisibleHistoryFinish = CommandLineHistory.begin();
    if (CommandLineHistory.size() > NumberOfHistoryLinesOnscreen)
        std::advance(VisibleHistoryFinish, NumberOfHistoryLinesOnscreen);
    else
        std::advance(VisibleHistoryFinish, CommandLineHistory.size());
}
''')
t=src('009eb2c0'); i=t.index('#include "fable_compiler.h"'); h=t[:i]
SP=S if 0 else ''
b=t[t.index('#include "engine/CBaseClass.h"'):t.index('class CConsoleInputBase { public:')]
ib=t[t.index('class CConsoleInputBase { public:'):t.index('struct CBaseClassLine')]
CF=''.join(D+x+'\n' for x in 'CCONSOLECOMMANDLINE_GETSTRING'.split())
n=h.replace('CConsole::FindInput','CConsole::GetRegisteredConsoleInput')+''.join(D+x+'\n' for x in 'CCHARSTRING STLP_LIST_BASE_OUTOFLINE STLP_MAP STLP_TREE_MFIND_DECL CCONSOLE_REGISTEREDINPUTS CCONSOLECOMMANDLINE_GETSTRING'.split())+'#include "engine/CConsole.h"\n#include "engine/CStringParser.h"\n#include "engine/CParsedItem.h"\n'+ib+'namespace { extern CCharString OPEN_BRACKET; }  // 0x013CAA48 ("(")\n'+t[t.index('\nvoid CConsole_Retail::'):]
n=n.replace('CConsole_Retail::','CConsole::').replace('((CConsole*)this)->','').replace('FrontCommandLine.GetEntry()','FrontCommandLine.GetString()')
o('009eb2c0').write(n)
f=L+'in/C_R3HDR_0/src/009eb2c0.cpp'; t=open(f).read()
t=t.replace(D+'STLP_MAP\n',''.join(D+x+'\n' for x in 'CSTRINGPARSER CPARSEDITEM CPARSEDITEM_SYMBOL CPARSEDITEM_ISSTRING STLP_MAP'.split()))
t=t.replace('item.Type == 2','item.IsString()').replace('item.Type == 1','item.IsSymbol()').replace('OPEN_BRACKET.GetData()[0]','OPEN_BRACKET.GetAsCharArray()[0]')
open(f,'w').write(t)
t=open(f).read().replace(D+'CCHARSTRING\n',D+'CCHARSTRING\n'+D+'CCHARSTRING_CHAR_EQ\n'); open(f,'w').write(t)
f=L+'in/C_R3HDR_0/src/009eac80.cpp'; t=open(f).read()
i=t.index('// Retail:'); j=t.index('// Shape:')
t=t[:i]+'''// Leaf: ?ScrollToHistoryBeginning@CConsole@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EAC80, 143 bytes. Catalog label "LinkedList_RotateToIndex" is wrong.
// Name: Ego_r.pdb 0x00B3DD70 and FableWin.pdb 0x030AE2A0, private. Fable.exe keeps the Ego_r.pdb order: 0x009EABE0 ScrollUpThroughHistory, 0x009EAC30
//   ScrollDownThroughHistory, this row, 0x009EAD10 ScrollToHistoryEnd (the window set back from end()), 0x009EAD60 DrawHistoryScrollBar.
//   ResetHistory (Ego_r.pdb 0x00B3E120, 16 bytes at most, after NextInHistory) is another function: 0x009EAF80 has it inline.
'''+t[j:].replace('// Leaf: ?ResetHistory@CConsole@@AAEXXZ\n','')
open(f,'w').write(t)
t=src('009eaf80'); a=' void ResetHistory();'; assert a in t
o('009eaf80').write(t.replace(a,' void ScrollToHistoryBeginning(); // 0x009EAC80 (Ego_r.pdb, FableWin.pdb)\n void ResetHistory(){ScrollToHistoryBeginning();}'))
