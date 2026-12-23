// CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase*, const vector<C3DVector>&) -- combat action with the SWORD_SWING sound pair (action code 250), copies the movement points, UsePreviousPoint = true, empty end-action pointer
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009533E0, length 119 bytes, `ret 8`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair (__fastcall) @ 0x008561A0,
//          CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCharString::~CCharString @ 0x0099EAE0, the out-of-line copy constructor of the 12-byte retail
//          vector<C3DVector> @ 0x006F0810 (landed CBasicShape model). Own vtable 0x01293A7C.
// Shape: base call as in the landed SnapDragon family (implicit literal temporary, hidden-pointer CSoundPair); the
//   vtable store is scheduled between the vector-copy argument push and the copy call; then the initialisers in
//   declaration order: UsePreviousPoint byte 1, and the CCountedPointer's inline constructor zeroing Data/Info from
//   one zero register.
// Layout: engine/CCreatureAction_DragonTakeOffIntoFlying.h is the PDB build (base 0x12c, 16-byte vectors): the retail
//   base is 0x114 and the vector 12 bytes, so MovementPoints sits at +0x138, UsePreviousPoint at +0x144 and the
//   PEndAction counted pointer at +0x148 here (the Dest/StartPos/PreviousPoint vectors at +0x114..+0x137 are untouched).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CThingCreatureBase;
class CCreatureActionBase;
#include "engine/CCountedPointer.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;


class CSoundPair { public:                         // user constructor: the 8-byte result comes back through the hidden pointer
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};


#include "engine/C3DVector.h"

template <class T>
struct CRetailVector {                      // VC6-era Dinkumware vector: first / last / end (12 bytes)
    T* first;
    T* last;
    T* end;
    CRetailVector(const CRetailVector& other);          // 0x006F0810 (out of line)
};



class CCreatureAction_DragonTakeOffIntoFlying : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsMovementUsingPhysics() const;
 public:   // vtable 0x01293A7C
    C3DVector Dest;                                       // +0x114
    C3DVector StartPos;                                   // +0x120
    C3DVector PreviousPoint;                              // +0x12c
    CRetailVector<C3DVector> MovementPoints;              // +0x138
    unsigned char UsePreviousPoint;                       // +0x144
    CCountedPointer<CCreatureActionBase> PEndAction;      // +0x148
    CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase* owner, const CRetailVector<C3DVector>& points);
};

CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase* owner, const CRetailVector<C3DVector>& points)
    : CCombatActionBase(*owner, 250, GetSoundPair(*owner, "SWORD_SWING"))
    , MovementPoints(points)
    , UsePreviousPoint(1)
    , PEndAction()
{
}