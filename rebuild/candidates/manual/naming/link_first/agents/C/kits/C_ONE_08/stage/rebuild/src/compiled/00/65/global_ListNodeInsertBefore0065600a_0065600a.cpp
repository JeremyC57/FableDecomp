// std::list<CEnginePrimitive2DText>::insert(iterator, const CEnginePrimitive2DText&)
// Leaf: ?insert@?$list@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAE?AU?$_List_iterator@VCEnginePrimitive2DText@@U?$_Nonconst_traits@VCEnginePrimitive2DText@@@std@@@2@U32@ABVCEnginePrimitive2DText@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065600A.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include <new>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitive2DText.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

template std::list<CEnginePrimitive2DText>::iterator std::list<CEnginePrimitive2DText>::insert(std::list<CEnginePrimitive2DText>::iterator, const CEnginePrimitive2DText&);
