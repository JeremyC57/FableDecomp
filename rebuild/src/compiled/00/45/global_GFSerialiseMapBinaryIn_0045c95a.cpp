// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<unsigned long, long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@JKU?$less@K@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045C95A, 175 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-0Ch]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<long, unsigned long, less<unsigned long> >(CMemoryDataInputStream&, map<unsigned long, long>&) (FableWin.pdb name set); evidence: its callers are the CPersistContext::Transfer<CSpecialEffectsStringMap> 0x0045C8D3 of CSpecialEffectsDef::Transfer 0x0045C8C3 (this+0x28: Ego_r.pdb CSpecialEffectsDef::SpecialEffectsMap, whose only member ContainmentMap is map<unsigned long, long>) and the map transfer 0x005D8978 of CTCInventoryStats::OnSerialise (Ego_r.pdb CreaturesKilled, map<unsigned long, long>); key read 0x0040F8A0 (unsigned long), value read 0x0040FE60 (long)
// Label: the manifest's "GFSerialiseMapBinaryIn<long,long,std::less<long>_>" is a propagated label: this row is GFSerialiseMapBinaryIn<long, unsigned long, less<unsigned long> > (family J047, each row its own instantiation).
// Callees: _Rb_tree::clear() 0x00451046, CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   _Rb_tree::insert_unique(const value_type&) 0x0045CA09, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
// Shape: FableWin.pdb ??$GFSerialiseMapBinaryIn@<V><K><C>: one key-traits and one value-traits object for the whole call (FableWin.pdb: CPersistTraits<T>
//   has a constructor and a destructor; the constructor value-initialises DefaultVal), clear, the count through the inline ReadSLONG (CDataInputStream::Read:
//   64-bit range check, memcpy from the source chunk, else ReadWithSrcChunkOverflow), then per element a zeroed pair<K, V>, the two traits reads and
//   map::insert of the converted value_type; the counted loop runs down a register.
// Model: both traits bodies (0x0040F8A0, 0x0040FE60) were compiled earlier in the retail TU, so they are visible here (explicit member specializations as the device): neither traits object needs a store, and both share the homed map pointer's slot.
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
// The two readers, visible to the caller. unsigned long: the pick-any copy of 0x0040F8A0, compiled for speed as that row is.
template<> inline void CPersistTraits<unsigned long>::TransferBinaryIn(CMemoryDataInputStream& is, unsigned long& val) { unsigned long tval; is.Read(&tval, sizeof(unsigned long)); val = tval; }
#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma auto_inline(off)
template<> void CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream& is, long& val) { long tval; is.Read(&tval, sizeof(long)); val = tval; }   // 0x0040FE60
#pragma auto_inline(on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<long, unsigned long, std::less<unsigned long> >(CMemoryDataInputStream& is, std::map<unsigned long, long, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, long> > >& m);
