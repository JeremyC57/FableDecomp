// CPersistTraits<CEngineGraphic>::TransferBinaryIn(CMemoryDataInputStream* stream, CEngineGraphic* value) -- binary read of one engine graphic: the Type as a long, BankIndex, AnimStep, RenderSizeX, then the AdditiveAlpha byte as a bool
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067D830, 457 bytes, `ret 8` (traits `this` unused).
// Ego_r.pdb: ?TransferBinaryIn@?$CPersistTraits@VCEngineGraphic@@@@QAEXAAVCMemoryDataInputStream@@AAVCEngineGraphic@@@Z;
// CEngineGraphic (0x0E packed bytes) = { ulong BankIndex +0, float AnimStep +4, float RenderSizeX +8,
// bool AdditiveAlpha +0xC, uchar Type +0xD }. The order mirrors the landed TransferBinaryOut 0x0067D7D0 (WriteLong(Type),
// WriteULong(BankIndex), WriteFloat x2, WriteEBOOL).
// Callee: 0x00993CA0 CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) when the chunk runs out.
// Shape: the landed 0x007B42D0 speed-TU reader: CMemoryDataInputStream::Read inlined five times (`position += size`, the
// `lea ecx,[eax+4]` form), each scalar's local (a dword move from the chunk) shares the dead stream-argument slot; the
// Type long is truncated to its byte (`mov cl,[esp+10h] ; mov [ebp+0Dh],cl`), the bool is read as a byte and normalised
// (`test al,al ; setne`), its fast path keeping the dead local store and its own duplicated `pop ; ret 8` tail.
// No frame pointer (speed TU).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Method view over the shared engine header (Ego_r.pdb layout: position +4, chunkBase +0xC = current chunk read
//   pointer, chunkLength +0x14 = bytes left in the chunk); the overflow reader is CDataInputStream's.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00671600/respell/0067d830 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCEngineGraphic@@@@QAEXAAVCMemoryDataInputStream@@AAVCEngineGraphic@@@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_ENGINE_GRAPHIC_PASS33
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
void CPersistTraits<CEngineGraphic>::TransferBinaryIn(CMemoryDataInputStream& stream, CEngineGraphic& value)
{
    value.Type = static_cast<unsigned char>(stream.ReadSLONG());
    value.BankIndex = stream.ReadULONG();
    value.AnimStep = stream.ReadFloat();
    value.RenderSizeX = stream.ReadFloat();
    value.AdditiveAlpha = stream.ReadEBOOL();
}
