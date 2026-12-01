// CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>::TransferOut(CPersistContext& context, CCharString& out, long index) -- writes map region record `index` as text through a default CPersistTraits<CUIRegionInfo>
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614230, 85 bytes (+11 int3 padding), `ret 0Ch`.
// Identity: Ego_r.pdb / FableWin.pdb ?TransferOut@?$CPersistContext_TransferableVector@VCUIRegionInfo@CTCInventoryMap@@@@EAEXAAVCPersistContext@@
//   AAVCCharString@@J@Z (private virtual); Persist WRITE hook (vtable 0x01257178 slot 2; slot 3 is TransferIn 0x00615E10, slot 1
//   Resize 0x00619420, slot 0 Size).
// Callee: 0x00614290 CPersistTraits<CTCInventoryMap::CUIRegionInfo>::TransferOut(CPersistContext&, CCharString&, const CUIRegionInfo&)
//   (Ego_r.pdb, thiscall, `ret 0Ch`) on a frame traits object whose DefaultVal is the inline zeroing CUIRegionInfo() (ten stores).
// wfn2 WN2A (2026-12-01): moved off the global stand-ins (non-template CPersistContext_TransferableVector, global struct
//   CUIRegionInfo, pointer parameters) onto engine/CPersistContext_TransferableVector.h, engine/CPersistTraits.h and
//   engine/CTCInventoryMap.h: self ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z
//   -> the PDB spelling above; callee -> ?TransferOut@?$CPersistTraits@VCUIRegionInfo@CTCInventoryMap@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCUIRegionInfo@CTCInventoryMap@@@Z.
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

template<> void CPersistContext_TransferableVector<CTCInventoryMap::CUIRegionInfo>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<CTCInventoryMap::CUIRegionInfo> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
