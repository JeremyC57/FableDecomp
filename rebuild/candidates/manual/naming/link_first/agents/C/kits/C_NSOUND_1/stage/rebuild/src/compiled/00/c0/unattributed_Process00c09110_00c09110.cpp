// Leaf: ?ExtractMetaData@CSoundSystem@@UAE_NPBGAAVCBinaryDataWriter@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_PKCBINARYDATAWRITERSTREAM
#include "libpk/CSoundSystem.h"
extern PKCCriticalSection g_soundSystemLock;

class PKCFileManager;
bool FABLE_FASTCALL ExtractBankMetaData(PKCFileManager* files, const unsigned short* path, unsigned int bufferSize, PKSerialiseCWriter* writer);   // 0x00C172F0

bool CSoundSystem::ExtractMetaData(const unsigned short* fileName, LHA::CBinaryDataWriter& output)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    PKCBinaryDataWriterStream writer(&output);
    return ExtractBankMetaData(reinterpret_cast<PKCFileManager*>(Loader), fileName, Capacity, &writer);
}
