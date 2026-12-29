// CTCCoopSpirit::AddExperience(long) -- adds to the score of the spirit (Score, +0x10).
// Leaf: ?AddExperience@CTCCoopSpirit@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066FB00. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOOPSPIRIT_INTERFACE
#define FABLE_RETAIL_CTCCOOPSPIRIT_SCORE_MOVEMENT_DECL
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCCoopSpirit.h"

void CTCCoopSpirit::AddExperience(long amount)
{
    Score += amount;
}
