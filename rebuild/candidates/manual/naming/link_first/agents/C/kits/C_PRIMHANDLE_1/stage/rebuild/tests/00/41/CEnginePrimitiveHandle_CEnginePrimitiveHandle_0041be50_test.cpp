// Behaviour test for 0x0041BE50 CEnginePrimitiveHandle::CEnginePrimitiveHandle(): one base constructor call, and a null primitive in memory that was not zero.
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

int main(void)
{
    long raw[2];
    memset(raw, 0xAA, sizeof(raw));
    CEnginePrimitiveHandle* handle = new (raw) CEnginePrimitiveHandle;
    bool ok = sizeof(CEnginePrimitiveHandle) == 8 && (void*)handle == (void*)raw && g_base_ctors == 1 && handle->IsNull() && raw[1] == 0;
    printf(ok ? "0041be50_TEST PASS\n" : "0041be50_TEST FAIL\n");
    return ok ? 0 : 1;
}
