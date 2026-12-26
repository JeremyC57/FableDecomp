// CStreamSoundBank::CreateBufferedSample(format, position, headerSize, compressed): a new sample in memory, 0x2C bytes.
// Leaf: ?CreateBufferedSample@CStreamSoundBank@@QAEPAUCSample@@PBUCAudioFormat@@KJJ@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E7E0, 117 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by CStreamLoadHandler::Process 0x00C267E0 with 0x24 bytes of header.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?Create@CFactory_00c0e7e0@@QAEPAUCObject_00c0e7e0@@PAX000@Z.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

CSample* CStreamSoundBank::CreateBufferedSample(const CAudioFormat* format, unsigned long position, long headerSize, long compressed)
{
    return new CBufferedSample(this, position, headerSize, compressed, *format);
}
