// CTCCoopSpirit::GetScore() const -- the score of the spirit (Score, +0x10).
// Leaf: ?GetScore@CTCCoopSpirit@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066FB20. Name: Ego_r.pdb and FableWin.pdb; the row stood before as CWorld::DrawGetEnvironment, a label
//   carried over from a function with the same bytes.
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

long CTCCoopSpirit::GetScore() const
{
    return Score;
}
