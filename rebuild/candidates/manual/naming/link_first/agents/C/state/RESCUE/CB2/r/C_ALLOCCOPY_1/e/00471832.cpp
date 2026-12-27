// CAnimationSet::operator=(const CAnimationSet&) -- the vector map of the animations first (its vector through vector<pair<unsigned long, CAnimationEntry> >::operator= 0x00471865, then Dirty), then the four defaults
// Leaf: ??4CAnimationSet
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00471832, oracle length 51 bytes, `ret 4`.
// Identity: the landed caller CAppearanceDef::operator= 0x004717C7 calls it on the member Animation; compiler generated in Ego_r.pdb.
// Retail bytes:  push esi ; push edi ; mov edi,[esp+0Ch] ; push edi ; mov esi,ecx ; call 0x00471865 ; mov al,[edi+0xd] ; mov [esi+0xd],al ; then +0x10, +0x14, +0x18 and +0x1c as dwords
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- retail expands the assignment of the vector map here; without the flag (and up to S15) the compiler calls it.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
void AssignCAnimationSet(CAnimationSet& to, const CAnimationSet& from)   // emission helper, not a retail function
{
    to = from;
}
