// NCreatureMode::CModeSitBase::CModeSitBase(CThing& thing) -- initialize the sitting mode with no removal action.
// Leaf: ??0CModeSitBase@NCreatureMode@@QAE@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Identity: proven; RTTI NCreatureMode::CModeSitBase vtable0x1285698; PDB CThing& ctor and own chair/floor/bench constructors; CTCCreatureModeManager::CModeBase0x73EAC0, PlayingIdle+32/PRemoveAction+36.
// Base-scope correction: both PDB sets declare ??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z; only this own accepted constructor used the wrong NCreatureMode base scope.
// Layout: no target header; typed base28 and counted-pointer8 preserve observed fields. WeaponBasedFilter is an unused12-byte composite view; IdleCounter is uninitialized.
class CThing {}; class CCreatureActionBase; class CCPPointerInfo;
#include "engine/CCountedPointer.h"
class C3DVector;
class CAnimFilterBase;
class CAnimateThing;
enum EMovementType;
class CTCCreatureModeManager { public: class CModeBase { public:
    virtual ~CModeBase();                                                                      // slot 0  0x00739EE0
    virtual unsigned long GetType() const = 0;                                                 // slot 1
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x00739E40
    virtual void FrameUpdate();                                                                // slot 3  0x0073AC50
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x00739E50
    virtual void OnActivate();                                                                 // slot 5  0x0073AAC0
    virtual void OnDeactivate();                                                               // slot 6  0x00739E60
    virtual float GetMovementSpeed(const C3DVector &, const C3DVector &, EMovementType) const; // slot 7  0x00739E70
    virtual bool IsIdleMode() const;                                                           // slot 8  0x00739E80
    virtual bool IsAllowingPlayerSpecialMovementMoves() const;                                 // slot 9  0x00739E90
    virtual bool IsHoldWeaponWithBothHands() const;                                            // slot 10  0x0073A9F0
    virtual bool IsRemoveOnDeactivate() const;                                                 // slot 11  0x00739EA0
public:  CModeBase(CThing&); CThing* ParentThing; unsigned char WeaponBasedFilter[12]; long FramesBeforeRemovingSelf; bool Active; }; };
namespace NCreatureMode {
class CModeSitBase:public CTCCreatureModeManager::CModeBase {
public:
    virtual ~CModeSitBase();                                                                   // slot 0  0x008E3570, calls 0x008D71D0
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D6AC0
    virtual void FrameUpdate();                                                                // slot 3  0x008D6C80
    virtual void OnActivate();                                                                 // slot 5  0x008D6580
private: public: long IdleCounter; bool PlayingIdle; CCountedPointer<CCreatureActionBase> PRemoveAction; CModeSitBase(CThing&); };
CModeSitBase::CModeSitBase(CThing& thing):CTCCreatureModeManager::CModeBase(thing) { PlayingIdle=false; }
}
