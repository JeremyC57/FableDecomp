// CGameScriptThing::IsOpenDoor() const -- whether this live thing is a door that stands open and is neither opening nor closing
// Leaf: ?IsOpenDoor@CGameScriptThing@@UBE_NXZ
// Class table 0x012852CC, slot 64. Retail: Fable.exe 0x008D0820, thiscall. Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the const lower bound of the
//   component map 0x004365B0 (component 0x26, CTCDoor).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_ISOPEN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CTCDoor.h"

bool CGameScriptThing::IsOpenDoor() const
{
    if (IS_THING_ALIVE(PThing)) {
        const CTCDoor* door;
        if (PThing->PeekTC(&door))
            return door->IsOpen();
    }
    return false;
}
