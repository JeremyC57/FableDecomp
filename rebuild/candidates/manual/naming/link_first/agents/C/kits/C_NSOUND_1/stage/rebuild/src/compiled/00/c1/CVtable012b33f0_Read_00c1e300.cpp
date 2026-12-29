// CDriver::SyncLoad16BitData(void* buffer, unsigned int& offset, unsigned int& size) -- under the library lock: read the sample into buffer; take the data out of its chunk when the sample is compressed, and decode ADPCM to PCM in place; the start and the size of the data go to the two references; -1 on an error
// Leaf: ?SyncLoad16BitData@CDriver@@UAEHPAXAAI1@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E300, 450 bytes.
// Identity: slot 1 of the class table 0x012B33F0. The class implements LHA::CDriver: its table has the five slots of the interface (class records of FableWin.pdb and Ego_r.pdb),
//   in the same order, and the custom driver interface hands the object out as LHA::CDriver*. The name of the function is the interface's; the class name is descriptive.
// Naming (kit C_DRIVERTAB_1, 2026-12-26): the self was ?Read@CVtable_012b33f0@@UAEJPAXPAJ1@Z.
// Shape: the chunk source pointer is a named local (`mov ecx,[ebp]` stands before the pushes of the out-pointers); the buffer is released with scalar `delete` (??3); the `start` out-word
//   shares the dead argument slot of `offset`.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#include <string.h>
void* __cdecl operator new[](unsigned int size);         // 0x00BFEB22
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CCustomDriver.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

long __fastcall ReadChunkExtent_00c347b0(void* first, void* second, long* outStart, long* outEnd);   // 0x00C347B0
long __fastcall DecodeAdpcmToPcm(CAudioFormat* format, const void* source, void* destination, unsigned long destinationSize);   // 0x00C34630

int CDriver::SyncLoad16BitData(void* buffer, unsigned int& offset, unsigned int& size)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (m_pSample->CopyData(buffer) < 0)
        return -1;
    CAudioFormat format = m_pSample->m_format;
    offset = m_pSample->GetHeaderSize() + m_pSample->GetStreamBlockPrefix();
    format.m_length -= m_pSample->GetHeaderSize();
    if (m_pSample->IsCompressed()) {
        long start;
        long end;
        void* src = (char*)buffer + offset;
        if (ReadChunkExtent_00c347b0(src, (void*)format.m_length, &start, &end) < 0)
            return -1;
        offset += start;
        format.m_length = end;
    }
    if (format.m_codec != 0) {
        unsigned long pcmSize = format.GetPCMBufferSize();
        unsigned char* pcm = new unsigned char[pcmSize];
        memcpy(pcm, (char*)buffer + offset, format.m_length);
        long result = DecodeAdpcmToPcm(&format, pcm, buffer, pcmSize);
        delete pcm;
        offset = 0;
        if (result < 0)
            return -1;
    }
    size = format.m_length;
    return 0;
}
