// std::list<CEnginePrimitive2DText>::push_back(const CEnginePrimitive2DText&)
// Leaf: ?push_back@?$list@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXABVCEnginePrimitive2DText@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006561C8.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#include <new>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitive2DText.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
namespace std { template <> list<CEnginePrimitive2DText>::iterator list<CEnginePrimitive2DText>::insert(iterator, const CEnginePrimitive2DText&); }   // out of line, 0x0065600A
template void std::list<CEnginePrimitive2DText>::push_back(const CEnginePrimitive2DText&);
