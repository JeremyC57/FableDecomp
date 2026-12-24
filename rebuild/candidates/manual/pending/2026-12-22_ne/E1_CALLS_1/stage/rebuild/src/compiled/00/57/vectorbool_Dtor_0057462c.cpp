// Leaf: ?Dtor@@YIXPAUS@@@Z

#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
#include "engine/CTCInventoryExperience.h"
struct S { char pad[0x204]; int f204; };
void __fastcall Dtor(S* self){ self->f204 = 1; ((CTCInventoryExperience*)self)->ProcessExperienceAction(); }