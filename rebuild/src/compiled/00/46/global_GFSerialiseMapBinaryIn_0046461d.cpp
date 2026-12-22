// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<EWorldMapNameGraphic, unsigned long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@KW4EWorldMapNameGraphic@@U?$less@W4EWorldMapNameGraphic@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EWorldMapNameGraphic@@KU?$less@W4EWorldMapNameGraphic@@@std@@V?$allocator@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046461D, 179 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-10h]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<unsigned long, EWorldMapNameGraphic, less<EWorldMapNameGraphic> >(CMemoryDataInputStream&, map<EWorldMapNameGraphic, unsigned long>&) (FableWin.pdb name set); evidence: its caller is CPersistContext::Transfer(map<EWorldMapNameGraphic, unsigned long>&) 0x004645AB (site 0x004645D7), called by NUISystem::CUILocaleGraphicsDef::Transfer 0x0046457D (slot 18 of vtable 0x01235344, RTTI .?AVCUILocaleGraphicsDef@NUISystem@@) on this+0x3C (Ego_r.pdb CUILocaleGraphicsDef::WorldMapRegionName at +0x40, map<EWorldMapNameGraphic, unsigned long>)
// Label: the manifest's "TransferBinaryIn" is a propagated label: this row is GFSerialiseMapBinaryIn<unsigned long, EWorldMapNameGraphic, less<EWorldMapNameGraphic> > (family J061, each row its own instantiation).
// Callees: _Rb_tree::clear() 0x00450F50, CPersistTraits<EWorldMapNameGraphic>::TransferBinaryIn 0x004646D0, CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0,
//   _Rb_tree::insert_unique(const value_type&) 0x00464733, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
// Shape: FableWin.pdb ??$GFSerialiseMapBinaryIn@<V><K><C>: one key-traits and one value-traits object for the whole call (FableWin.pdb: CPersistTraits<T>
//   has a constructor and a destructor; the constructor value-initialises DefaultVal), clear, the count through the inline ReadSLONG (CDataInputStream::Read:
//   64-bit range check, memcpy from the source chunk, else ReadWithSrcChunkOverflow), then per element a zeroed pair<K, V>, the two traits reads and
//   map::insert of the converted value_type; the counted loop runs down a register.
// Model: the key traits body (0x004646D0) is emitted after this function in retail, so it is only declared here and the key traits object keeps its own zeroed slot ([ebp-0Ch]); the value traits body (0x0040F8A0),
//   compiled earlier in the TU, is visible, so its object needs no store and shares the homed map pointer's slot.
// Form: explicit instantiation of the shared engine/CPersistTraits.h template; the copy of CPersistTraits<unsigned long>::TransferBinaryIn is the pick-any one of 0x0040F8A0 (speed settings).
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
enum EWorldMapNameGraphic;
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<unsigned long, EWorldMapNameGraphic, std::less<EWorldMapNameGraphic> >(CMemoryDataInputStream& is, std::map<EWorldMapNameGraphic, unsigned long, std::less<EWorldMapNameGraphic>, std::allocator<std::pair<const EWorldMapNameGraphic, unsigned long> > >& m);
