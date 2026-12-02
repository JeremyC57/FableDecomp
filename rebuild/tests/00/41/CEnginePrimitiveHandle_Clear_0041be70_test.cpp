#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DECL_ONLY
// Exercise the header-defined CEnginePrimitiveHandle::Clear on unique, shared and empty handles.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePrimitiveHandle.h"
#include <stdio.h>
#include <stdlib.h>

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
void CIVCountedPointeeBase::Delete() const { abort(); }
CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long type) : Type(type) { IVRefCount = 0; }
CEnginePersistentPrimitiveBase::~CEnginePersistentPrimitiveBase() {}
void CEnginePersistentPrimitiveBase::NotifyReleased(const CEnginePrimitiveHandle&) { abort(); }
bool CEnginePersistentPrimitiveBase::WasRendered() const { abort(); return false; }

class RecordingPrimitive : public CEnginePersistentPrimitiveBase {
public:
    RecordingPrimitive() : CEnginePersistentPrimitiveBase(0), events(0), releasedHandle(0) {}
    mutable unsigned int events;
    const CEnginePrimitiveHandle* releasedHandle;

    virtual void Delete() const {
        if (GetRefCount() != 0) abort();
        events = events * 10 + 2;
    }
    virtual void NotifyReleased(const CEnginePrimitiveHandle& handle) {
        if (GetRefCount() != 1 || handle.IsNull()) abort();
        events = events * 10 + 1;
        releasedHandle = &handle;
    }
    virtual void CollectStats(std::map<unsigned long, unsigned long, std::less<unsigned long>,
        std::allocator<std::pair<const unsigned long, unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long) const {}
};

int main()
{
    RecordingPrimitive primitive;
    CEnginePrimitiveHandle first, second;
    first.Clear();
    if (!first.IsNull() || primitive.events) return 1;
    first.SetData(&primitive);
    second.SetData(&primitive);
    if (primitive.GetRefCount() != 2) return 2;
    first.Clear();
    if (!first.IsNull() || second.IsNull() || primitive.GetRefCount() != 1 || primitive.events) return 3;
    second.Clear();
    if (!second.IsNull() || primitive.GetRefCount() || primitive.events != 12 || primitive.releasedHandle != &second)
        return 4;
    second.Clear();
    if (primitive.events != 12) return 5;
    puts("0041be70_TEST PASS");
    return 0;
}
