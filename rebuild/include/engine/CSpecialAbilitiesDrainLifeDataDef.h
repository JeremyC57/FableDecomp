#ifndef FABLE_ENGINE_CSPECIALABILITIESDRAINLIFEDATADEF_H
#define FABLE_ENGINE_CSPECIALABILITIESDRAINLIFEDATADEF_H
#ifdef FABLE_RETAIL_DRAIN_PULSE_PASS29
#include "engine/CSubDefClassBase.h"
#include "fable_string.h"
class CSpecialAbilitiesDrainLifeDataDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return "CSpecialAbilitiesDrainLifeDataDef"; }
    float Damage;
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDATADEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x0044F85F CSpecialAbilitiesDrainLifeDataDef::Alloc): the static allocator ?Alloc@CSpecialAbilitiesDrainLifeDataDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDATADEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x0044F85F CSpecialAbilitiesDrainLifeDataDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CSpecialAbilitiesDrainLifeDataDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CSpecialAbilitiesDrainLifeDataDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CSpecialAbilitiesDrainLifeDataDef@@UAEXAAVCPersistContext@@@Z 0x00452593 (FableWin.pdb name set only: one PDB)
    //   ?Copy@CSpecialAbilitiesDrainLifeDataDef@@UAEXPBVCDefClassBase@@@Z 0x00453AAE (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CSpecialAbilitiesDrainLifeDataDef@@UAEKXZ 0x0044C313 (FableWin.pdb name set only: one PDB)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(11, sizeof(CSpecialAbilitiesDrainLifeDataDef)==44);
#endif
#endif
