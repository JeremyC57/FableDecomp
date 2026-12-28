#ifndef FABLE_ENGINE_CTCUSERACTIONPOINTBASE_H
#define FABLE_ENGINE_CTCUSERACTIONPOINTBASE_H
// New shared header (chunk 2029, row 0x00915B60 CAIStateGroup_MoveGoodsBase::PlaceGoods), opt-in FABLE_RETAIL_CTCUSERACTIONPOINTBASE:
// the retail CTCUserActionPointBase over FABLE_RETAIL_CTCBASE (RTTI .?AVCTCUserActionPointBase@@ : CTCBase) and its single-user
// derived component CTCSingleUserActionPoints (RTTI : CTCUserActionPointBase). Members are not modelled; only what the rows call, with
// the Ego_r.pdb / FableWin.pdb spellings: ?GetFreeActionPoint@CTCUserActionPointBase@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ@Z
// (out of line at 0x007FEDE0; 0x00915C84 pushes &index, &rh_set, &position, the creature) and
// ?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z (0x007FEF40). FableWin.pdb ??$GetTC@VCTCSingleUserActionPoints@@@CThing@@ and
// ?StatGetInterfaceType@CTCSingleUserActionPoints@@SI?AW4ETCInterfaceType@@XZ: TCI_SINGLE_USER_ACTION_POINTS (45; retail tests bit 13 of
// the +0x24 bitset word and looks up key 0x2D). (engine/campfire_types.h carries a generated declaration list of the same class for its
// own TU; do not include both.)
#ifdef FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#ifdef FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#endif
class CThing;
class C3DVector;
class CRightHandedSet;
class CTCUserActionPointBase : public CTCBase {
public:
#ifdef FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
    explicit CTCUserActionPointBase(CThing& thing);
#endif
    bool GetFreeActionPoint(CThing& thing, C3DVector& position, CRightHandedSet& rh_set, long& index);   // 0x007FEDE0
#ifdef FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
    // Ego_r and FableWin const member, out of line at 007FEBF0.
    bool IsActionPointFree() const;
#endif
#ifdef FABLE_RETAIL_CTCUSERACTIONPOINTBASE_POINTSINUSE
    // ?GetNumberOfActionPointsInUse@CTCUserActionPointBase@@QBEJXZ (Ego_r.pdb), out of line at 0x007FEC10.
    long GetNumberOfActionPointsInUse() const;
#endif
#ifdef FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32
    // Slot 28 is pure in the base and implemented by both action-point components.
    virtual bool IsActionPointIndexBlocked(CThing&, C3DVector&, CRightHandedSet&, long) const = 0;
protected:
    void UpdateBlockedActionPoints();
public:
#endif
    void SetActionPointAsFree(long index);                               // 0x007FEF40
#ifdef FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
protected:
    std::vector<long> FreeActionPointIndexes;                            // +0x0c
    std::vector<long> BlockedActionPointIndexes;                         // +0x18
    long          NumberOfActionPoints;                                  // +0x24
    long          FrameOfNextCheck;                                      // +0x28
    CIntelligentPointer<CThing> PThing;                                  // +0x2c
#endif
};
class CTCSingleUserActionPoints : public CTCUserActionPointBase {
public:
#ifdef FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_VTABLE
    // Opt-in (row 0x007FEAF0 IsActionPointIndexBlocked): every virtual function that the class overrides, in the order of its class table
    // 0x01241EAC, with the access of Ego_r.pdb and FableWin.pdb (all public). Declarations only. Needs
    // FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32: the base introduces slot 28.
    virtual void OnCreate();                                             // slot 4, 0x007FE990
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x004E0368
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x004E036C
    virtual bool IsActionPointIndexBlocked(CThing&, C3DVector&, CRightHandedSet&, long) const;   // slot 28, 0x007FEAF0
#elif defined(FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE)
    virtual void OnCreate();
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_SINGLE_USER_ACTION_POINTS; }
#ifdef FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_FACTORY
    // Opt-in (rows 0x004E23E2 0x004E036C 0x004D34DA): the factory of the component and its class name, as in the PDBs.
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004E23E2
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCSingleUserActionPoints", -1); }   // 0x004D34DA
#endif
#ifdef FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
    explicit CTCSingleUserActionPoints(CThing& thing);
#endif

};
#endif
#endif // FABLE_ENGINE_CTCUSERACTIONPOINTBASE_H
