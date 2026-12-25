// CTCKraken::~CTCKraken() -- destroys the two lists, the five pointers and the definition pointer in reverse order, then the base class
// Leaf: ??1CTCKraken@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1437, 88 bytes; its only caller is the deleting destructor 0x004E141B (slot 0 of the class table 0x01241B94 of CTCKraken).
// Callees: ~_List_base<CIntelligentPointer<CThing> > 0x004B8940 (x2), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (x5), CTCBase::~CTCBase 0x00686830 (tail jump).
// Shape: all three PDBs mark the destructor as compiler-generated: no vptr store. Compiled for size.
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#define FABLE_RETAIL_CTCKRAKEN_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
#include "engine/CTCKraken.h"
namespace {
void DestroyOne(CTCKraken* object)   // scaffolding, not retail: makes the compiler write the implicit destructor
{
    object->CTCKraken::~CTCKraken();
}
}
