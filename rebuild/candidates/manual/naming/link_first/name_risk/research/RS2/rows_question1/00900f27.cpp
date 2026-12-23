// CAIStateGroup_RangedCombatUsePreferredFirePoint::`scalar deleting destructor' (free __fastcall stand-in, unchanged leaf) -- the implicit ~CAIStateGroup_RangedCombatUsePreferredFirePoint, then
//   operator delete when bit 0 of flags is set; returns this.
// NF471 (T3 nf303 0x008FD288, callee-only respell, ruling r470a): the call at +3 (retail 0x00900F2A -> 0x00900F43) now names the real implicit
//   destructor ??1CAIStateGroup_RangedCombatUsePreferredFirePoint@@UAE@XZ on the shared retail class (engine/CAIStateGroup_RangedCombatUsePreferredFirePoint.h, its add-only members view
//   FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_MEMBERS_ONLY: the full view's STLport include would add /DEFAULTLIB:"libcp"; Ego_r / FableWin type records flag
//   ~CAIStateGroup_RangedCombatUsePreferredFirePoint compiler-generated), not the free stand-in CAIStateGroup_RangedCombatUsePreferredFirePoint_Destruct. VC7.1 emits that destructor here as a
//   pick-any COMDAT byte- and relocation-equal to retail 0x00900F43 (PFirePoint +0x1c, PEnemy +0x14, then ~CAIStateGroupBase 0x008FD288).
// Leaf: ??_GCAIStateGroup_RangedCombatUsePreferredFirePoint@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_RangedCombatUsePreferredFirePoint_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
enum EAIStateGroupType;
#pragma optimize("s", on)
class CAIStateGroup_RangedCombatUsePreferredFirePoint : public CAIStateGroupBase {
public:
    virtual ~CAIStateGroup_RangedCombatUsePreferredFirePoint();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual EAIStateGroupType GetStateGroupType() const;
private:
};

 CAIStateGroup_RangedCombatUsePreferredFirePoint* Make_00900f27() { return new CAIStateGroup_RangedCombatUsePreferredFirePoint; }          // scaffolding: writes the table and with it this function
