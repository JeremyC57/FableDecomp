// CSymbolMap::CSymbolMap() -- CBase part, this class's vtable, an empty clean symbol vector-map, an empty used-names set (fresh STLport tree header) and duplicate checking off
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E5200, length 76 bytes (80 with int3 padding).
// Leaf: ??0CSymbolMap@@QAE@XZ
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0, malloc @ 0x00BFEA0E (the 0x14-byte tree header). Vtable 0x0129C158 =
// CSymbolMap (rtti-vtables.tsv).
// Label correction: the manifest's "CParticleUpdateParameters<unsigned long,unsigned long>" constructor is
// propagated. Layout: Ego_r.pdb CSymbolMap (vptr; SLONGMap CVectorMap<CCharString, CSymbolInfo, CCompareString>;
// NamesUsed set<CCharString>; bool CheckForDuplicateSymbols) with the retail 16-byte CVectorMap and 12-byte
// STLport set: SLONGMap +0x04 (Dirty +0x11), NamesUsed +0x14 (header +0x14, node count +0x18, comparator +0x1c),
// CheckForDuplicateSymbols +0x20.
// Shape: one ebx zero; the STLport _Rb_tree_base nulls the header and allocates it through the malloc
// allocator, _Rb_tree sets the node count and `_M_empty_initialize` colours the header red and links
// parent/left/right, re-reading the header after every store through it (the model of the landed
// CLookDrawRequest constructor 0x007554C0); the bool last.

#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_NAMESUSED
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CSYMBOLMAP_IMPLICIT_DTOR_ONE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CSymbolMap.h"
extern template std::set<CCharString>::~set();   // 0x004AD4A0
// The compiler writes the deleting destructor (row 0x009E7BD0) with the class table, here.
CSymbolMap::CSymbolMap() : CheckForDuplicateSymbols(false) { }
