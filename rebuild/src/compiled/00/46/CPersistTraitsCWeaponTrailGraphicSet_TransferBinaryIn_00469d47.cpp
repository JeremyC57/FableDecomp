// CPersistTraits<CTextureReplacementDef::CEntry>::TransferBinaryIn(CMemoryDataInputStream&, CEntry&) -- read the two texture numbers
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCEntry@CTextureReplacementDef@@@@QAEXAAVCMemoryDataInputStream@@AAVCEntry@CTextureReplacementDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469D47, size-optimised unit.
// Identity: called by GFSerialiseVectorBinaryIn<CTextureReplacementDef::CEntry> 0x00469CB2 for every element.
// Was a stand-in for CWeaponTrailGraphicSet, another record of two longs.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CTextureReplacementDef.h"             // CEntry: 8 bytes, OriginalTexture and NewTexture (Ego_r.pdb)
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template <> void CPersistTraits<CTextureReplacementDef::CEntry>::TransferBinaryIn(CMemoryDataInputStream& is, CTextureReplacementDef::CEntry& value)
{
    value.OriginalTexture = is.ReadSLONG();
    value.NewTexture = is.ReadSLONG();
}
