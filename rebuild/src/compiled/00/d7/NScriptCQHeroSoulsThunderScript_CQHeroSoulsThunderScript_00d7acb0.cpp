// NScript::CQ_HeroSoulsThunderScript::CQ_HeroSoulsThunderScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- constructor of the Q_HeroSoulsThunder quest script: level-script base, then the empty csargs map
// Leaf: ??0CQ_HeroSoulsThunderScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D7ACB0, 86 bytes, `__fastcall`, two stack arguments (`ret 8`), returns this.
//   Its only caller is the quest's Alloc @ 0x00D7C6A0 (`new` 0x58 bytes, then this ctor out of line), the pAllocFunc of
//   the "Q_HeroSoulsThunder" CScriptInfo record (section "S_QHST", stored at 0x00CD67C6).
// Label correction: the catalog "CHeroMorphDef_Create_2" is propagated from the CScriptBase ctor's own wrong label.
// Callees: CScriptBase::CScriptBase() @ 0x00CB8110, malloc @ 0x00BFEA0E (the map's 0x18-byte header node). Vtable 0x012D3488.
// Layout: Ego_r.pdb NScript::CQ_HeroSoulsThunderScript (112 bytes) with the retail 0x40-byte script base (PDB offsets minus
//   0x14) and a 12-byte STLport map (PDB 16): csargs map<CCharString, CCharString> +0x4C (0x18-byte node), sizeof 0x58.
// Shape: speed TU (no pragma); the 0x00CFAD30 CQ_AwakeningTheOracleScript model with one map. CLevelScriptBase<T> is a
//   novtable intermediate base (Game +0x40, data +0x44 stored before the vtable); the map is the STLport
//   `_Rb_tree(_Compare(), allocator_type())` with imm32 zero stores (too few zeros for a shared register). The
//   plain-data members stay uninitialised.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
class CGameScriptInterfaceBase;
class CScriptDataBase;

// CScriptBase: the retail model from the shared headers (FABLE_RETAIL_NSCRIPT: class table 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
template <class TData>
struct __declspec(novtable) CLevelScriptBase : CScriptBase {
    CGameScriptInterfaceBase* Game;                         // +0x40
    TData*                    MasterScriptData;             // +0x44
    CLevelScriptBase(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CScriptBase(), Game(&game), MasterScriptData((TData*)data) { }
};

namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HeroSoulsThunderScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    bool PlayedThunderCS;                                   // +0x48
    bool QuestStartScreened;
    bool JackSpoken;                                        // +0x4a
    std::map<CCharString, CCharString> csargs;             // +0x4c
    CQ_HeroSoulsThunderScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
    // no declared destructor: retail 0x00D7C6D0 (the deleting destructor) expands the implicit one
    virtual void RegisterMain();                            // slot 1 0x00D7AD70
    virtual void Main();                                    // slot 2 0x00D7AE80
    virtual void Init();                                    // slot 3 0x00D7AD10
    virtual void OnPersist(CPersistContext&);               // slot 4 0x00D7AE30
};
CQ_HeroSoulsThunderScript::CQ_HeroSoulsThunderScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
}
