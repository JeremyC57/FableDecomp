// CTCDivineWrath::OnCreate() -- create a physical obstruction with the parent's radius at the parent's position, let it ignore the parent, and keep it in PObstruction
// Leaf: ?OnCreate@CTCDivineWrath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078F4D0, length 193 bytes.
// Callees: CBaseIntelligentPointer constructor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / destructor 0x00A01C10, CThing::GetPos 0x004C73D0,
//          CTCDPhysicalObstruction::Create 0x007FD4B0, std::vector<CIntelligentPointer<CThing> >::push_back 0x004AD520.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_SCORPION_KING_ACTIVATE_PASS30   // the GetTCDriver<CTCDPhysicalObstruction> copy takes the size-mode body of its home 0x007890EA
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDPhysicalObstruction.h"
#include "engine/CTCDivineWrath.h"

void CTCDivineWrath::OnCreate()
{
    const C3DVector& position = ParentThing->GetPos();
    CThing* obstruction = CTCDPhysicalObstruction::Create(position, position, ParentThing->GetPhysicsTC()->Radius);
    if (IS_THING_ALIVE(obstruction)) {
        CTCDPhysicalObstruction* ptcd_obstruction;
        obstruction->GetTCDriver(&ptcd_obstruction);
        ptcd_obstruction->ThingsToIgnoreObstruction.push_back(ParentThing);
        PObstruction = obstruction;
    }
}
