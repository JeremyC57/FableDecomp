// CTCCarrying::~CTCCarrying() -- destroys the list of the primary slot and the carry slots, then the base class
// Leaf: ??1CTCCarrying@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E74F8, 27 bytes; its only caller is the deleting destructor 0x004E74DC (slot 0 of the class table 0x012433F4 of CTCCarrying).
// Callees: ~_List_base<CIntelligentPointer<CThing> > 0x004B8940, the destructor of the map of carry slots 0x004E34EC, CTCBase::~CTCBase 0x00686830 (tail jump).
// Shape: all three PDBs mark the destructor as compiler-generated: no vptr store. Compiled for size.
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_VT_CTCCARRYING
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
namespace {
void DestroyOne(CTCCarrying* object)   // scaffolding, not retail: makes the compiler write the implicit destructor
{
    object->CTCCarrying::~CTCCarrying();
}
}
#pragma optimize("", on)   // the copies of the vector destructors get the setting that Fable.exe has for them; the functions above are not affected
