// CBankProcessor::AddDriver(const SDriverRecord* record) -- look the driver record's sample up in the sample map (logging "Could not find resource number <n>" when it is missing); when the record carries play parameters (flag 4), fill a CSoundPlayParameters block from it, gated by the processor's options, create the driver through the bank (CStreamSoundBank) and add it to the driver map under the record's number
// Flags: /O2 /Oy
// Leaf: ?AddDriver@CBankProcessor@@QAEXPBUSDriverRecord@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2E2B0, 455 bytes, __thiscall, `ret 4`.
// Naming (sweep1, 2026-10-25): was landed as `ResourceProcessor_00c2e2b0::Process` (owner unknown at the time; the
//   manifest's "C3DAnimationSequence_ProcessResourceChunk" is propagated). Descriptive (no PDB covers libpk). Chunk 436:
//   its only caller is the landed CBankProcessor::AddDrivers 0x00C2E480 (one call per record of the bank data's driver
//   list); `this` is the bank processor built by 0x00C2E0C0 (manager +4, load log +8, driver map +0x0c, sample map
//   +0x3c, options +0x74..+0x78).
// Respelt onto the shared headers (advisor kit t07, 2026-12-15, RULINGS A3.3): the play-parameter setters now carry the one name each
//   address has in the landed CSoundPlayParameterOverride::ApplyTo 0x00C20580 and CSoundTemplateRecord::FillPlayParameters 0x00C35770
//   (libpk/CSoundPlayParameters.h). The old local model named 0x00C1BB80 / 0x00C1BBA0 SetLoopStart / SetLoopEnd(unsigned); both take a
//   float (each passes its argument to 0x00C1BA20, whose `fld dword ptr [esp+4]` scales it and calls _ftol into the word at +0x10 /
//   +0x12), and ApplyTo calls them as SetMinDist / SetMaxDist(GetMinDist() / GetMaxDist()). So the record's +0x24 / +0x28 are the float
//   min / max distances (flag bits 0x10 / 0x20), as libpk/CBankProcessor.h's SDriverRecord already spells them; the raw `push dword ptr`
//   of each is VC7.1's float pass. Body from the Codex pass 33 unit respell/00c2e2b0 (the 00C3B160 / 00C3AB50 owners' own spellings for
//   the two maps). Same bytes; the call relocations change names only (the kit's RENAME.tsv).
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_BANK_CLASS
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
        void* driver = ((CStreamSoundBank*)m_pManager)->CreateDriver((CSample*)sample, p);
        ((CIndexMap_00c3ab50*)&m_drivers)->Add(m_pLog, driver, record->m_number);
    }
}
