// Leaf: CTCTavernGame::KillThing(CThing*)
// Body: thing->Kill(true). Four landed callers (0x007D4DE0, 0x007D5F60, 0x007D8E20, 0x008F20F0) call it with `this` in ecx and the thing on the
//   stack; this is not read. Name: descriptive, no PDB has it (the callers' landed spelling).
#include "engine/CThing.h"
class CTCTavernGame { public:
    void KillThing(CThing* thing);
};
void CTCTavernGame::KillThing(CThing* thing)
{
    thing->Kill(true);
}
