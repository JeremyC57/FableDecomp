// Behaviour test for 0x0041C500, the deleting destructor of CEnginePrimitiveHandle: `delete` on the last handle tells the primitive, deletes it, runs ~CBaseClass once and frees the memory once;
//   a shared or an empty handle does not tell; without the delete flag nothing is freed.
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

static int g_base_ctors = 0, g_base_dtors = 0, g_frees = 0;
static void* g_freed = 0;
void operator delete(void* memory) { ++g_frees; g_freed = memory; }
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
    long a[2], b[2], c[2], d[2];
    CEnginePrimitiveHandle* first = new (a) CEnginePrimitiveHandle;
    CEnginePrimitiveHandle* second = new (b) CEnginePrimitiveHandle;
    CEnginePrimitiveHandle* empty = new (c) CEnginePrimitiveHandle;
    CEnginePrimitiveHandle* kept = new (d) CEnginePrimitiveHandle;
    first->SetData(&primitive);
    second->SetData(&primitive);
    delete first;                                    // slot 0 with flag 1: a shared handle
    bool ok = primitive.Events == 0 && primitive.GetRefCount() == 1 && g_base_dtors == 1 && g_frees == 1 && g_freed == a;
    delete second;                                   // the last handle
    ok = ok && primitive.Events == 12 && primitive.Told == second && primitive.GetRefCount() == 0 && g_base_dtors == 2 && g_frees == 2 && g_freed == b;
    delete empty;
    ok = ok && primitive.Events == 12 && g_base_dtors == 3 && g_frees == 3 && g_freed == c;
    kept->~CEnginePrimitiveHandle();                 // flag 0: nothing is freed
    ok = ok && g_base_dtors == 4 && g_frees == 3;
    printf(ok ? "0041c500_TEST PASS\n" : "0041c500_TEST FAIL\n");
    return ok ? 0 : 1;
}
