// Behaviour test for 0x005BB32E std::__default_constructed_aux<CEnginePrimitiveHandle>: the returned handle is empty and constructed in the caller's memory; the null pointer argument is not read.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED   // SetData, IsNull
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#include "engine/CEnginePrimitiveHandle.h"
#include "stlport/fable_map.h"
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
    CEnginePrimitiveHandle* handle = new (raw) CEnginePrimitiveHandle(std::__default_constructed_aux((CEnginePrimitiveHandle*)0, std::__false_type()));
    bool ok = handle->IsNull() && raw[1] == 0 && g_base_ctors >= 1;
    int alive = g_base_ctors - g_base_dtors;
    handle->~CEnginePrimitiveHandle();
    ok = ok && alive >= 0 && g_base_dtors >= 1;
    printf(ok ? "005bb32e_TEST PASS\n" : "005bb32e_TEST FAIL\n");
    return ok ? 0 : 1;
}
