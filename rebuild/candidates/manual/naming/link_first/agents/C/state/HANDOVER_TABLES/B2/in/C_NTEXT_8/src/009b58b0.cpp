// std::__linear_insert(CWideString* first, CWideString* last, CWideString value, less<CWideString> comp) -- SGI insertion-sort step over wide strings: if `value` sorts before the first element, shift [first, last) up one slot and put it first, otherwise sink it from `last` with __unguarded_linear_insert
// Leaf: ??$__linear_insert@PAVCWideString@@V1@U?$less@VCWideString@@@std@@@std@@YIXPAVCWideString@@0V1@U?$less@VCWideString@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B58B0, length 98 bytes (`ret 8`: the 4-byte CWideString value and the empty comparator
// on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr, as the landed 0x00A70FF0 / 0x009D2FC0).
// Label correction: the catalog's "CTCOpinionSource::PushNewSourceDef" is propagated and wrong (the body sits among the STL sort
// helpers 0x009B5160..0x009B5990 and has no direct callers).
// Callees: CWideString::operator< @ 0x0099AF70, copy_backward(first, last, result) @ 0x00497460 (__fastcall; catalog
// "VectorInsert_CopyWideStringsReverse"), CWideString::operator= @ 0x0099B7D0, CWideString::CWideString(const CWideString&)
// @ 0x0099B720, __unguarded_linear_insert(last, value, comp) @ 0x009B1870 (catalog "CWideString_BackupAndRestore"),
// CWideString::~CWideString @ 0x0099B510 (the by-value parameter, destroyed on both paths).
// Shape: the landed 0x00A70FF0 template with a 4-byte class element: the else branch pushes the comparator and rebuilds the value in
// the argument area with the copy constructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_RELATIONAL_PASS32
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_NOINLINE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace std { template <> CWideString* FABLE_FASTCALL copy_backward(CWideString* first, CWideString* last, CWideString* result); }   // 0x00497460
template void FABLE_FASTCALL std::__linear_insert(CWideString*, CWideString*, CWideString, std::less<CWideString>);
