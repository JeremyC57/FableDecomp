// CSpecialAbilitiesElectrocutedEffectDef::Alloc() -- the def factory: new CSpecialAbilitiesElectrocutedEffectDef (operator new 0x00BFEA1A, 0x6C bytes), then a tail jump to the out-of-line default constructor 0x00457E90 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesElectrocutedEffectDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0046056E, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesElectrocutedEffectDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSpecialAbilitiesElectrocutedEffectDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesElectrocutedEffectDef::CSpecialAbilitiesElectrocutedEffectDef() 0x00457E90 (??0CSpecialAbilitiesElectrocutedEffectDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSpecialAbilitiesElectrocutedEffectDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x6C`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSpecialAbilitiesElectrocutedEffectDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046A77B (Ego_r.pdb + FableWin.pdb), Copy 0x00460518 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457EB6 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CSpecialAbilitiesElectrocutedEffectDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesElectrocutedEffectDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float FadeInTimeSecs;    // Ego_r +0x40
    float FadeOutTimeStartSecs;    // Ego_r +0x44
    float FadeOutTimeSecs;    // Ego_r +0x48
    std::vector<long> Color;    // Ego_r +0x4C
    std::vector<long> HighlightColor;    // Ego_r +0x5C
    float HighlightWidth;    // Ego_r +0x6C
    float HeightSmall;    // Ego_r +0x70
    float HeightMedium;    // Ego_r +0x74
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesElectrocutedEffectDef) == 0x6C);

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesElectrocutedEffectDef::Alloc()
{
    return new CSpecialAbilitiesElectrocutedEffectDef;
}