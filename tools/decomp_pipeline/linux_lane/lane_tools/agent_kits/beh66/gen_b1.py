import sys,os
A=os.environ['A']; S=os.environ['S']; d=A+'/batches/b1'
rows=[('00ee90a0','CGlobal_WatchForHeroDeathScript','012F5470','00EE8E80','00ee8eb0','00ee8f50','00ee8ea0','Global_WatchForHeroDeath'),
('00ee9450','CGlobal_DebugCycleThroughSpeechScript','012F54B4','00EE90F0','00ee9120','00ee91e0','00ee9110','Global_DebugCycleThroughSpeech'),
('00eea3e0','CExpression_FollowScript','012F55B8','00EE9F50','00ee9f80','00eea020','00ee9f70','Expression_Follow'),
('00eea740','CExpression_WaitScript','012F55F8','00EEA430','00eea680','00eea460','00eea450','Expression_Wait'),
('00eeae70','CExpression_DigScript','012F5628','00EEA790','00eeadb0','00eea7c0','00eea7b0','Expression_Dig'),
('00eebd70','CExpression_PicklockScript','012F56D0','00EEB780','00eebcb0','00eeb7b0','00eeb7a0','Expression_Picklock'),
('00eec390','CExpression_StealScript','012F5700','00EEBDC0','00eec2d0','00eebdf0','00eebde0','Expression_Steal'),
('00eec750','CGlobal_GiveHeroItemsFromRewardChestScript','012F5730','00EEC3E0','00eec690','00eec410','00eec400','Global_GiveHeroItemsFromRewardChest'),
('00eecea0','CGlobal_OpenChestScript','012F5760','00EEC7A0','00eec7d0','00eec890','00eec7c0','Global_OpenChest')]
spec=[]
for a,c,vt,ct,rm,mn,it,reg in rows:
    leaf=f'?Alloc@{c}@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'
    hdr=f'''// NScript::{c}::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   {c}(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: {leaf}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new,
//   then CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x{vt} (no RTTI; bound ??_7{c}@NScript@@6B@).
// Identity: Ego_r.pdb + FableWin.pdb {leaf}
//   (bound, witness 0x00CD52D0 RegisterScripts, name "{reg}"). Out-of-line ctor copy 0x{ct} (landed).
'''
    if c=='CExpression_StealScript':
        src=open(S+'/w23/agentBEH56/held/s2_nortti/rows/00eec390.cpp').read()
    elif c=='CGlobal_DebugCycleThroughSpeechScript':
        src=hdr+f'''// Model: engine/CGlobal_DebugCycleThroughSpeechScript.h (: CLevelScriptNoMasterBase, FableWin) with the add-only opt-ins
//   FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC (ctor in the class + Alloc) and FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#define FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"
CScriptBase* FABLE_FASTCALL NScript::{c}::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{{
    return new {c}(game);
}}
'''
    else:
        src=hdr+f'''// Model: no class header. Ego_r.pdb {c} is 88 bytes with no member of its own = CLevelScriptNoMasterBase (FableWin ctor
//   ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z; Game +0x40 in retail) with no fields: the shared
//   engine/CLevelScriptNoMasterBase.h, its constructor in the class (add-only FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE).
//   Ctor ??0{c}@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin); slots 1-3 the landed rows
//   RegisterMain 0x{rm.upper()}, Main 0x{mn.upper()}, Init 0x{it.upper()} (Ego_r + FableWin ?RegisterMain / ?Main / ?Init@{c}@NScript@@UAEXXZ);
//   no user destructor (slot 0 the implicit scalar deleting destructor, ~CScriptBase inlined as retail).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#include "engine/CLevelScriptNoMasterBase.h"
class CScriptDataBase;
namespace NScript {{
class {c} : public CLevelScriptNoMasterBase {{
public:
    {c}(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {{}}
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void RegisterMain();                                         // slot 1  0x{rm.upper()}
    virtual void Main();                                                 // slot 2  0x{mn.upper()}
    virtual void Init();                                                 // slot 3  0x{it.upper()}
}};
CScriptBase* FABLE_FASTCALL {c}::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{{
    return new {c}(game);
}}
}}
'''
    tst=open(S+'/w23/agentBEH56/held/s2_nortti/tests/00eec390_test.cpp').read().replace('00eec390',a)
    open(f'{d}/src/{a}.cpp','w').write(src); open(f'{d}/src/{a}_test.cpp','w').write(tst)
    spec.append(f'{a}\tNScript::{c}\t46\t{leaf}')
open(d+'/spec.tsv','w').write('\n'.join(spec)+'\n')
