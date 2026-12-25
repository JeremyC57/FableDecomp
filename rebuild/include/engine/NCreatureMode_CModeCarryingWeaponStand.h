#ifndef FABLE_ENGINE_NCREATUREMODE_CMODECARRYINGWEAPONSTAND_H
#define FABLE_ENGINE_NCREATUREMODE_CMODECARRYINGWEAPONSTAND_H
// NCreatureMode::CModeCarryingWeaponStand (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x012856E4; names Ego_r.pdb + FableWin.pdb + Ego_d.pdb.
// Also here: its base NCreatureMode::CModeCarryingStandBase, shared by the modes that carry something (CModeCarryingPlateStand too). Evidence: RTTI of
// Fable.exe (CModeCarryingWeaponStand and CModeCarryingPlateStand : CModeCarryingStandBase : CModeStandBase : CModeBase); its class table 0x01267400 has 13
// slots, slot 12 is _purecall; Ego_r.pdb class record: sizeof 0x68, no members of its own; the three functions with a body have these names in the PDBs.
// Layout: Ego_r.pdb (no STL container, so the offsets are retail's), sizeof 0x74. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's 13 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeCarryingStandBase : public CModeStandBase {                    // table 0x01267400
public:
    CModeCarryingStandBase(CThing& thing) : CModeStandBase(thing) { }    // expanded in 0x008D7C20; own copy 0x0073D980
    virtual void FrameUpdate();                                          // slot 3, 0x008D88A0
    virtual void OnDeactivate();                                         // slot 6, 0x008D8960
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;           // slot 9, 0x0073D9A0
protected:
    virtual long GetHoldingAnimIndex() const = 0;                        // slot 12 (_purecall in 0x01267400)
};
class CModeCarryingWeaponStand : public CModeCarryingStandBase {
public:
    CModeCarryingWeaponStand(CThing& thing);                             // 0x008D7C20
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);   // 0x0073A0A0
    virtual unsigned long GetType() const;                               // slot 1, 0x008E35D0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008E35E0
    virtual void OnActivate();                                           // slot 5, 0x008D87C0
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;           // slot 9, 0x008E35F0
protected:
    virtual long GetHoldingAnimIndex() const;                            // slot 12, 0x008E3600
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeCarryingWeaponStand) == 0x74);
#endif
