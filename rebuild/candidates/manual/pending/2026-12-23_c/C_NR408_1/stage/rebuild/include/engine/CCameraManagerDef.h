#ifndef FABLE_ENGINE_CCAMERAMANAGERDEF_H
#define FABLE_ENGINE_CCAMERAMANAGERDEF_H

#ifdef FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"

class CCameraManagerDef : public CParentDefClassBase {
public:
    std::vector<long> CameraList;
    std::vector<long> SpecialityCameraList;
    long InitialMode;
    long ZTargetMode;
    long ProjectileWeaponMode;
    float BaseHeightToKeepAboveFlatLandscape;
    float BaseHeightToKeepAboveWater;
    float MaxHeightRelativeToGround;
    float MaxHeightStepForPointAcceptance;
    float AngleBetweenGroundNormalAndVerticalForLandscapeToBeConsideredNotFlat;
#ifdef FABLE_RETAIL_CCAMERAMANAGERDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x0045D562 CCameraManagerDef::Alloc): the static allocator ?Alloc@CCameraManagerDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CCAMERAMANAGERDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x0045D562 CCameraManagerDef::Alloc): declarations only, no layout change.
    // ??0CCameraManagerDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00456795; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CCameraManagerDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CCameraManagerDef@@UAEXAAVCPersistContext@@@Z 0x0046A0B0 (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CCameraManagerDef@@UAEXPBVCDefClassBase@@@Z 0x0045D500 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CCameraManagerDef@@UAEKXZ 0x004567BB (FableWin.pdb name set only: one PDB)
public:
    CCameraManagerDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CCAMERAMANAGERDEF_ASSIGN_DECL
    // Opt-in (row 0x0045D500 CCameraManagerDef::Copy): operator= has its own function in Fable.exe, 0x0045D505, and Copy jumps to it. Declaration only.
public:
    virtual void Copy(const CDefClassBase*);
    CCameraManagerDef& operator=(const CCameraManagerDef&);
#endif
};

FABLE_STATIC_ASSERT_AT(22, offsetof(CCameraManagerDef, BaseHeightToKeepAboveFlatLandscape) == 0x60);
FABLE_STATIC_ASSERT_AT(23, offsetof(CCameraManagerDef, AngleBetweenGroundNormalAndVerticalForLandscapeToBeConsideredNotFlat) == 0x70);
FABLE_STATIC_ASSERT_AT(24, sizeof(CCameraManagerDef) == 0x74);
#endif
#endif
