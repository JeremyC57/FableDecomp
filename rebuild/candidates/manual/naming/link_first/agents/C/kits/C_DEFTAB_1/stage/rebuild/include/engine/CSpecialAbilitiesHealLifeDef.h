#ifndef FABLE_ENGINE_CSPECIALABILITIESHEALLIFEDEF_ORIGINAL_H
#define FABLE_ENGINE_CSPECIALABILITIESHEALLIFEDEF_ORIGINAL_H
// Both complete original PDBs: CParentDefClassBase owner. Retail vector offsets3c/48/54, sizeof60.
#ifdef FABLE_RETAIL_CTCHEALLIFE_START_ORIGINAL
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesHealLifeDef:public CParentDefClassBase {
public:
 std::vector<float> HealthIncreasePerFrame;
 std::vector<float> TotalHealthIncrease;
 std::vector<float> RadiusOfEffect;
#ifdef FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CSpecialAbilitiesHealLifeDef::Copy 0x0046012C, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x00460131). ?Copy@CSpecialAbilitiesHealLifeDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x0046012C (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CSpecialAbilitiesHealLifeDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x00460131.
public:
    virtual void Copy(const CDefClassBase*);
    CSpecialAbilitiesHealLifeDef& operator=(const CSpecialAbilitiesHealLifeDef&);
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0046016A CSpecialAbilitiesHealLifeDef::Alloc): the static allocator ?Alloc@CSpecialAbilitiesHealLifeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0046016A CSpecialAbilitiesHealLifeDef::Alloc): declarations only, no layout change.
    // ??0CSpecialAbilitiesHealLifeDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00457973; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesHealLifeDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSpecialAbilitiesHealLifeDef@@UAEXAAVCPersistContext@@@Z 0x00465634 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesHealLifeDef@@UAEKXZ 0x004579A2 (FableWin.pdb name set only: one PDB)
public:
    CSpecialAbilitiesHealLifeDef();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESHEALLIFEDEF_DTOR_DECL
    // Opt-in (row 0x00457973): the destructor ??1CSpecialAbilitiesHealLifeDef@@UAE@XZ 0x004579C2 (Ego_r.pdb 0x0046A6C3, FableWin.pdb 0x0194501B) stays a call in the deleting destructor, slot 0, as in Fable.exe.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~CSpecialAbilitiesHealLifeDef();
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CSpecialAbilitiesHealLifeDef)==0x60);
#else
#include "engine/_quarantine/CSpecialAbilitiesHealLifeDef.h"
#endif
#endif
