// public: virtual void __thiscall CInterestingToVillagersDef::Transfer(CPersistContext &)
// Leaf: ?Transfer@CInterestingToVillagersDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE916.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIND_INTERESTING
#include "engine/CInterestingToVillagersDef.h"  // retyped onto the PDB layout; byte parity re-verified
class CPersistContext { public: template <class T> void Transfer(T& value); };
void CInterestingToVillagersDef::Transfer(CPersistContext& context)
{
    context.Transfer(Interest);   // +0x28
}
