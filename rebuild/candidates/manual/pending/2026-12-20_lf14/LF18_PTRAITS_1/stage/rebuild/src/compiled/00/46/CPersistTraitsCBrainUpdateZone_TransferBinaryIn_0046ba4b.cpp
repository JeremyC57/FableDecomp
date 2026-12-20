// CPersistTraits<CMusicSetEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CMusicSetEntry& value) -- binary read of one music-set entry: NormalMusicID, DangerMusicID, LoopCount through the inlined 4-byte stream read
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCMusicSetEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCMusicSetEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046BA4B, 270 bytes, `ret 8` (traits `this` unused).
// Identity (LF18, kit LF18_PTRAITS_1): FableWin.pdb ?TransferBinaryIn@?$CPersistTraits@VCMusicSetEntry@@@@QAEXAAVCMemoryDataInputStream@@
//   AAVCMusicSetEntry@@@Z (0x019D7F16) and the Ego_r.pdb definition_manager.obj proc list (CPersistTraits<CMusicSetEntry>::TransferBinaryIn,
//   0x004697AA, ICF-folded there with the CBrainUpdateZone instance). Its only caller is GFSerialiseVectorBinaryIn<CMusicSetEntry> 0x0046B9B0
//   (call at 0x0046BA3B), reached from the landed CSoundDef::Transfer 0x0046A9CE through 0x0046B92A on this+0x60 = CSoundDef::MusicSetEntries
//   (Ego_r vector<CMusicSetEntry>); vector<CMusicSetEntry>::erase 0x0046BBA2 follows. CMusicSetEntry and CBrainUpdateZone are both three longs,
//   so this body is byte-identical to CPersistTraits<CBrainUpdateZone>::TransferBinaryIn 0x00466C8E (the only other such body in Fable.exe);
//   was that instance's spelling (pointer form), a group-1 collision.
// Callee: 0x00993CA0 CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) when the chunk runs out.
// Shape: CMemoryDataInputStream::Read inlined three times through ReadSLONG (each long read into the dead stream-argument slot [ebp+8]).
//   EBP frame + size TU (`#pragma optimize("y", off)` + `("s", on)`), as the HEAD row.
// Linkage: Ego_r's line records put the body in sound_def.hpp (lines 259-263), a header body (pick-any in retail); this row keeps the landed
//   family form of 0x0067F430 (a strong explicit specialisation of the shared CPersistTraits<T> member), family-wide follow-up.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES       // CMusicSetEntry (Ego_r layout: NormalMusicID +0, DangerMusicID +4, LoopCount +8)
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CSoundDef.h"

template<> void CPersistTraits<CMusicSetEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CMusicSetEntry& value)
{
    value.NormalMusicID = stream.ReadSLONG();
    value.DangerMusicID = stream.ReadSLONG();
    value.LoopCount = stream.ReadSLONG();
}
