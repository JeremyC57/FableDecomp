// CAudioSource::GetSampleData(CAudioSample* sample, void** data) -- source slot 19: hand back the sample's PCM as stored (+0x30); always succeeds
// Leaf: ?GetSampleData@CAudioSource@@UAEJPAUCAudioSample@@PAPAX@Z
// Grade: MATCH (fg a1, stock flags)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C724F0, 18 bytes, thiscall `ret 8` (`this` unused).
// Identity: slot 19 (+0x4C) of the OpenAL source vtable 0x012BEE40 (reference 0x012BEE8C; the class of the landed CAudioSource rows:
//   slot 1 Initialise 0x00C72930, slot 2 Stop 0x00C72620, slot 8 Update 0x00C72FE0, slot 14 Rewind 0x00C72800) and, inherited, of
//   0x012B8CC8 (reference 0x012B8D14). The derived table 0x012B8D48 overrides the slot with the landed
//   ?GetSampleData@CAudioDeviceOpenAL@@UAEJPAUCAudioSample@@PAPAX@Z 0x00C73340, whose two-channel path is this body; one virtual
//   slot, one method name and signature, so the override's spelling and its sample model are used here.
// Name: descriptive (libpk audio, no PDB/RTTI; rebuild/oracles/descriptive_names.tsv line for 0x00C73340, vendor rule).
// Layout (descriptive, as the landed 0x00C73340 row): the sample keeps its CSampleData at +0x30, source PCM first.
struct CSampleData {
    void* m_pSource;                       // +0x00 (sample +0x30)
    void* m_pConverted;                    // +0x04
};
struct CAudioSample {
    unsigned char _pad00[0x30];
    CSampleData m_data;                    // +0x30
};
struct CAudioSource {
    virtual long GetSampleData(CAudioSample* sample, void** data);   // slot 19 in retail; one slot here
};
long CAudioSource::GetSampleData(CAudioSample* sample, void** data)
{
    *data = sample->m_data.m_pSource;
    return 0;
}
