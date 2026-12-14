// Leaf: ?HasEnemyBeenKnockedDown@CAIStateGroup_MazeBase@@IAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#include "engine/CThing.h"
#include "engine/CAIStateGroup_MazeBase.h"
#include "engine/NCreatureMode.h"

bool CAIStateGroup_MazeBase::HasEnemyBeenKnockedDown()
{
    if (NCreatureMode::IsKnockedDown(*PTargetThing)) return true;
    return false;
}
