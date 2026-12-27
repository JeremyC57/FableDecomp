// CTCDivineWrath::~CTCDivineWrath() -- brings back the default theme of the environment when the spell is not finished, kills a living obstruction, then the members
// Leaf: ??1CTCDivineWrath@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078F5A0, 316 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::GetWorld 0x00686A70, CEnvironment::TransitionToDefaultThemeAllChannels 0x006B3950, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill
//   0x004C9B80, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, free 0x00BFEA14, CTCBase::~CTCBase 0x00686830.
// Class table: 0x0126BE84.
// Unit: the file also has 0x007934D0, as in Fable.exe.
#define FABLE_RETAIL_CWILLBUTTONHELPERTIMER_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_DEFAULTTHEME
#define FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/ThingAlive.h"

CTCDivineWrath::~CTCDivineWrath()
{
    if (!Finished)
        GetWorld().GetEnvironment().TransitionToDefaultThemeAllChannels(2, 0.001f);
    if (IS_THING_ALIVE(PObstruction))
        PObstruction->Kill(true);
}
