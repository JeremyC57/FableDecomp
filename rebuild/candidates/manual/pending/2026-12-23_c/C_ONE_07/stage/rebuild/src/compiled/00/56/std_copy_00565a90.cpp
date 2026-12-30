// std::__copy(first, last, result, const random_access_iterator_tag&, int*) -- (std::pair<float, CWideString>*, std::pair<float, CWideString>*, int) STLport random-access forward copy: `for (n = last - first; n > 0; --n) { *result = *first; ++first; ++result; }`, returns the advanced result
// Leaf: ??$__copy@PBU?$pair@MVCWideString@@@std@@PAU12@H@std@@YIPAU?$pair@MVCWideString@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00565A90, 61 bytes (+ int3 padding to 64), `ret 0Ch`: /Gr algorithm TU (first ecx, last edx;
//   result, the const random_access_iterator_tag& and the int* distance tag on the stack), spelled here as explicit __fastcall.
// Identity (proven): element std::pair<float, CWideString> (8 bytes); evidence: its callers are 0x00566630 and 0x00568D40, the vector operator= that CTCHeroOnlineScoreboard::DownloadScoreboardForActivity 0x00563480 applies to a DownloadedClanScoreboard value -- Ego_r.pdb's CTCHeroOnlineScoreboard::DownloadedClanScoreboard maps to vector<pair<float, CWideString> > (H080's 0x0056A370 is that map's hinted insert), the TU's only vector of {4-byte, CWideString} elements
// Form: as row 0x0074CA20 (the same template function), shared headers.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template std::pair<float, CWideString> * __fastcall std::__copy<std::pair<float, CWideString> const *, std::pair<float, CWideString> *, int>(std::pair<float, CWideString> const *, std::pair<float, CWideString> const *, std::pair<float, CWideString> *, std::random_access_iterator_tag const &, int *);
