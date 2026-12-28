// CCountedPointer<CAnimationEntry>::DeleteData(void*) -- delete the entry when its last pointer is gone
// Leaf: ?DeleteData@?$CCountedPointer@VCAnimationEntry@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00696560. Name: FableWin.pdb and Ego_r.pdb.
// CCountedPointer<CAnimationEntry>::Reset 0x00696830 and the constructor 0x006967E0 store its address.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#include "engine/CAnimationEntry.h"
#include "engine/CCountedPointer.h"
// Fidelity: scaffolding, not retail. The destructor of the entry, compiled for size as its home 0x00450BBA is; the function below still expands it.
#pragma optimize("s", on)
inline CAnimationEntry::~CAnimationEntry() { }
#pragma optimize("", on)
template class CCountedPointer<CAnimationEntry>;
