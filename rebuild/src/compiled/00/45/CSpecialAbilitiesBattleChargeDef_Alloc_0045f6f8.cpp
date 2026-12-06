// CSpecialAbilitiesBattleChargeDef::Alloc() -- the def factory: new CSpecialAbilitiesBattleChargeDef (operator new 0x00BFEA1A, 0xA4 bytes), then a tail jump to the out-of-line default constructor 0x004570D3 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesBattleChargeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045F6F8, 25 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesBattleChargeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSpecialAbilitiesBattleChargeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesBattleChargeDef::CSpecialAbilitiesBattleChargeDef() 0x004570D3 (??0CSpecialAbilitiesBattleChargeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSpecialAbilitiesBattleChargeDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0xA4`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSpecialAbilitiesBattleChargeDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046A178 (Ego_r.pdb + FableWin.pdb), Copy 0x0045F630 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457110 (Ego_r.pdb + FableWin.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CSpecialAbilitiesBattleChargeDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesBattleChargeDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float RunSpeed;    // Ego_r +0x40
    std::vector<float> DashDistance;    // Ego_r +0x44
    std::vector<float> RadiusOfEffect;    // Ego_r +0x54
    std::vector<float> BattleChargeDamage;    // Ego_r +0x64
    float BattleChargeCombatMultiplierFactor;    // Ego_r +0x74
    float BattleChargeRadialStartSeconds;    // Ego_r +0x78
    float BattleChargeRadialEndSeconds;    // Ego_r +0x7C
    float BattleChargeRadialThreshold;    // Ego_r +0x80
    float BattleChargeRadialLength;    // Ego_r +0x84
    float BattleChargeRadialIntensity;    // Ego_r +0x88
    float BattleChargeRadialFade;    // Ego_r +0x8C
    float BattleChargeRadialRange;    // Ego_r +0x90
    float BattleChargeRadialTwist;    // Ego_r +0x94
    float PoseDelaySecs;    // Ego_r +0x98
    float ChargeDelay;    // Ego_r +0x9C
    std::vector<long> NumPeopleHit;    // Ego_r +0xA0
    float DragonExtraGumphRadiusMultiplier;    // Ego_r +0xB0
    float DragonExtraGumphRadius;    // Ego_r +0xB4
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesBattleChargeDef) == 0xA4);

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesBattleChargeDef::Alloc()
{
    return new CSpecialAbilitiesBattleChargeDef;
}