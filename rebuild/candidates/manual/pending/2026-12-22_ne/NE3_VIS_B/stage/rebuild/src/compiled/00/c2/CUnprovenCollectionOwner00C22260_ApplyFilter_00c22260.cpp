// CSoundEventSet::ReleaseBankBuffers(CStreamSoundBank* bank) -- send the visitor 0x012B3858 over the loading buffers (+0x2E8): every buffer that holds a sample of the bank lets it go
// Leaf: ?ReleaseBankBuffers@CSoundEventSet@@QAEXPAVCStreamSoundBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C22260, 80 bytes, thiscall `ret 4`, EH-framed.
// Identity: the only caller CSoundEventManager::ReleaseBank 0x00C12140 passes its bank on its event set (manager +0x2C). libpk has no PDB or RTTI; the names are
//   descriptive (was the stand-in CUnprovenCollectionOwner_00C22260::ApplyFilter).
// Shape: the constructor 0x00C22240 is a same-TU noinline body compiled first, so VC7.1 keeps `this` in edx across the call.
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_BANK_VISITORS
#include "libpk/CSoundEventSet.h"
#include "libpk/CSoundEventSetVisitors.h"

__declspec(noinline) CReleaseBankBuffersVisitor::CReleaseBankBuffersVisitor(CStreamSoundBank* bank)
    : m_pBank(bank)
{
}

void CSoundEventSet::ReleaseBankBuffers(CStreamSoundBank* bank)
{
    CReleaseBankBuffersVisitor visitor(bank);
    LoadingBuffers.ForEach(&visitor);
}
