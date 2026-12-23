#ifndef FABLE_RETAIL_PASS27_CCONTAINERREWARDHERODEF_H
#define FABLE_RETAIL_PASS27_CCONTAINERREWARDHERODEF_H
#ifdef FABLE_RETAIL_REWARD_PICKUP_PASS27
#include "engine/CSubDefClassBase.h"
#include "engine/CArray.h"
#include "engine/CDefIndex.h"
class CContainerRewardHeroDef : public CSubDefClassBase {
public:
#ifdef FABLE_RETAIL_CCONTAINERREWARDHERODEF_STATGETTYPENAME_INLINE
    // Opt-in (ED2, 2026-12-23): inline, as GetSubDef<CContainerRewardHeroDef> 0x0074F6A0 builds the name in place.
    // Name: FableWin.pdb ?StatGetTypeName@CContainerRewardHeroDef@@SI?AVCCharString@@XZ. No layout change.
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CContainerRewardHeroDef", -1); }
#else
    static CCharString __fastcall StatGetTypeName();
#endif
    CArray<CDefIndex> ObjectFamilies;
#ifdef FABLE_RETAIL_CCONTAINERREWARDHERODEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E3C81 CContainerRewardHeroDef::Alloc): the static allocator ?Alloc@CContainerRewardHeroDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CCONTAINERREWARDHERODEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E3C81 CContainerRewardHeroDef::Alloc): declarations only, no layout change.
    // ??0CContainerRewardHeroDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E247A; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CContainerRewardHeroDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CContainerRewardHeroDef@@UAEXAAVCPersistContext@@@Z 0x004E8987 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CContainerRewardHeroDef@@UAEXPBVCDefClassBase@@@Z 0x004E249B (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CContainerRewardHeroDef@@UAEKXZ 0x004E2497 (FableWin.pdb name set only: one PDB)
public:
    CContainerRewardHeroDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(12, offsetof(CContainerRewardHeroDef,ObjectFamilies)==0x28);
#endif
#endif
