// CSoundDef::operator=(const CSoundDef&) -- memberwise copy: the parent def part, the five entry vectors, then the atmos damping pair and the distance-model curve; returns *this
// Leaf: ??4CSoundDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00460A61, 105 bytes; size TU (every copy goes through eax)
// Identity: the 5-byte `jmp 0x00460A61` right before it is slot 19 (Copy) of CSoundDef's class table 0x012349B4.
// Callees: CParentDefClassBase::operator= 0x00431ED0; operator= of vector<CSoundBankEntry> 0x00460ACA, vector<CAtmosBankEntry> 0x00460C41,
//   vector<CMusicEntry> 0x00460D75, vector<CMusicSetEntry> 0x00460EB5 and vector<CReverbEnvironmentEntry> 0x00461017.
// Form: engine/CSoundDef.h with the vectors of the real entry types.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_COPY_DECLS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/CSoundDef.h"

CSoundDef& CSoundDef::operator=(const CSoundDef& other)
{
    CParentDefClassBase::operator=(other);
    SoundBankEntries = other.SoundBankEntries;
    AtmosBankEntries = other.AtmosBankEntries;
    MusicEntries = other.MusicEntries;
    MusicSetEntries = other.MusicSetEntries;
    ReverbEnvironmentEntries = other.ReverbEnvironmentEntries;
    AtmosListenerDampingMin = other.AtmosListenerDampingMin;
    AtmosListenerDampingRange = other.AtmosListenerDampingRange;
    DistanceModelCurve = other.DistanceModelCurve;
    return *this;
}
