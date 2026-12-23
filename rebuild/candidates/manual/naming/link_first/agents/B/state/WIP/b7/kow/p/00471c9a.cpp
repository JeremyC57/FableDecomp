// COpinionTransientOffset::COpinionTransientOffset(const COpinionTransientOffset& other) -- member-wise copy of the six words
// Leaf: ??0COpinionTransientOffset@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471C9A, 43 bytes, `ret 4`, returns `this`.
// Name: Ego_r.pdb ??0COpinionTransientOffset@@QAE@ABV0@@Z (0x0045DA29). Its only caller is the list node factory 0x00471C79, directly before it.
//   The equal body 0x0065D750 is ??0CNearestBuildingWithProperty@@QAE@ABV0@@Z (caller 0x0065F5D2).
// Shape: every member, the two floats included, moves as a dword through edx.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_DEEDS
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCCreatureOpinionOfHero.h"

COpinionTransientOffset::COpinionTransientOffset(const COpinionTransientOffset& other)
    : Opinion(other.Opinion), OffsetPerFrameRunIn(other.OffsetPerFrameRunIn), FramesToRunIn(other.FramesToRunIn),
      FramesOfCappedPeak(other.FramesOfCappedPeak), OffsetPerFrameRunOut(other.OffsetPerFrameRunOut), FramesToRunOut(other.FramesToRunOut)
{
}
