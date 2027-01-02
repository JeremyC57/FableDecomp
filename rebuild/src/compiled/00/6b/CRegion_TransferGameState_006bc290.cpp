// CRegion::TransferGameState(CPersistContext& context) -- persist the region's three game-state switches (appear on the world map, creature generation, sound themes)
// Leaf: ?TransferGameState@CRegion@@QAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BC290, 182 bytes (+ int3 padding), `ret 4` (thiscall).
// Callers: four sites, 0x004FDF25 / 0x004FDFC6 / 0x00507A7A / 0x00507B6E (the world-map region load/save loops).
// Identity: Ego_r.pdb ?TransferGameState@CRegion@@QAEXAAVCPersistContext@@@Z.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<bool>::TransferBinaryIn 0x00403EB0, CDataOutputStream::WriteEBOOL 0x00993E30.
// Shape: each member runs CPersistContext::Transfer(value) of the shared header, expanded in place: the check, then mode 2 loads through the traits and mode 3 saves.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_TRANSFERGAMESTATE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CRegion.h"
#include "engine/CPersistContext.h"

void CRegion::TransferGameState(CPersistContext& context)
{
    context.Transfer(AppearOnWorldMap);
    context.Transfer(CreatureGenerationEnabled);
    context.Transfer(SoundThemesEnabled);
}
