// CPersistContext::TransferMap<long, CCharString>(map<CCharString, long>& map) -- unnamed binary-only map transfer: CRC check, then the binary map reader (Mode 2) or writer (Mode 3)
// Leaf: ??$TransferMap@JVCCharString@@@CPersistContext@@QAEXAAV?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431493, 53 bytes, `ret 4`; ecx = the context, one pushed map address; no frame.
// Identity (V = long, K = CCharString): NUISystem::CUIMiscThingsDef::Transfer +0x21C = Ego_r MiniMapGraphics; CClockDef +0x28 / CTrapDef +0x28 = Ego_r Sound (all map<CCharString,long>).
//   Ego_r.pdb / FableWin.pdb name the named form ??$TransferMap@JVCCharString@@@CPersistContext@@QAEXPBDAAV?$map@... for this map, and
//   both stream helpers this row calls: GFSerialiseMapBinaryOut<long,CCharString,less> 0x004314C8 (mode 3, the save stream) and
//   GFSerialiseMapBinaryIn<long,CCharString,less> 0x0043151D (mode 2, the load stream), __fastcall (stream ecx, map edx). The one-argument
//   parameter list is the established descriptive spelling of the unnamed retail-only transfer family (engine/CPersistContext.h
//   `TransferMap(map&)`, the sibling of the landed `Transfer(T&)` rows 0x00431020 / 0x00431143): no PDB carries it (descriptive, NOTES).
// Body: CheckCRC("") (0x00404500, the pooled empty literal 0x0122D70E), then the Mode switch (`dec;dec;je / dec;jne`).
// Replaces a pad-model `CEngineLightingManager::UpdateShadowScene` stand-in (fake profiler callee for CheckCRC, free helper names).
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"

class CCharString;
template <class V, class K, class C> void FABLE_FASTCALL GFSerialiseMapBinaryIn(CMemoryDataInputStream& is, std::map<K, V, C, std::allocator<std::pair<const K, V> > >& m);
template <class V, class K, class C> void FABLE_FASTCALL GFSerialiseMapBinaryOut(CDataOutputStream& os, const std::map<K, V, C, std::allocator<std::pair<const K, V> > >& m);

template <> inline void CPersistContext::TransferMap<long, CCharString>(std::map<CCharString, long, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >& map)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        GFSerialiseMapBinaryIn(*PLoadStream, map);
        break;
    case MODE_SAVE_BINARY:
        GFSerialiseMapBinaryOut(*PSaveStream, map);
        break;
    }
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef void (CPersistContext::*FunctionPtr)(class std::map<class CCharString, long, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, long> > > &);
FunctionPtr AddressOfFunction() { return &CPersistContext::TransferMap<long, class CCharString>; }
}
