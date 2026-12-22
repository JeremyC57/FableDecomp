// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<unsigned long, unsigned long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@KKU?$less@K@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004312B4, 175 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-0Ch]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<unsigned long, unsigned long, less<unsigned long> >(CMemoryDataInputStream&, map<unsigned long, unsigned long>&) (FableWin.pdb name set); evidence: its callers are CPersistContext::TransferBinary<map<unsigned long, unsigned long> > 0x00431242 (0x0043126E), called by NUISystem::CUIMiscThingsDef::Transfer 0x00430900 on this+0x188 (Ego_r.pdb CUIMiscThingsDef::MapPaths, map<unsigned long, unsigned long>) and NUISystem::CUIDef::Transfer 0x00631C60 on this+0x1B4 (CUIDef::ActionMapAliases, map<unsigned long, unsigned long>) (vtables by RTTI); both element reads call CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0
// Label: the manifest's "GFSerialiseMapBinaryIn<long,long,std::less<long>_>" is a propagated label: this row is GFSerialiseMapBinaryIn<unsigned long, unsigned long, less<unsigned long> > (family J047, each row its own instantiation).
// Callees: _Rb_tree::clear() 0x00430046, CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0, CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0,
//   _Rb_tree::insert_unique(const value_type&) 0x00431363, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
// Shape: FableWin.pdb ??$GFSerialiseMapBinaryIn@<V><K><C>: one key-traits and one value-traits object for the whole call (FableWin.pdb: CPersistTraits<T>
//   has a constructor and a destructor; the constructor value-initialises DefaultVal), clear, the count through the inline ReadSLONG (CDataInputStream::Read:
//   64-bit range check, memcpy from the source chunk, else ReadWithSrcChunkOverflow), then per element a zeroed pair<K, V>, the two traits reads and
//   map::insert of the converted value_type; the counted loop runs down a register.
// Model: the persist-traits body (0x0040F8A0) was compiled earlier in the retail TU, so it is visible here: neither traits object needs a store, and both share the homed map pointer's slot.
// Form: explicit instantiation of the shared engine/CPersistTraits.h template; the copy of CPersistTraits<unsigned long>::TransferBinaryIn is the pick-any one of 0x0040F8A0 (speed settings).
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<unsigned long, unsigned long, std::less<unsigned long> >(CMemoryDataInputStream& is, std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, unsigned long> > >& m);
