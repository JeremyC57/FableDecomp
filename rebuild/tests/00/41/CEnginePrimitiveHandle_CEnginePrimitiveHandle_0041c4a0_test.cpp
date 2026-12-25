// Behaviour test for 0x0041C4A0 CEnginePrimitiveHandle::~CEnginePrimitiveHandle(): only the last handle tells its primitive, before the release; a shared or empty handle does not; ~CBaseClass runs each time.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED   // SetData, IsNull
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePrimitiveHandle.h"
#include <new>
#include <stdio.h>
#include <string.h>

static int g_base_ctors = 0, g_base_dtors = 0;
CBaseClass::CBaseClass() { ++g_base_ctors; }
CBaseClass::~CBaseClass() { ++g_base_dtors; }
void CIVCountedPointeeBase::Delete() const { }
CEnginePersistentPrimitiveBase::CEnginePersistentPrimitiveBase(long type) : Type(type) { IVRefCount = 0; }
CEnginePersistentPrimitiveBase::~CEnginePersistentPrimitiveBase() { }
void CEnginePersistentPrimitiveBase::NotifyReleased(const CEnginePrimitiveHandle&) { }
bool CEnginePersistentPrimitiveBase::WasRendered() const { return false; }

class CRecordingPrimitive : public CEnginePersistentPrimitiveBase {
public:
    CRecordingPrimitive() : CEnginePersistentPrimitiveBase(0), Events(0), Told(0) { }
    mutable int Events;                             // 1 = told, 2 = deleted, in order
    const CEnginePrimitiveHandle* Told;
    virtual void Delete() const { Events = Events * 10 + 2; }
    virtual void NotifyReleased(const CEnginePrimitiveHandle& handle) { Events = Events * 10 + 1; Told = &handle; }
    virtual void CollectStats(std::map<unsigned long, unsigned long, std::less<unsigned long>,
        std::allocator<std::pair<const unsigned long, unsigned long> > >&, EEnginePrimitiveStatIndex, unsigned long) const { }
};

int main(void)
{
    CRecordingPrimitive primitive;
    long a[2], b[2], c[2];
    CEnginePrimitiveHandle* first = new (a) CEnginePrimitiveHandle;
    CEnginePrimitiveHandle* second = new (b) CEnginePrimitiveHandle;
    CEnginePrimitiveHandle* empty = new (c) CEnginePrimitiveHandle;
    first->SetData(&primitive);
    second->SetData(&primitive);
    first->~CEnginePrimitiveHandle();
    bool ok = primitive.Events == 0 && primitive.GetRefCount() == 1 && a[1] == 0 && g_base_dtors == 1;
    second->~CEnginePrimitiveHandle();
    ok = ok && primitive.Events == 12 && primitive.Told == second && primitive.GetRefCount() == 0 && b[1] == 0 && g_base_dtors == 2;
    empty->~CEnginePrimitiveHandle();
    ok = ok && primitive.Events == 12 && g_base_dtors == 3;
    printf(ok ? "0041c4a0_TEST PASS\n" : "0041c4a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
