// Leaf: ??0CCardDef@@QAE@XZ
// CCardDef::CCardDef() -- CResource base, the inlined abstract def base (index 0, 3-bit flags cleared), the inlined abstract card base (id -1, empty attitude vector, flag cleared), then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D7A00, length 51 bytes.
// Callees: CResource::CResource @ 0x009FBEC0.
// Vtable 0x01243A44 = CCardDef (rtti-vtables.tsv); the manifest label CBlurredAttitudesDef is a
// propagated name. The dword at +0x1c and the low three bits of the byte at +0x24 are cleared by
// the inlined intermediate def base (abstract, `__declspec(novtable)`, same shape as the landed
// CAIScratchpadDef constructor). The class is packed: a CDefString at +0x25 (-1, an immediate
// store), the 12-byte vector at +0x29 and the byte at +0x36 are zeroed from one register, and the
// vtable store comes LAST: every member belongs to a second abstract (`novtable`) base whose inlined
// constructor is a scheduling region of its own, so the most-derived class's vtable store cannot
// move above it (a member list on the vtable-owning class puts the store before the -1).
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCARDDEF_CTOR_PASS29
#define FABLE_RETAIL_CCARDDEF_COPY_EMISSION_PASS33
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CCardDef.h"

#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail. Never called. VC7.1 writes the deleting destructor with the setting of the first function that uses the class table;
// the one of Fable.exe is written for size.
CCardDef* FirstUse(const CCardDef& other) { return new CCardDef(other); }
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceConstructor() { return new CCardDef(); }
}
