#ifndef FABLE_ENGINE_CWHISPERBATTLEDEF_H
#define FABLE_ENGINE_CWHISPERBATTLEDEF_H
#include "engine/CParentDefClassBase.h"
class CWhisperBattleDef : public CParentDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CWhisperBattleDef"); }
    long NumGetHitsBeforeSommersault;
    long NumPhase2Potions;
#ifdef FABLE_RETAIL_CWHISPERBATTLEDEF_ALLOC
// Opt-in (agent DEF5, 2026-12-06, row 0x004E4667 CWhisperBattleDef::Alloc): the static allocator ?Alloc@CWhisperBattleDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CWHISPERBATTLEDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x004E4667 CWhisperBattleDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CWhisperBattleDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CWhisperBattleDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CWhisperBattleDef@@UAEXAAVCPersistContext@@@Z 0x004E394F (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CWhisperBattleDef@@UAEXPBVCDefClassBase@@@Z 0x004E4648 (FableWin.pdb name set only: one PDB)
    //   ?GetSizeofClass@CWhisperBattleDef@@UAEKXZ 0x004E394B (FableWin.pdb name set only: one PDB)
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(10, offsetof(CWhisperBattleDef,NumPhase2Potions)==0x40);
#endif
