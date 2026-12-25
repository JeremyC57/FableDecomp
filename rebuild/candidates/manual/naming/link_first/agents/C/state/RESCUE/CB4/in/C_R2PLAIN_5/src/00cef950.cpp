// NScript::CGameflowScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script factory of the "Gameflow" quest: `new CGameflowScript(data, game)` with the constructor inlined
// Leaf: ?Alloc@CGameflowScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CEF950, 77 bytes, static __fastcall (data in ecx, game in edx), plain
//   `ret`. It is the pAllocFunc of the "Gameflow" CScriptInfo record (section "S_GF") stored by 0x00CD55AA; the quest
//   registry names it NScript::CGameflowScript::Alloc.
// Callees: scalar operator new @ 0x00BFEA1A (0x64 bytes), CScriptBase::CScriptBase() @ 0x00CB8110. Vtable 0x012C3FA4.
// Inline constructor: CLevelScriptBase<T> (PDB: CScriptBase + { Game; MasterScriptData; }, a novtable intermediate base)
//   stores Game +0x40 and the data +0x44 before the class's own vtable store, then the two empty STLport vectors
//   SavedScriptNames (+0x4C) and SavedCardDefNames (+0x58). CoreQuestWaiting (+0x48) stays uninitialised.
// Layout: Ego_r.pdb NScript::CGameflowScript (128 bytes) with the retail 0x40-byte script base and 12-byte STLport
//   vectors (PDB 16): retail sizeof 0x64 (`push 64h`).
// Shape: speed TU (no pragma); the landed CQ_HeroSoulsArenaScript::Alloc (0x00D80BA0) model. With six zero stores VC
//   keeps 0 in edi and tests the `new` result with `cmp esi,edi`.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
class CGameScriptInterfaceBase;
class CScriptDataBase;
class CPersistContext;
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "engine/CLevelScriptBase.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CGameflowScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain();                        // slot 1
    virtual void Main();                                // slot 2
    virtual void Init();                                // slot 3
    virtual void OnPersist(CPersistContext&);           // slot 4
    unsigned long CoreQuestWaiting;                     // +0x48
    std::vector<CCharString> SavedScriptNames;               // +0x4c
    std::vector<CCharString> SavedCardDefNames;              // +0x58
    CGameflowScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    static CScriptBase* __fastcall Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);
};
CScriptBase* __fastcall CGameflowScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CGameflowScript(data, game);
}
}
