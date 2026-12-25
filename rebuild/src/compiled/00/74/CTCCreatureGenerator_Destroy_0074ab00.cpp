// CTCCreatureGenerator::~CTCCreatureGenerator() -- kills the random particle, takes the created creatures off the region's count, then destroys the members
// Leaf: ??1CTCCreatureGenerator@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074AB00, 375 bytes; called by the deleting destructor 0x0074DD90 (slot 0 of the class table 0x01268C24).
// Name: Ego_r.pdb and FableWin.pdb (a written destructor in both).
// Callees: CThing::Kill 0x004C9B80, CBaseIntelligentPointer 0x00A01B10 0x00A01B50 0x00A01B90 0x00A01C10, ~CCharString 0x0099EAE0,
// list<CIntelligentPointer<CThing> >::clear 0x004B8050, free 0x00BFEA14, ~CTCBase 0x00686830.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCCREATUREGENERATOR
#define FABLE_RETAIL_CTCCREATUREGENERATOR_UNDEAD
#define FABLE_RETAIL_CTCCREATUREGENERATOR_TRIGGERERS
#define FABLE_RETAIL_CTCCREATUREGENERATOR_REGIONCREATIONCOUNT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefIndex.h"
#include "engine/CArray.h"
#include "engine/CThing.h"
#include "engine/CCreatureGeneratorDef.h"
#include "engine/CTCCreatureGenerator.h"

CTCCreatureGenerator::~CTCCreatureGenerator()
{
    if (PRandomParticle.Get() && !PRandomParticle->IsDead()) {
        PRandomParticle->Kill(true);
        PRandomParticle = CIntelligentPointer<CThing>(0);
    }
    PExclusionArea = 0;
    RegionCreationCount -= CreatedCreatures.size();
}
