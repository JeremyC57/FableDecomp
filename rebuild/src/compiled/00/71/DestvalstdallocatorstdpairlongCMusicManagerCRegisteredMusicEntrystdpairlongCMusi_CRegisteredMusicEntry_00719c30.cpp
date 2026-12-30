// Leaf: ??1CCreatureAction_SummonerLightningOrbInto@@UAE@XZ

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCombatActionBase { public:                       // 0x114 bytes
    virtual ~CCombatActionBase();                       // 0x0062E900
    unsigned char _body[0x110];
};
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_CLASS
#include "engine/CCreatureAction_SummonerLightningOrbInto.h"

// The destructor is the implicit one (no store of the class's own function table in the retail bytes); a call by name makes the compiler write it.
namespace {
void DestroyOne(CCreatureAction_SummonerLightningOrbInto* action) { action->CCreatureAction_SummonerLightningOrbInto::~CCreatureAction_SummonerLightningOrbInto(); }
}
