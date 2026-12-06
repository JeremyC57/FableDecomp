// CSpecialAbilitiesBurntEffectDef::Alloc() -- the def factory: new CSpecialAbilitiesBurntEffectDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the out-of-line default constructor 0x00457E3A when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesBurntEffectDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00460502, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesBurntEffectDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSpecialAbilitiesBurntEffectDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesBurntEffectDef::CSpecialAbilitiesBurntEffectDef() 0x00457E3A (??0CSpecialAbilitiesBurntEffectDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Class: no engine header models CSpecialAbilitiesBurntEffectDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as
//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x54`.
// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).
// Overrides: both PDBs' CSpecialAbilitiesBurntEffectDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046A742 (Ego_r.pdb + FableWin.pdb), Copy 0x004604CA (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457E57 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize("", on)`)
class CPersistContext;
class CSpecialAbilitiesBurntEffectDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesBurntEffectDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float FadeInTimeSecs;    // Ego_r +0x40
    float FadeOutTimeStartSecs;    // Ego_r +0x44
    float FadeOutTimeSecs;    // Ego_r +0x48
    std::vector<long> Color;    // Ego_r +0x4C
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesBurntEffectDef) == 0x54);

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesBurntEffectDef::Alloc()
{
    return new CSpecialAbilitiesBurntEffectDef;
}