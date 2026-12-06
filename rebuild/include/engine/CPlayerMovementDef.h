#ifndef FABLE_ENGINE_CPLAYERMOVEMENTDEF_H
#define FABLE_ENGINE_CPLAYERMOVEMENTDEF_H
// New header (chunk Q9, row 0x006AB430 CThingPlayerCreature::GetMovementBandTypeFromJoytickMagnitude): the hero's movement def.
// RTTI .?AVCPlayerMovementDef@@ : CParentDefClassBase (ghidra_out/rtti_bases.tsv). Members: Ego_r.pdb CPlayerMovementDef
// (struct_layouts_egor.tsv, 128 bytes, all scalar) after the retail CParentDefClassBase (0x39, padded to 0x3C): Ego_r +0x40 .. +0x7C
// sit 4 lower in retail. Checked against retail 0x006AB430: JoystickMovementStationaryBand `fcomp [ecx+3Ch]` (0x006AB4B1),
// SlowBand [esi+40h], WalkingBand [ecx+44h], JoggingBand [esi+48h].
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
class CPlayerMovementDef : public CParentDefClassBase {
public:
    float JoystickMovementStationaryBand;                                // +0x3c
    float JoystickMovementSlowBand;                                      // +0x40
    float JoystickMovementWalkingBand;                                   // +0x44
    float JoystickMovementJoggingBand;                                   // +0x48
    float MinRequiredAngleFor180;                                        // +0x4c
    float SecondsToStoreLastMovementFor;                                 // +0x50
    long  NoMovementFramesToCheckFor180;                                 // +0x54
    long  NoMovementFramesToCheckFor180PriorStraightLine;                // +0x58
    float MinNoRunSecondsForSkidHaltMove;                                // +0x5c
    long  NoRunningFramesToPreventSkidHalt;                              // +0x60
    float MaxAllowedAngleChangeForSkidHalt;                              // +0x64
    float MaxTurnSpeed;                                                  // +0x68
    float MaxTurnSpeedHeavyWeapon;                                       // +0x6c
    float LeanAngleTurnFactor;                                           // +0x70
    float LeanAngleLimitAngle;                                           // +0x74
    float LeanAngleStepPerFrame;                                         // +0x78
#ifdef FABLE_RETAIL_CPLAYERMOVEMENTDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CPlayerMovementDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CPLAYERMOVEMENTDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00459611: ?GetSizeofClass@CPlayerMovementDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CPLAYERMOVEMENTDEF_COPY_DECLS
    // Opt-in (NF337, 2026-11-24): declarations only, no layout change, for CPlayerMovementDef::Copy 0x004628CB, which tail-calls the out-of-line
    // operator= (retail `jmp` 0x004628D0). ?Copy@CPlayerMovementDef@@UAEXPBVCDefClassBase@@@Z is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at 0x004628CB (slot 19; it overrides CDefClassBase::Copy: clang override probe, made-up-name
    // control fails); ??4CPlayerMovementDef@@QAEAAV0@ABV0@@Z (Ego_r.pdb + FableWin.pdb) is the operator= at 0x004628D0.
public:
    virtual void Copy(const CDefClassBase*);
    CPlayerMovementDef& operator=(const CPlayerMovementDef&);
#endif
#ifdef FABLE_RETAIL_CPLAYERMOVEMENTDEF_DEF_VIRTUALS
    // Opt-in (agent DEF5, 2026-12-06, row 0x00462945 CPlayerMovementDef::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is
    // declared: Ego_r.pdb and FableWin.pdb type records mark CPlayerMovementDef's default ctor compiler-generated, so the class keeps the implicit one.
    // CDefClassBase pure-virtual overrides that both PDBs' CPlayerMovementDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CPlayerMovementDef@@UAEXAAVCPersistContext@@@Z 0x00459615 (Ego_r.pdb + FableWin.pdb)
public:
    virtual void Transfer(CPersistContext&);
#endif
};
FABLE_STATIC_ASSERT_AT(30, offsetof(CPlayerMovementDef, JoystickMovementStationaryBand) == 0x3c);
FABLE_STATIC_ASSERT_AT(31, offsetof(CPlayerMovementDef, JoystickMovementJoggingBand) == 0x48);
FABLE_STATIC_ASSERT_AT(32, sizeof(CPlayerMovementDef) == 0x7c);
#endif
