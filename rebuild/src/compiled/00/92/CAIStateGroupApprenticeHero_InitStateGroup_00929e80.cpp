// Leaf: ?InitStateGroup@CAIStateGroup_ApprenticeHero@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `S` replaced by the shared header
//   engine/CAIStateGroup_ApprenticeHero.h (declaration line 47, virtual, opt-in FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@S@@QAEXHH@Z. Fields by offset: f14 -> NextFramePractice, f18 -> PDummy, f20 -> PracticeOpponent, b2d -> Critical.
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#include "engine/CAIStateGroup_ApprenticeHero.h"
void CAIStateGroup_ApprenticeHero::InitStateGroup(const CWorld & world, CThingAICreature & creature)
{ this->NextFramePractice=0; this->PDummy=0; this->PracticeOpponent=0; this->Critical=0; }