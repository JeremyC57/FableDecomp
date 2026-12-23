// std::fill(CNavQuadTree::CNavigationLayer* first, CNavQuadTree::CNavigationLayer* last, const CNavQuadTree::CNavigationLayer& val) -- assign val to every 40-byte {vector, vector, vector map} record of [first, last)
// Leaf: ??$fill@PAVCNavigationLayer@CNavQuadTree@@V12@@std@@YIXPAVCNavigationLayer@CNavQuadTree@@0ABV12@@Z
// Retail: Fable.exe @ 0x00A85810, 96 bytes, `ret 4`: __fastcall (first ecx -> esi, last edx -- spilled to the `push ecx`
// frame word -- and the value reference on the stack -> ebx). Only call site 0x00A85DDD in the vector assign path at
// 0x00A85CC0 (catalogued Vector_Assign_QuestPersistInfo).
// Element (from the body, 40 bytes): an STLport vector of 4-byte elements at +0 (operator= @ 0x00A80EE0), a second one
// at +0xC (operator= @ 0x00A83D70) and a CVectorMap at +0x18 = {vector of 16-byte pairs (operator= @ 0x00A84940) +0x18,
// the empty comparator +0x24, Dirty +0x25}. The catalog's pair<CCharString, CPersistInfo> is propagated (no CCharString
// is touched); the 4-byte element types are not recoverable from this body and are modelled as long / unsigned long.
// Callees: the three out-of-line vector::operator= @ 0x00A80EE0, 0x00A83D70, 0x00A84940.
// Shape: the record's implicit copy assignment is memberwise: three operator= calls with the source member addresses
// hoisted out of the loop (ebx, `lea ebp,[ebx+0Ch]`, `lea edi,[ebx+18h]`), nothing for the empty comparator, then
// the Dirty byte (`mov al,[edi+0Dh] ; mov [esi+25h],al`); `last` re-read from the frame word.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CNavQuadTree.h"

template void __fastcall std::fill(CNavQuadTree::CNavigationLayer*, CNavQuadTree::CNavigationLayer*, const CNavQuadTree::CNavigationLayer&);
