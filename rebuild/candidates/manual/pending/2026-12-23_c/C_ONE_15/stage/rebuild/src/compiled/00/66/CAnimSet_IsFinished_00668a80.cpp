// CAnimateThing::IsMainAnimFinished() const -- true when the main set holds no animation or its Finished bit (+0x51 & 2) is set
// Leaf: ?IsMainAnimFinished@CAnimateThing@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00668A80 (a COMDAT of the creature TU, called by 0x00665B5A).
// Name: FableWin.pdb 0x01D92820 and Ego_d.pdb. It tests the list at +4 before the bit, as FableWin.exe does there; the IsFinished
//   of the set (FableWin 0x01D92880) tests the bit alone. FableWin's CThingCreatureBase::UpdateAnimation (here 0x00665860) calls it by this name.
// Form: inline (engine/CAnimateThing.h has the body in the class for its other users, which hold pick-any copies); the address below brings out this one.
// Layout: CurrentAnim.MainAnimSet at +0: Anims (vector<short>) +4 / +8, Finished bit +0x51.
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_ISANIMATIONFINISHED
#define FABLE_RETAIL_CANIMATETHING_ISMAINANIMFINISHED_ONE
#include "engine/CAnimateThing.h"

inline bool CAnimateThing::IsMainAnimFinished() const
{
    return CurrentAnim.MainAnimSet.Anims.empty() || CurrentAnim.MainAnimSet.Finished;
}
extern bool (CAnimateThing::* const CAnimateThing_IsMainAnimFinished)() const = &CAnimateThing::IsMainAnimFinished;
