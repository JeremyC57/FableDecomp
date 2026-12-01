// CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>::TransferIn(CPersistContext& context, CStringParser& parser, long index) -- parses map region record `index` through a default CPersistTraits<CUIRegionInfo>
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00615E10, 85 bytes (+11 int3 padding), `ret 0Ch`.
// Identity: Ego_r.pdb / FableWin.pdb ?TransferIn@?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@@@EAEXAAVCPersistContext@@
//   AAVCStringParser@@J@Z (private virtual); Persist READ hook (vtable 0x01257178 slot 3; slot 2 is TransferOut 0x00614230, slot 1
//   Resize 0x00619420, slot 0 Size).
// Callee: 0x00615E70 CPersistTraits<CTCInventoryMap::CUIRegionInfo>::TransferIn(CPersistContext&, CStringParser&, CUIRegionInfo&)
//   (Ego_r.pdb, thiscall, `ret 0Ch`) on a frame traits object whose DefaultVal is the inline zeroing CUIRegionInfo() (ten stores).
// wfn2 WN2A (2026-12-01): moved off the global stand-ins (non-template CPersistContext_TransferableVector, global struct
//   CUIRegionInfo, pointer parameters) onto engine/CPersistContext_TransferableVector.h, engine/CPersistTraits.h and
//   engine/CTCInventoryMap.h (T3 nf301 0x00615E70): self ?TransferIn@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCStringParser@@J@Z
//   -> the PDB spelling above; callee -> ?TransferIn@?$CPersistTraits@VCUIRegionInfo@CTCInventoryMap@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCUIRegionInfo@CTCInventoryMap@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONINFO_CTOR
#define FABLE_RETAIL_CTCINVENTORYMAP_PERSISTTRAITS
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CTCInventoryMap.h"

template<> void CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<CTCInventoryMap::CUIRegionInfo> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
