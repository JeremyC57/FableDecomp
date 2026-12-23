// CAIStateGroup_MinionReactToCriminal::`scalar deleting destructor' (free __fastcall stand-in, unchanged leaf) -- the implicit
//   ~CAIStateGroup_MinionReactToCriminal, then operator delete when bit 0 of flags is set; returns this.
// NF472 (0x008FD288 stand-in binder 0x008FECEC, callee-only respell): the call at +3 (retail 0x008FECD3 -> 0x008FECEC) now names the real implicit
//   destructor ??1CAIStateGroup_MinionReactToCriminal@@UAE@XZ on the shared retail class (engine/CAIStateGroup_MinionReactToCriminal.h; Ego_r /
//   FableWin type records flag ~CAIStateGroup_MinionReactToCriminal compiler-generated), not the free stand-in CAIStateGroup_MinionReactToCriminal_Destruct.
//   VC7.1 emits that destructor here as a pick-any COMDAT byte- and relocation-equal to retail 0x008FECEC (PHome +0x1C, PHero +0x14, then
//   ~CAIStateGroupBase 0x008FD288).
// Leaf: ??_GCAIStateGroup_MinionReactToCriminal@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CAIStateGroup_MinionReactToCriminal_ScalarDeletingDestructor@@YIPAXPAXHI@Z).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
class CThingAICreature; class CWorld;
#pragma optimize("s", on)
class CAIStateGroup_MinionReactToCriminal : public CAIStateGroupBase {
public:
    virtual ~CAIStateGroup_MinionReactToCriminal();
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual bool IsRunnable();
    virtual bool IsStillValid() const;
    virtual void OnActivate();
    virtual void Update();
    virtual void OnReplace();
private:
};

 CAIStateGroup_MinionReactToCriminal* Make_008fecd0() { return new CAIStateGroup_MinionReactToCriminal; }          // scaffolding: writes the table and with it this function
