#ifndef FABLE_ENGINE_CHEROSUITDEF_H
#define FABLE_ENGINE_CHEROSUITDEF_H
#include "engine/CSubDefClassBase.h"
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"
#ifdef FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
// Per-TU opt-in (agentCLO 2026-11-10, row 0x005B8743): FableWin.pdb ?StatGetTypeName@CHeroSuitDef@@SI?AVCCharString@@XZ, inline in
// the release build (no Ego_r copy); the "CHeroSuitDef" literal the landed GetSubDef<CHeroSuitDef> 0x005935C4 passes to GetPSubDefInfo.
#include "fable_string.h"
class CHeroSuitDef:public CSubDefClassBase { public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CHeroSuitDef", -1); }
    std::map<EClothingSuitPart,long> SuitParts;
#ifdef FABLE_RETAIL_CHEROSUITDEF_COPY
    // NF70 opt-in (round 7, row 0x004E54AD): FableWin.pdb ?Copy@CHeroSuitDef@@UAEXPBVCDefClassBase@@@Z, the slot-19 override of
    // CDefClassBase::Copy (`*this = *static_cast<const CHeroSuitDef*>(p)` through the implicit assignment). Declaration only; no layout change.
    virtual void Copy(const CDefClassBase*);
#endif
 };
#else
class CHeroSuitDef:public CSubDefClassBase { public:std::map<EClothingSuitPart,long> SuitParts;
#ifdef FABLE_RETAIL_CHEROSUITDEF_COPY
    // NF70 opt-in (round 7, row 0x004E54AD): FableWin.pdb ?Copy@CHeroSuitDef@@UAEXPBVCDefClassBase@@@Z, the slot-19 override of
    // CDefClassBase::Copy (`*this = *static_cast<const CHeroSuitDef*>(p)` through the implicit assignment). Declaration only; no layout change.
    virtual void Copy(const CDefClassBase*);
#endif
#ifdef FABLE_RETAIL_CHEROSUITDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E2809 CHeroSuitDef::Alloc): the static allocator ?Alloc@CHeroSuitDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CHEROSUITDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E2809 CHeroSuitDef::Alloc): declarations only, no layout change.
    // ??0CHeroSuitDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E0900; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CHeroSuitDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CHeroSuitDef@@UAEXAAVCPersistContext@@@Z 0x004E55F1 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CHeroSuitDef@@UAEKXZ 0x004E091A (FableWin.pdb name set only: one PDB)
public:
    CHeroSuitDef();
    virtual void Transfer(CPersistContext&);
    virtual unsigned long GetSizeofClass();
#endif
};
#endif
FABLE_STATIC_ASSERT_AT(16, offsetof(CHeroSuitDef,SuitParts)==0x28);
#endif
