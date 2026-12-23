// CFireEffectCreationSet::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor
// Leaf: ??_GCFireEffectCreationSet@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0A32, 28 bytes, compiled for size.
// Identity: slot 0 of the class table 0x012421D4 (RTTI .?AVCFireEffectCreationSet@@). It calls the destructor 0x004E0A1F. Was a free __fastcall
//   function.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#pragma optimize("t", on)
#include "engine/CInitBaseClass.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL
#include "engine/CFireEffectCreationSet.h"
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 emit the class table and with it the deleting destructor (this row), through the implicit copy constructor
void DropOne() { CFireEffectCreationSet one; }
void CopyOne(const CFireEffectCreationSet& one) { delete new CFireEffectCreationSet(one); }
}
#pragma optimize("t", on)
