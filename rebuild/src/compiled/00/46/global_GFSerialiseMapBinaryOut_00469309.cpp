// GFSerialiseMapBinaryOut<CBlendedParticleEffectSet, long>(CDataOutputStream& os, const std::map<long, CBlendedParticleEffectSet>& m) -- the count, then every key and effect set
// Leaf: ??$GFSerialiseMapBinaryOut@VCBlendedParticleEffectSet@@JU?$less@J@std@@@@YIXAAVCDataOutputStream@@ABV?$map@JVCBlendedParticleEffectSet@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@3@@std@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00469309, 60 bytes.
// Callees: WriteSLONG 0x00993EB0, CBlendedParticleEffectSet::TransferBinaryOut 0x00469345, std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29
#define FABLE_RETAIL_CBLENDEDPARTICLEEFFECTSET_TRANSFERBINARYOUT
#define FABLE_RETAIL_CPERSISTTRAITS_CBLENDEDPARTICLEEFFECTSET_BINARYOUT
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseMapBinaryOut<CBlendedParticleEffectSet, long, std::less<long> >(
    CDataOutputStream&, const std::map<long, CBlendedParticleEffectSet>&);
