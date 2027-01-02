// std::__median<CTestQuest, CTestQuestNameCompare>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three test quests, by display name
// Leaf: ??$__median@VCTestQuest@@VCTestQuestNameCompare@@@std@@YIABVCTestQuest@@ABV1@00VCTestQuestNameCompare@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00623C10, 107 bytes, fastcall, `ret 8`; no caller and no stored address in Fable.exe.
// Name: descriptive (no PDB has STLport); the template function in std, as 0x00623C80 and 0x00623E90 of the same sort. It was a plain function outside std before.
// Callee: CTestQuestNameCompare::operator() 0x006238A0, five places; the empty comparator is passed by value, so its address is that of the second stack argument.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"

template const CTestQuest& __fastcall std::__median(const CTestQuest&, const CTestQuest&, const CTestQuest&, CTestQuestNameCompare);
