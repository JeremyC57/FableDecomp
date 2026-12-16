// CAIStateGroup_MazeBase::`scalar deleting destructor' (free __fastcall stand-in, unchanged leaf) -- the implicit ~CAIStateGroup_MazeBase, then
//   operator delete when bit 0 of flags is set; returns this.
// Leaf: ?CAIStateGroup_MazeBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900744, 28 bytes: call 0x008FDF0F (~CAIStateGroup_MazeBase) at +3, the flag test, operator delete
//   0x00BFE9BC, `ret 4`. Slot 0 of CAIStateGroup_MazeBase's vftable 0x0128C1AC (RTTI); Ego_r ai_brain_tables.obj proc 315, Ego_d
//   ??_GCAIStateGroup_MazeBase@@UAEPAXI@Z. The self stays the stand-in until its E1 thin row (PLAN3 E1).
// Kit N1_MZB (callee-only respell, the NF471 / r470a shape of the pre-N1_E1C 0x009000F2): the call at +3 now names the real implicit destructor
//   ??1CAIStateGroup_MazeBase@@UAE@XZ on the shared header (engine/CAIStateGroup_MazeBase.h, FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL with
//   the PASS29 CIntelligentPointer<CThing> member), not the free stand-in CAIStateGroup_MazeBase_Destruct. Both PDBs list
//   ~CAIStateGroup_MazeBase in ai_brain_tables.obj (Ego_r proc 33, 27 B; FableWin Debug proc 644) and the class declares no destructor, so it
//   is implicit: VC7.1 emits it here as a pick-any COMDAT byte- and relocation-equal to retail 0x008FDF0F (PTargetThing +0x14, then
//   ~CAIStateGroupBase 0x008FD288), which is an Option S thin row of this translation unit.
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
class CThing; class CWorld; class CThingAICreature; class CThingObject; class CThingCreatureBase; class CCreatureActionBase;
#include "engine/CAIStateGroupBase.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_MazeBase.h"
void* __fastcall CAIStateGroup_MazeBase_ScalarDeletingDestructor(void* stateGroup, int, unsigned int flags)
{
    static_cast<CAIStateGroup_MazeBase*>(stateGroup)->CAIStateGroup_MazeBase::~CAIStateGroup_MazeBase();
    if (flags & 1)
        operator delete(stateGroup);
    return stateGroup;
}
