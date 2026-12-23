// std::list<COpinionTransientOffset>::operator=(const std::list<COpinionTransientOffset>&) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??4?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471B73, 118 bytes, `ret 4`; a size-optimised TU.
// Identity: called by COpinionDeedEffectsDef::operator= 0x00471A77 only, for the member Effects (+0x4C); that row binds this instance.
// Callees: erase(first, last) 0x00471BE9, insert(position, first, last) 0x00471C19. Same function as before, no longer on a row-local list.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_COMPONENT_LIST_COPY_RANGE_PASS33
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
typedef std::list<COpinionTransientOffset> TTransientOffsets;
template TTransientOffsets& TTransientOffsets::operator=(const TTransientOffsets&);
