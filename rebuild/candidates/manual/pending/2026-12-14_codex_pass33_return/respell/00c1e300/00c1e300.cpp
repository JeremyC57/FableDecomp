// Leaf: ?SyncLoad16BitData@CDriver@@UAEHPAXAAI1@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: private audio types inferred from the five LHA::CDriver slots, format arithmetic and stream alignment.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

#include "libpk/CStreamBlockReader.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;
#include <string.h>
void* __cdecl operator new[](unsigned int);
long __fastcall ReadChunkExtent_00c347b0(void*, void*, long*, long*);
long __fastcall DecodeAdpcmToPcm(CAudioFormat*, const void*, void*, unsigned long);

int CDriver::SyncLoad16BitData(void* buffer, unsigned int& offset, unsigned int& size)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (m_pSample->CopyData(buffer) < 0)
        return -1;

    CAudioFormat format = m_pSample->m_format;
    offset = m_pSample->GetHeaderSize() + m_pSample->GetStreamBlockPrefix();
    format.m_length -= m_pSample->GetHeaderSize();
    if (m_pSample->IsCompressed()) {
        long start, length;
        unsigned char* source = static_cast<unsigned char*>(buffer) + offset;
        if (ReadChunkExtent_00c347b0(source, reinterpret_cast<void*>(format.m_length), &start, &length) < 0)
            return -1;
        offset += start;
        format.m_length = length;
    }
    if (format.m_codec) {
        unsigned long capacity = format.GetPCMBufferSize();
        unsigned char* encoded = new unsigned char[capacity];
        memcpy(encoded, static_cast<unsigned char*>(buffer) + offset, format.m_length);
        long result = DecodeAdpcmToPcm(&format, encoded, buffer, capacity);
        delete[] encoded;
        offset = 0;
        if (result < 0)
            return -1;
    }
    size = format.m_length;
    return 0;
}
