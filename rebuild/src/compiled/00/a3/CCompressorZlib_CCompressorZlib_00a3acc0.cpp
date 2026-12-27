// CCompressorZlib::~CCompressorZlib() -- if a zlib session is open, end it (deflateEnd when compressing; else inflateEnd and clear the stream buffers), then the implicit CACompressor destructor frees OwnWorkspace and runs ~CBaseClass
// Leaf: ??1CCompressorZlib@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3ACC0, 91 bytes, thiscall, tail `jmp ~CBaseClass`.
// Identity (proven): stores vtable 0x01245974 first (RTTI .?AVCCompressorZlib@@ : CACompressor : CBaseClass, rtti-vtables.tsv /
//   rtti_bases.tsv); callers are the slot-0 `??_G` 0x0052AE40 and twelve owners destroying CCompressorZlib members / locals
//   (0x0051F8F9 .. 0x009C7255). Ego_r.pdb (0x00B95B10) and FableWin.pdb (0x031FA2D0) spell ??1CCompressorZlib@@UAE@XZ (the
//   binding exists). Its two arms are the landed FinishCompressStream 0x00A3A930 and FinishDecompressStream 0x00A3ABB0 of the
//   same TU, expanded inline.
// Callees: z_deflateEnd 0x00C00AE0 and z_inflateEnd 0x00C038D0 (zlib 1.2.1 built with Z_PREFIX: Ego_r / FableWin _z_deflateEnd /
//   _z_inflateEnd), free 0x00BFEA14 (OwnWorkspace's block), CBaseClass::~CBaseClass 0x0099A2E0.
// Shape: user destructor `if (ZlibInitialised) { if (Compressing) FinishCompressStream(); else FinishDecompressStream(); }`;
//   both members (and SetupStream, which clears next_in / next_out / avail_in / avail_out through the z_stream reference)
//   are defined earlier in the TU and auto-inlined, their own ZlibInitialised tests folded into the outer one and their
//   `ZlibInitialised = false` stores merged at the join. CACompressor's destructor is implicit (no 0x0129B424 store): its
//   vector<unsigned char> OwnWorkspace (STLport, +0x10) frees its block, then ~CBaseClass.
// Layout (retail 0x58, the landed ctor 0x0052ADA0): CACompressor 0x1c (Workspace +4, WorkspaceSize +8, CompressionOn +0xc,
//   OwnWorkspace +0x10), Stream z_stream_s +0x1c, ZlibInitialised +0x54, Compressing +0x55, ErrorFlag +0x56.
//   engine/CCompressorZlib.h flattens the vptr and the base into pads (header debt).
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_INPUT
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT
#include "engine/CCompressorZlib.h"

typedef z_stream_s* z_streamp;
extern "C" int __cdecl z_deflateEnd(z_streamp strm);        // 0x00C00AE0
extern "C" int __cdecl z_inflateEnd(z_streamp strm);        // 0x00C038D0

void CCompressorZlib::SetupStream(z_stream_s& stream, const void* input, unsigned long inputSize, void* output, unsigned long outputSize)
{
    stream.next_in = (unsigned char*)input;
    stream.next_out = (unsigned char*)output;
    stream.avail_in = inputSize;
    stream.avail_out = outputSize;
}

void CCompressorZlib::FinishCompressStream()
{
    if (ZlibInitialised) {
        z_deflateEnd(&Stream);
        ZlibInitialised = false;
    }
}

void CCompressorZlib::FinishDecompressStream()
{
    if (ZlibInitialised) {
        z_inflateEnd(&Stream);
        SetupStream(Stream, 0, 0, 0, 0);
        ZlibInitialised = false;
    }
}

CCompressorZlib::~CCompressorZlib()
{
    if (ZlibInitialised) {
        if (Compressing)
            FinishCompressStream();
        else
            FinishDecompressStream();
    }
}