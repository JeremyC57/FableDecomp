// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<long, long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@JJU?$less@J@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E52F0, 175 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-0Ch]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<long, long, less<long> >(CMemoryDataInputStream&, map<long, long>&) (FableWin.pdb name set); evidence: its caller is CPersistContext::TransferBinary 0x004E527E of CExperienceDef::Transfer 0x004E5011 on this+0x38 (Ego_r.pdb CExperienceDef::PickupParticleEffectsPerExperiencePoints, map<long, long> at Ego_r +60; the other two maps are <long, float>); both reads 0x0040FE60 (long)
// Label: the manifest's "GFSerialiseMapBinaryIn<long,long,std::less<long>_>" agrees with this row's own evidence.
// Callees: _Rb_tree::clear() 0x004DB91F, CPersistTraits<long>::TransferBinaryIn 0x0040FE60, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   _Rb_tree::insert_unique(const value_type&) 0x004E539F, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
// Shape: FableWin.pdb ??$GFSerialiseMapBinaryIn@<V><K><C>: one key-traits and one value-traits object for the whole call (FableWin.pdb: CPersistTraits<T>
//   has a constructor and a destructor; the constructor value-initialises DefaultVal), clear, the count through the inline ReadSLONG (CDataInputStream::Read:
//   64-bit range check, memcpy from the source chunk, else ReadWithSrcChunkOverflow), then per element a zeroed pair<K, V>, the two traits reads and
//   map::insert of the converted value_type; the counted loop runs down a register.
// Form: explicit instantiation of the shared engine/CPersistTraits.h template, as the landed 0x0045C95A. The optimize pragmas stand after the last include, so that this object's
//   copy of CPersistTraits<long>::TransferBinaryIn is speed code like its home 0x0040FE60.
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
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<long, long, std::less<long> >(CMemoryDataInputStream& is, std::map<long, long, std::less<long>, std::allocator<std::pair<const long, long> > >& m);
