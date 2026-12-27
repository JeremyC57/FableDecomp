// std::vector<NUISystem::CUIStateDef>::_M_fill_insert -- STLport 4.6 _vector.c: puts n copies of a state definition at the position
// Leaf: ?_M_fill_insert@?$vector@VCUIStateDef@NUISystem@@V?$allocator@VCUIStateDef@NUISystem@@@std@@@std@@QAEXPAVCUIStateDef@NUISystem@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00632FF0, 509 bytes, thiscall, `ret 0Ch`; one call, at 0x00632F6D in resize 0x00632F10.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: CUIStateDef copy constructor 0x006250B0 and operator= 0x00625350, uninitialized_fill_n 0x00633340, _M_insert_overflow 0x006331F0, free 0x00BFEA14,
// CResource::~CResource 0x009FC550. The copy of the value is destroyed in place: its two vectors, then the class table 0x01230BA0 (RTTI: CDefPointeeBase).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_QUEST_STATE_FILL_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#define FABLE_RETAIL_STLP_FILL_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"

template void std::vector<NUISystem::CUIStateDef>::_M_fill_insert(NUISystem::CUIStateDef*, unsigned int, const NUISystem::CUIStateDef&);
