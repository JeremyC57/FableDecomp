// CFireEffectCreationSet::CFireEffectCreationSet() -- CInitBaseClass(), the class table, then the ContainmentMap member's constructor
// Leaf: ??0CFireEffectCreationSet@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0A05, 26 bytes, compiled for size.
// Identity: stores the class table 0x012421D4 (RTTI .?AVCFireEffectCreationSet@@) after CInitBaseClass(), then builds ContainmentMap at +0x08
//   (0x004DF974). Callers 0x004E285C and 0x004E59F7.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_DTOR_DECL
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE   // the class table 0x012421D4 has two slots: 0x004E0A32 and Validate 0x0099A340
#include "engine/CFireEffectCreationSet.h"
#pragma optimize("s", on)
CFireEffectCreationSet::CFireEffectCreationSet()
{
}
