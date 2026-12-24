// CAppearanceModifierGraphics::TransferBinaryIn(CMemoryDataInputStream& stream) -- read the entries: the count, a resize filled with zeroed entries, the raw block
// Leaf: ?TransferBinaryIn@CAppearanceModifierGraphics@@QAEXAAVCMemoryDataInputStream@@@Z
// Name: Ego_r.pdb and FableWin.pdb; landed caller CPersistContext::Transfer<CAppearanceModifierGraphics> 0x0046FE40. The class is its one vector (Graphics +0x00).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046FEE9, 231 bytes, `ret 4` (__fastcall on the vector itself, the stream on the stack).
// Callers: 0x0046FE40 with the value in ecx; the write twin is 0x0046FE8A.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inline Read's slow path, x2),
//   vector::resize(unsigned long, const T&) @ 0x0046FFD0.
// Layout: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0xC, SourceChunkBytesRemaining +0x14).
// Shape: the WoundMorphs read idiom (landed 0x00757990): count read into the dead stream-argument slot, resize with a
//   value-initialised element temporary (`rep stosd` x6 at [ebp-1Ch]), data = `size() > 0 ? first : (void*)this`,
//   `if (bytes > 0)` Read(data, bytes) with the `size <= remaining` test and the intrinsic memcpy; `this` is spilled
//   to [ebp-4] across the first read. Size-optimised TU: #pragma optimize("s", on) (ebp frame, `leave`).
#include "fable_compiler.h"
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_APPEARANCE_MODIFIER_TRANSFERBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY      // resize(n, x) 0x0046FFD0 out of line
#include "engine/CAppearanceModifierGraphics.h"
#pragma optimize("s", on)
#define FABLE_CDATAINPUTSTREAM_FRIEND struct CDataInputStreamReader   // reaches the private CDataInputStream::ReadWithSrcChunkOverflow (0x00993CA0)
#include "engine/CDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

struct CDataInputStreamReader : CDataInputStream {
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 position) { return position >= 0 && position <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(StreamPos + size);
        if (!IsValidPosition(newPosition))
            return;
        if (size <= SourceChunkBytesRemaining) {
            memcpy(buffer, CurrentSourcePtr, size);
            CurrentSourcePtr = (unsigned char*)CurrentSourcePtr + size;
            SourceChunkBytesRemaining -= size;
            StreamPos += size;
        }
        else
            ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
};

void CAppearanceModifierGraphics::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    CDataInputStreamReader* in = (CDataInputStreamReader*)&stream;
    unsigned long count;
    in->Read(&count, sizeof(count));
    Graphics.resize(count, CEntry());
    CEntry* elements = Graphics.size() > 0 ? &*Graphics.begin() : (CEntry*)this;
    long bytes = Graphics.size() * sizeof(CEntry);
    if (bytes > 0)
        in->Read(elements, bytes);
}
