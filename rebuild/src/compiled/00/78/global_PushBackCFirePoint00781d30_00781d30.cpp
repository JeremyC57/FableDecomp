// Leaf: ?push_back@?$vector@VCFirePoint@NFire@@V?$allocator@VCFirePoint@NFire@@@std@@@std@@QAEXABVCFirePoint@NFire@@@Z
// CRetailVector_CFirePoint::push_back(const CFirePoint*) -- placement-copy at `last` when there is room (44-byte elements, copy ctor @ 0x007813D0), else InsertGrow @ 0x00781A80
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00781D30, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call CFirePoint::CFirePoint(const CFirePoint&) ; S: add dword ptr [esi+4],0x2c ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call InsertGrow ; pop esi ; ret 4
// Retail vector push_back for 44-byte elements {first, last, end}: with spare capacity the element
// is copy-constructed in place at `last` (placement new, hence the null test) through the
// out-of-line copy constructor @ 0x007813D0 and `last` advances; when full, the reallocating
// insert @ 0x00781A80 is called for one element with `noTail` set. Its third argument is a
// const reference to an empty tag object (Dinkumware-style iterator category): the compiler homes
// that 1-byte temporary in this function's dead argument slot, which is the address retail pushes.
// The element type is named from the copy constructor's label when unique. One of 11 bodies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NFIRE_CFIREPOINT_COPY_DECL_ONE
#include "engine/NFire_CFirePoint.h"
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // 0x00781A80
#include "stlport/fable_containers.h"
template void std::vector<NFire::CFirePoint>::push_back(const NFire::CFirePoint&);
