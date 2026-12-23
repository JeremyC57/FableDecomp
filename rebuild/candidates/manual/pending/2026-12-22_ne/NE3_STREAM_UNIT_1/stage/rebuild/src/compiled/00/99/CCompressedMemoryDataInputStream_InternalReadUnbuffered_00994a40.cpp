// CCompressedMemoryDataInputStream::InternalReadUnbuffered(unsigned char*, long) -- inflate straight into the caller's buffer and assert that the whole request was produced
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00994A40, length 50 bytes (+ int3 padding).
// Callees: CCompressorZlib::DecompressStream(void*, ulong, bool*) @ 0x00A3A840 on the owned compressor
// (Compressor_ptr at +0x20 of engine/CCompressedMemoryDataInputStream.h), and the assertion hook at
// 0x013BC9FC (called when installed and the byte count differs from the request). The end-of-stream
// flag is a 1-byte local in the high byte of the frame slot (`lea eax,[esp+7]`), cleared after the
// pushes; the requested size stays in esi for the compare. Decorated name in the manifest:
// ?InternalReadUnbuffered@CCompressedMemoryDataInputStream@@EAEXPAEJ@Z (private, void, uchar*, long).
// NF176 (2026-11-20, q5003): the CCompressorZlib_Calls stand-in is gone: the compressor is the shared engine/CCompressorZlib.h class
//   (FABLE_RETAIL_CACOMPRESSOR / _CCOMPRESSORZLIB / _STREAM), whose Ego_r.pdb / FableWin.pdb DecompressStream takes the end-of-stream flag
//   by reference: 0x00A3A840 binds ?DecompressStream@CCompressorZlib@@QAEKPAXKAA_N@Z (was ?DecompressStream@CCompressorZlib_Calls@@QAEKPAXKPA_N@Z).
// Leaf: ?InternalReadUnbuffered@CCompressedMemoryDataInputStream@@EAEXPAEJ@Z
// On the shared class since kit NE3_STREAM_UNIT_1 (Ego_r.pdb and FableWin.pdb; slot 10 of table 0x0129A758); was a row-local copy of the layout.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM
#include "engine/CCompressorZlib.h"
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK   // CAFile::m_errorCallback 0x013BC9FC
#include "engine/CAFile.h"
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM
#include "engine/CCompressedMemoryDataInputStream.h"

void CCompressedMemoryDataInputStream::InternalReadUnbuffered(unsigned char* dest, long size)
{
    bool endOfStream = false;
    unsigned long bytesProduced = Compressor->DecompressStream(dest, size, endOfStream);
    if (bytesProduced != (unsigned long)size)
        CAFile::DoErrorCallback();
}
