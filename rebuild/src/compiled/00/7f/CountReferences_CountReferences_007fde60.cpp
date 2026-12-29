// CTCAISummon::GetNumberMySummonLimit() const -- how many creatures of its own the summoner may have
// Leaf: ?GetNumberMySummonLimit@CTCAISummon@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FDE60.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCAISUMMON_GETNUMBERMYSUMMONLIMIT
#include "engine/C3DVector.h"
#include "engine/CTCAISummon.h"

long CTCAISummon::GetNumberMySummonLimit() const
{
    return GetSummonDef().MySummonLimit;
}
