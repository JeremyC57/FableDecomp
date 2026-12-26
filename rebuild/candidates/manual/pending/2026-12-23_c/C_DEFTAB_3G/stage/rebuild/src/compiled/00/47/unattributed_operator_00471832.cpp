// CAnimationSet::operator=(const CAnimationSet&) -- the animation map, its dirty flag and the four defaults, in declaration order
// Leaf: ??4CAnimationSet@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471832, 51 bytes, `ret 4`, returns `this` (unit built for size).
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its callers are CAppearanceDef::operator= 0x004717C7 and CAnimatingObjectDef::Copy 0x004EBBF2, for their member Animation.
// Callee: std::vector<std::pair<unsigned long, CAnimationEntry> >::operator= 0x00471865, the elements of Anims; it is landed as CAnimationVector::operator=.
#define FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL
#include "engine/CAnimationSet.h"
#pragma optimize("s", on)

struct CAnimationVector {
    CAnimationVector& operator=(const CAnimationVector& right);      // 0x00471865
};

CAnimationSet& CAnimationSet::operator=(const CAnimationSet& other)
{
    (CAnimationVector&)Anims = (const CAnimationVector&)other.Anims;
    Anims[0xd] = other.Anims[0xd];                                   // CVectorMap::Dirty (+0x0D)
    DefaultFlags = other.DefaultFlags;
    DefaultTransitionTime = other.DefaultTransitionTime;
    DefaultDelay = other.DefaultDelay;
    (long&)DefaultGroup = (const long&)other.DefaultGroup;
    return *this;
}
