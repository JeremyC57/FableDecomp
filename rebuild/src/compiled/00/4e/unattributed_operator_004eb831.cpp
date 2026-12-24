// Leaf: ??4CMultiStaticMeshEntryDef@@QAEAAV0@ABV0@@Z
// public: class CMultiStaticMeshEntryDef & __thiscall CMultiStaticMeshEntryDef::operator=(class CMultiStaticMeshEntryDef const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EB831.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#include "engine/CMultiStaticMeshEntryDef.h"
namespace {
typedef CMultiStaticMeshEntryDef& (CMultiStaticMeshEntryDef::*AssignPtr)(const CMultiStaticMeshEntryDef&);
AssignPtr AddressOfAssign() { return &CMultiStaticMeshEntryDef::operator=; }
}
