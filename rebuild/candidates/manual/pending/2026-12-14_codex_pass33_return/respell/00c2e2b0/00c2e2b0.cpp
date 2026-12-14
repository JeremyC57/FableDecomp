// Leaf: ?AddDriver@CBankProcessor@@QAEXPBUSDriverRecord@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"

// Names and signatures from the 00C3B160 and 00C3AB50 owners.
struct CIndexMap_00c3b160 { void* Get(unsigned long index); };
struct CIndexMap_00c3ab50 { void Add(CLoadLog*,void*,unsigned long); };

extern const float Scale_01230a5c, AngleScale_0129f780;

void CBankProcessor::AddDriver(const SDriverRecord* record)
{
    void* sample = ((CIndexMap_00c3b160*)&m_samples)->Get(record->m_sample);
    if (!sample) { m_pLog->AddMessage() << "Could not find resource number " << record->m_sample; return; }
    if (record->flags & 4) {
        CSoundPlayParameters p;
        p.SetInterruptable((record->flags >> 3) & 1);
        p.SetGroup(record->group);
        p.SetLoopCount(record->loopCount);
        if (record->flags & 32) p.SetMaxDist(record->maxDist);
        if (record->flags & 16) p.SetMinDist(record->minDist);
        p.SetPitch(record->pitch * Scale_01230a5c);
        p.SetPitchVar(record->pitchVar * Scale_01230a5c);
        if (record->priority) p.SetPriority(record->priority);
        if (record->frequencyDivisor != -1) p.SetProbability(1.0f / record->frequencyDivisor);
        p.SetGain(record->gain * AngleScale_0129f780);
        if (m_option74) p.SetGainSendFaders(record->gainSendFaders);
        if (m_option75) p.SetPitchSendFaders(record->pitchSendFaders);
        if (m_option77 && (record->flags & 1)) p.SetStreamed(true);
        if (m_option78 && (record->flags & 2)) p.SetPositional(true);
        void* driver = ((CScriptHost*)m_pManager)->CreateDriver((CSample*)sample, p);
        ((CIndexMap_00c3ab50*)&m_drivers)->Add(m_pLog, driver, record->m_number);
    }
}
