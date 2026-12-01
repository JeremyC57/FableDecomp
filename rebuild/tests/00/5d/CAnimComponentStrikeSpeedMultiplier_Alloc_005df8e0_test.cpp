// Test for CAnimComponentStrikeSpeedMultiplier::Alloc @ 0x005DF8E0 (wfb1 2026-12-01): a fresh component of the same class (the same vtable as
// the prototype), reference count 1, distinct from the prototype. The class comes from engine/CAnimComponentStrikeSpeedMultiplier.h; the
// other virtuals are local stubs so the vtable links, and Alloc is the row's body.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include <stdio.h>
#include "fable_string.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"
void CIVCountedPointeeBase::Delete() const { }
EAnimComponent CAnimComponentStrikeSpeedMultiplier::GetType() const { return ANIM_COMPONENT_STRIKE_SPEED_MULTIPLIER; }
bool CAnimComponentStrikeSpeedMultiplier::Initialise(CPersistContext&, const CCharString&) { return true; }
CAnimComponentBase* CAnimComponentStrikeSpeedMultiplier::Clone() const { return 0; }
void CAnimComponentStrikeSpeedMultiplier::TransferBinaryIn(CMemoryDataInputStream&) { }
void CAnimComponentStrikeSpeedMultiplier::TransferBinaryOut(CDataOutputStream&) const { }
void CAnimComponentStrikeSpeedMultiplier::SetDefaultValue() { AnimationSpeedMultiplier = 0.0f; }
CAnimComponentBase* CAnimComponentStrikeSpeedMultiplier::Alloc() const
{
    return new CAnimComponentStrikeSpeedMultiplier;
}
int main()
{
    CAnimComponentStrikeSpeedMultiplier prototype;
    CAnimComponentBase* made = prototype.Alloc();
    int ok = made != 0 && made != &prototype
          && *reinterpret_cast<void**>(made) == *reinterpret_cast<void**>(&prototype)
          && reinterpret_cast<long*>(made)[1] == 1
          && made->GetType() == ANIM_COMPONENT_STRIKE_SPEED_MULTIPLIER;
    if (ok) printf("BEHAVIOR_PASS\n");
    else printf("BEHAVIOR_FAIL\n");
    return 0;
}
