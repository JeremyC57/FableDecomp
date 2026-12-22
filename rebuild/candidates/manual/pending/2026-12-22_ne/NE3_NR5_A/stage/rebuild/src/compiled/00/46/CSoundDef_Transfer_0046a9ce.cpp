// CSoundDef::Transfer(CPersistContext& context) -- persist the sound definition: the five entry vectors (sound banks, atmos banks, music, music sets, reverb environments) and three floats with zero defaults
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046A9CE, length 149 bytes (virtual, `?Transfer@CSoundDef@@UAEXAAVCPersistContext@@@Z`).
// Callees: the per-vector CPersistContext transfer instantiations 0x0046AA63 / 0x0046AFC6 / 0x0046B3F4 / 0x0046B92A / 0x0046BE1F
// (CPersistContext::TransferVector<T>(vector<T>&), each CheckCRC("") + load/save),
// CPersistContext::Transfer<float>(name, value, default) @ 0x00410620 with "AtmosListenerDampingMin" / "...Range" / "DistanceModelCurve".
// Layout: Ego_r.pdb CSoundDef vectors at +0x40.. (16-byte); retail is 4 bytes lower with 12-byte vectors: +0x3c..+0x6c, floats +0x78/+0x7c/+0x80.
// TU: the 0x0046xxxx definition module (`optimize("y", off)` + `("s", on)`); the zero default lives in the dead `context` slot.
// Leaf: ?Transfer@CSoundDef@@UAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#include "engine/CSoundDef.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

void CSoundDef::Transfer(CPersistContext& context)
{
    context.TransferVector(SoundBankEntries);
    context.TransferVector(AtmosBankEntries);
    context.TransferVector(MusicEntries);
    context.TransferVector(MusicSetEntries);
    context.TransferVector(ReverbEnvironmentEntries);
    context.Transfer("AtmosListenerDampingMin", AtmosListenerDampingMin, 0.0f);
    context.Transfer("AtmosListenerDampingRange", AtmosListenerDampingRange, 0.0f);
    context.Transfer("DistanceModelCurve", DistanceModelCurve, 0.0f);
}
