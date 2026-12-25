#ifndef FABLE_ENGINE_CSPECIALABILITIESDRAINLIFEDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESDRAINLIFEDEF_H
#ifdef FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
class CSpecialAbilitiesDrainLifeDef:public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_TRANSFER
// Opt-in (NF40, 2026-11-16, row 0x004724C2 CSpecialAbilitiesDrainLifeDef::Transfer): Ego_r.pdb / FableWin.pdb ?Transfer@CSpecialAbilitiesDrainLifeDef@@UAEXAAVCPersistContext@@@Z, the def's
// override of CDefClassBase::Transfer (virtual slot 18). Declaration only (the elaborated class needs no include); no layout change.
public: virtual void Transfer(class CPersistContext&);
public:
#endif
 std::vector<float> AmountOfHealthSucked;
 std::vector<long> NumEffects;
 std::vector<float> SpellRange;
 std::vector<CCharString> ShotName;
 float SpellDelaySecs;
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x00460116 CSpecialAbilitiesDrainLifeDef::Alloc): the static allocator ?Alloc@CSpecialAbilitiesDrainLifeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00460116 CSpecialAbilitiesDrainLifeDef::Alloc): declarations only, no layout change.
    // ??0CSpecialAbilitiesDrainLifeDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004578DE; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesDrainLifeDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Copy@CSpecialAbilitiesDrainLifeDef@@UAEXPBVCDefClassBase@@@Z 0x004600C6 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesDrainLifeDef@@UAEKXZ 0x00457916 (FableWin.pdb name set only: one PDB)
public:
    CSpecialAbilitiesDrainLifeDef();
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_ASSIGN_DECL
    // Opt-in (row 0x004600C6, Copy, slot 19): the assignment 0x004600CB ??4CSpecialAbilitiesDrainLifeDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb 0x0047819F, FableWin.pdb 0x01944CB0) is the target of its jump. Declaration only.
    CSpecialAbilitiesDrainLifeDef& operator=(const CSpecialAbilitiesDrainLifeDef&);
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDEF_DTOR_DECL
    // Opt-in (row 0x004578DE): the destructor ??1CSpecialAbilitiesDrainLifeDef@@UAE@XZ 0x00457936 (Ego_r.pdb 0x00461A51, FableWin.pdb 0x01944D76) stays a call in the deleting destructor, slot 0, as in Fable.exe.
    // Declaration only; slot 0 is the base's.
public:
    virtual ~CSpecialAbilitiesDrainLifeDef();
#endif
};
FABLE_STATIC_ASSERT_AT(15, offsetof(CSpecialAbilitiesDrainLifeDef,SpellRange)==0x54);
FABLE_STATIC_ASSERT_AT(16, sizeof(CSpecialAbilitiesDrainLifeDef)==0x70);
#endif
#endif
// Retail opt-in (Codex pass22): both original PDBs,all members,actual parent and four12-byte native vectors.
