// CSkeletalMorphResourceManager::`scalar deleting destructor'(unsigned int flags) -- destroy the CachedMorphs map
// (out of line), fall back to the CTBaseSingleton<CSkeletalMorphResourceManager> vtable, free when bit 0 is set
// Leaf: ??_GCSkeletalMorphResourceManager@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE3B0, 39 bytes, `ret 4`.
// Identity: slot 0 of vtable 0x01238F84, whose RTTI locator is `.?AVCSkeletalMorphResourceManager@@`
// (rtti-vtables.tsv); the vtable stored by the inlined base destructor, 0x01238C50, is
// `.?AV?$CTBaseSingleton@VCSkeletalMorphResourceManager@@@@`. Ego_r.pdb has ??_GCSkeletalMorphResourceManager@@UAEPAXI@Z
// and the layout {vptr +0, map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > CachedMorphs +4}. The +4 member
// is that map, not a list: its destructor 0x004AE200 erases through 0x004AD690 and frees the header node
// (the landed constructor 0x004AE2A0 builds the same tree). The old label named the class by its base.
// Callees: ~map 0x004AE200, operator delete 0x00BFE9BC.
// Shape: constructing the class emits its vtable (and with it this destructor); the delete-expression calls it through
// the vtable. The class destructor is implicit, so the map destructor call and the base vtable store inline.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY              // ~map 0x004AE200 stays a call
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30      // map() 0x004AE1C0, used by the scaffold below only
#include "stlport/fable_map.h"
class CCharString;
class C3DSkeletalMorphTarget;
#include "engine/CCountedPointer.h"

template <class T> class CTBaseSingleton {
public:
    virtual ~CTBaseSingleton() { }                      // vtable 0x01238C50
protected:
    CTBaseSingleton() { }
};

class CSkeletalMorphResourceManager : public CTBaseSingleton<CSkeletalMorphResourceManager> {
public:
    std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > CachedMorphs;   // +0x04
    CSkeletalMorphResourceManager() { }
};

CSkeletalMorphResourceManager* CreateSkeletalMorphResourceManager()
{
    return new CSkeletalMorphResourceManager;
}

void DestroySkeletalMorphResourceManager(CSkeletalMorphResourceManager* manager)
{
    delete manager;
}
