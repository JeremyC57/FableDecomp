// CDataInputStream::Read3DVector() -- read X, Y then Z and return the 3D vector by value
// Leaf: ?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009950F0, 288 bytes (+ int3 padding), `ret 4` (thiscall on the stream, hidden result pointer).
// Identity: Ego_r.pdb name set ?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ. The manifest's
//   "CPersistTraits<CBrainUpdateZone>::TransferBinaryIn" is propagated: the 23 callers (the landed particle readers
//   CPSCAttractor::ReadBinary 0x00B18390, CParticleSystem::ReadBinary 0x00AF4660, CPSCSplineBase::ReadBinary 0x00B22B40,
//   CPersistContext::Transfer<C3DVector> 0x004859AD) all call it as CDataInputStream::Read3DVector.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (x3, the slow path of the inlined Read).
// Layout: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0xC, SourceChunkBytesRemaining +0x14).
// Shape: the landed Read2DVector 0x00995030 with a third coordinate: three inlined Read calls into three float frame
//   locals, then the result is built from them (X via fld/fstp, Y and Z through GPRs) and its address returned.
//   Speed-optimised (default) TU, the same as the other 0x0099xxxx readers.
#include "fable_compiler.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM_FLAT_READ3DVECTOR_ONE
#define FABLE_CDATAINPUTSTREAM_FRIEND struct CDataInputStreamReader
#include "engine/CDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

#include "engine/C3DVector.h"

struct CDataInputStreamReader : CDataInputStream {
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(StreamPos + size);
        if (!IsValidPosition(newPosition))
            return;
        if (SourceChunkBytesRemaining >= size) {
            memcpy(buffer, CurrentSourcePtr, size);
            CurrentSourcePtr = (unsigned char*)CurrentSourcePtr + size;
            SourceChunkBytesRemaining -= size;
            StreamPos += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
    FABLE_FORCEINLINE float ReadFloat() { float value; Read(&value, sizeof(value)); return value; }
};

C3DVector CDataInputStream::Read3DVector()
{
    CDataInputStreamReader& reader = static_cast<CDataInputStreamReader&>(*this);
    float x = reader.ReadFloat();
    float y = reader.ReadFloat();
    float z = reader.ReadFloat();
    return C3DVector(x, y, z);
}