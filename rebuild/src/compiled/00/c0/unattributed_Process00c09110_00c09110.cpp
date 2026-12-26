// Leaf: ?ExtractMetaData@CSoundSystem@@UAE_NPBGAAVCBinaryDataWriter@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_PKCBINARYDATAWRITERSTREAM
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_lock_0143bb14;

bool FABLE_FASTCALL Process_00c172f0(CProcessor_00c09110*, void*, void*, CRequest_00c09110*);

bool CSoundSystem::ExtractMetaData(const unsigned short* fileName, LHA::CBinaryDataWriter& output)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    PKCBinaryDataWriterStream request(&output);
    return Process_00c172f0(Loader, const_cast<unsigned short*>(fileName),
                            reinterpret_cast<void*>(Capacity), &request);
}
