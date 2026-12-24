// CAnimFilterNoGroup::Clone() const -- a new copy of this (stateless) animation filter
// Leaf: Clone@CAnimFilterNoGroup
// Retail: Fable.exe @ 0x00429A2F, 22 bytes; vtable 0x0122FFDC slot 1 (RTTI CAnimFilterNoGroup : CAnimFilterBase); the object is just
// its vptr (4 bytes), so the inline constructor only stores the vtable. operator new is 0x00BFEA1A.
// Shape: size TU (`pop ecx` after the cdecl operator new instead of `add esp,4`).
#pragma optimize("s", on)
class CAnimationEntry;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterBase.h"
#pragma optimize("s", on)
class CAnimFilterNoGroup : public CAnimFilterBase {
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0041CD13
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x00429A2F
    // slot 0: the implicit destructor, 0x00429A45
};

CAnimFilterBase* CAnimFilterNoGroup::Clone() const
{
    return new CAnimFilterNoGroup;
}