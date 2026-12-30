// Leaf: ??1CTCDummyVillager@@UAE@XZ
// CTCDummyVillager::~CTCDummyVillager() -- implicit destructor: members at +0x30, +0x20, +0x10 destroyed out of line, the +0 member by tail call
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730440, oracle length 35 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x30] ; call CMember_00a01c10::~CMember_00a01c10 ; lea ecx,[esi+0x20] ; call CMember_00a01c10::~CMember_00a01c10 ; lea ecx,[esi+0x10] ; call CMember_00a01c10::~CMember_00a01c10 ; mov ecx,esi ; pop esi ; jmp CMember_00686830::~CMember_00686830
// Implicit (compiler-generated) destructor of a non-polymorphic aggregate: members are destroyed
// in reverse declaration order through their out-of-line destructors and the first member's
// destructor (@ 0x00686830) is reached by tail call. Member types are named from the destructor
// labels when unique, else by the destructor address. The manifest label (`_Dest_val<...>` /
// `~allocator<CMacro>,CMacro>`) is propagated. One of 13 bodies of this shape.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_CTCDUMMYVILLAGER_IMPLICIT_DTOR_ONE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCDummyVillager.h"

// A call by name makes the compiler write the implicit destructor.
namespace {
void DestroyOne(CTCDummyVillager* villager) { villager->CTCDummyVillager::~CTCDummyVillager(); }
}
