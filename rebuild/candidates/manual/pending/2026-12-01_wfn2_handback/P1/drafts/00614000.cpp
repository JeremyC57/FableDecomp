// CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::TransferOut(CPersistContext& context, CCharString& out, long index) -- writes mini-map marker `index` as text through a default CPersistTraits<CUIMiniMapMarker>
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614000, 120 bytes (+8 int3 padding), `ret 0Ch`.
// Identity: Ego_r.pdb / FableWin.pdb ?TransferOut@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXAAVCPersistContext@@
//   AAVCCharString@@J@Z (private virtual); Persist WRITE hook (vtable 0x01257164 slot 2; slot 3 is TransferIn 0x00615920, slot 1
//   Resize 0x006193B0, slot 0 Size 0x00613FE0).
// Callees: 0x0099EBF0 CCharString::CCharString(const char*, long) with "" (the record's inline default constructor builds UIDefName
//   in place); 0x00614080 CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferOut(CPersistContext&, CCharString&,
//   const CUIMiniMapMarker&) (Ego_r.pdb, thiscall, `ret 0Ch`); 0x0099EAE0 CCharString::~CCharString (the implicit traits destructor).
//   The module is built without C++ exceptions (no EH frame around the string).
// wfn2 WN2A (2026-12-01): moved off the global stand-ins (non-template CPersistContext_TransferableVector, global struct
//   CUIMiniMapMarker, pointer parameters) onto engine/CPersistContext_TransferableVector.h, engine/CPersistTraits.h and
//   engine/CTCInventoryMap.h: self ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z
//   -> the PDB spelling above; callee -> ?TransferOut@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCUIMiniMapMarker@CTCInventoryMap@@@Z.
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

template<> void CPersistContext_TransferableVector<CTCInventoryMap::CUIMiniMapMarker>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<CTCInventoryMap::CUIMiniMapMarker> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
