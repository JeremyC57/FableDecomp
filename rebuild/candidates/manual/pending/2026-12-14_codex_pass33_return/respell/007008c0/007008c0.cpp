// Leaf: ?ClearOpinionSource@COpinionReactionManager@@QAEXAAVCThing@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_OPINION_SOURCE_POP_PASS33
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

void COpinionReactionManager::ClearOpinionSource(CThing& thing, bool popOneDef)
{
    if (thing.HasTC(TCI_OPINION_SOURCE)) {
        CTCOpinionSource& source = static_cast<CTCOpinionSource&>(thing.GetTC(TCI_OPINION_SOURCE));
        if (!popOneDef || (source.PopCurrentSourceDef(), source.IsClearOfDefs()))
            thing.RemoveTC(TCI_OPINION_SOURCE);
    }
    if (&thing == PThingOpinionSource.Get())
        PThingOpinionSource.Set(0);
}
