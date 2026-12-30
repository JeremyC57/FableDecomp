// CTCGhostSword::SetAICast(long level) -- an AI casts the spell at this level
// Leaf: ?SetAICast@CTCGhostSword@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C5440. SpellLevel is +0x3c.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTCGHOSTSWORD
#define FABLE_RETAIL_CTCGHOSTSWORD_FRAME
#define FABLE_RETAIL_CTCGHOSTSWORD_CAST_SETTERS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCGhostSword.h"

void CTCGhostSword::SetAICast(long level)
{
    SpellLevel = level;
}
