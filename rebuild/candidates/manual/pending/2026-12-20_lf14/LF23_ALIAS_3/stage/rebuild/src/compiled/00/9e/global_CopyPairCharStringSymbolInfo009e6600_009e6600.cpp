// struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> * __fastcall std::__copy<struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, struct std::pair<class CCharString, cl
// Leaf: ??$__copy@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E6600; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x009E5360 (CSymbolMap::RemoveSymbolsOfGroupType) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Copy_PairCharStringSymbolInfo_009e6600@@YIPAUSPairCharStringSymbolInfo@@PBU1@0PAU1@ABUrandom_access_iterator_....
// Model: the caller 0x009E5360's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x009E73F0 binds this address as ??$__copy@PBU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PBU10@0PAU10@ABUra
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_NAMESUSED
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/position_algorithms.h"
#include "engine/CSymbolMap.h"
class CPred_HasGroupName {
public:
    CPred_HasGroupName(const CCharString& name) : Name(name) { }
    bool operator()(const std::pair<CCharString, CSymbolMap::CSymbolInfo>& entry);
    CCharString Name;                                
};

template std::pair<CCharString, CSymbolMap::CSymbolInfo> * __fastcall std::__copy<std::pair<CCharString, CSymbolMap::CSymbolInfo> *, std::pair<CCharString, CSymbolMap::CSymbolInfo> *, int>(std::pair<CCharString, CSymbolMap::CSymbolInfo> *, std::pair<CCharString, CSymbolMap::CSymbolInfo> *, std::pair<CCharString, CSymbolMap::CSymbolInfo> *, std::random_access_iterator_tag const &, int *);
