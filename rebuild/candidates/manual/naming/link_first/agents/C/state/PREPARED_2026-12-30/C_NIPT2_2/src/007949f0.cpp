// Leaf: ?OnCreate@CTCUnholyPower@@UAEXXZ
// CTCUnholyPower::OnCreate() -- raise a physical barrier on the owner's position, register the owner with the barrier's driver and keep the barrier as PObstruction
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007949F0, length 193 bytes (+ int3 padding), plain `ret`.
//         CTCUnholyPower vtable 0x0126BFDC slot 4 (the catalog label "CTCDivineWrath::OnCreate" is propagated).
// Callees: CThing::GetPos @ 0x004C73D0, the barrier factory (__fastcall start, end, radius) @ 0x007FD4B0,
//          CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor @ 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10
//          (CIntelligentPointer<CThing> vtable 0x01238C6C), vector<CIntelligentPointer<CThing>>::push_back @ 0x004AD520.
// Shape: the position is a named reference (GetPos runs before the radius load), the radius is read
//        through GetPhysicsTC() in place; the driver is a named local taken before the temporary, read by the
//        inline cached-component accessor (interface 0xED = bitset word 7 bit 13, PTCDriver at retail +0x5C) that leaves
//        its result unset when the bit is clear; both intelligent-pointer temporaries share the accessor's frame word.
// Layout: retail CThing PTCDriver +0x5C, PhysicsTC +0x60 (PDB +0x6C/+0x70); retail CTCUnholyPower::PObstruction +0xC8
//         (PDB +0xD4: two 12-byte STLport containers and the 4-byte-short timer above it).
// The class, its base CTCBase and every member stand in the shared headers; OnCreate is virtual there (the Ego_r / FableWin
// U spelling of the name).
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
#define FABLE_RETAIL_SCORPION_KING_ACTIVATE_PASS30
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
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
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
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
#include "engine/CTCUnholyPower.h"

void CTCUnholyPower::OnCreate()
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
