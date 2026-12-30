// std::__median(unsigned long const& a, unsigned long const& b, unsigned long const& c, CompareDataOffset comp) -- STLport median-of-three pivot choice of a bank's entry indices by data offset
// Leaf: ??$__median@KVCompareDataOffset@CBankFile@@@std@@YIABKABK00VCompareDataOffset@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D2E40, 132 bytes (+int3 pad to 144), `__fastcall` `ret 8` (&a in ecx, &b in
//   edx; &c and the 4-byte comparator by value on the stack); returns the chosen reference in eax.
// Callee: CBankFile::CompareDataOffset::operator()(unsigned long, unsigned long) 0x009CC640 (landed; PDB ??RCompareDataOffset@CBankFile@@QAE_NKK@Z, non-const).
// Identity (proven): _Tp = unsigned long, _Compare = CompareDataOffset. Its only caller is the landed __introsort_loop 0x009D48C0, which declares __median 0x009D2E40 over unsigned long with this comparator (catalog binding ??$__median@KUCompareDataOffset@@@std@@..., which this source defines); every compare calls 0x009CC640; `ret 8` is &c plus the one-pointer comparator.
//   Family H005: 7 bodies that differ only in the `ret` immediate (the comparator's size) and, for a comparator returning
//   the nearer pointer, `test eax,eax` for `test al,al`; retail has no identical-code folding, so each address is exactly
//   one instantiation. The manifest label "CBankFile_CompareDataOffset_Median" is descriptive.
// Shape: STLport 4.6 _algo.c __median verbatim (nested if/else returning a, b or c); each compare pushes the two element
//   values and calls the comparator out of line on `lea ecx,[esp+..]`, its own argument slot.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_CBANKFILE_COMPAREDATAOFFSET_ONE
#include "engine/CBankFile.h"
#include "stlport/fable_containers.h"
typedef CBankFile::CompareDataOffset TComp;
template const unsigned long& FABLE_STLP_FASTCALL std::__median(const unsigned long&, const unsigned long&, const unsigned long&, TComp);
