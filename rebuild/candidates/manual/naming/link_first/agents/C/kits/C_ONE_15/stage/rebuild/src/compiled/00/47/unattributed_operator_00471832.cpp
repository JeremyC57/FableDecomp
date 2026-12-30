// CAnimationSet::operator=(const CAnimationSet&) -- the animation map, its dirty flag and the four defaults, in declaration order
// Leaf: ??4CAnimationSet@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471832, 51 bytes, `ret 4`, returns `this` (unit built for size).
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its callers are CAppearanceDef::operator= 0x004717C7 and CAnimatingObjectDef::Copy 0x004EBBF2, for their member Animation.
// Callee: std::vector<std::pair<unsigned long, CAnimationEntry> >::operator= 0x00471865, the elements of Anims.
#define FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL
#include "engine/CAnimationSet.h"
#pragma optimize("s", on)

namespace std {
template <class T1, class T2> struct pair;
template <class T> class allocator;
template <class T, class A> class vector;
template <> class vector<pair<unsigned long, CAnimationEntry>, allocator<pair<unsigned long, CAnimationEntry> > > { public:
    vector& operator=(const vector& x);                              // 0x00471865
};
}
typedef std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry> > > CEntryVector;

CAnimationSet& CAnimationSet::operator=(const CAnimationSet& other)
{
    (CEntryVector&)Anims = (const CEntryVector&)other.Anims;
    Anims[0xd] = other.Anims[0xd];                                   // CVectorMap::Dirty (+0x0D)
    DefaultFlags = other.DefaultFlags;
    DefaultTransitionTime = other.DefaultTransitionTime;
    DefaultDelay = other.DefaultDelay;
    (long&)DefaultGroup = (const long&)other.DefaultGroup;
    return *this;
}
