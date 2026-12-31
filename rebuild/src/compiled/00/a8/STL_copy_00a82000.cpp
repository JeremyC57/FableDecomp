// std::__copy(first, last, result, random_access_iterator_tag, int*) for pair<unsigned __int64, list<C2DLineF> > -- STLport 4.6: assign the 16-byte pairs from the first to the last
// Leaf: ??$__copy@PBU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@PAU12@H@std@@YIPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A82000, 518 bytes.
// Caller: vector::operator= 0x00A84940. Callee: list::operator= 0x00517720.
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
typedef std::list<C2DLineF> TLines;
extern template TLines& TLines::operator=(const TLines&);   // 0x00517720, called
typedef std::pair<unsigned __int64, TLines> TPair;
template TPair* __fastcall std::__copy<const TPair*, TPair*, int>(const TPair*, const TPair*, TPair*, const std::random_access_iterator_tag&, int*);
