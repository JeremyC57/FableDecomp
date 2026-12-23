// Leaf: ??$GetDef@VCInventoryCategoryDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCInventoryCategoryDef@@@@@Z
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

class CInventoryCategoryDef;

// Fidelity: scaffolding, not retail. A forced-inline, pick-any specialization for this row's unused copy of CDefPointer<const CInventoryCategoryDef>::SetDynamicCast,
// which GetDef expands. Retail's GetDef keeps ebp as a frame pointer (optimize("y", off) above) and the home 0x005C09F6 has none; the row's own end-of-TU instance
// takes the frame pointer, so a link that took it before the home would not keep retail's bytes. An explicit specialization takes the optimize mode at its own point.
// Body: SetDynamicCast of engine/CDefPointer.h (FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD), token for token. The form of the header's own
// specializations for CCreatureDef and CBonusItemDef. Failed forms: extern template of the member (VC7.1 stops with an internal error); no landed opt-in for this type.
#ifdef _MSC_VER
#pragma optimize("y", on)
#endif
template<> template<> FABLE_FORCEINLINE void CDefPointer<const CInventoryCategoryDef>::SetDynamicCast<const CDefClassBase>(const CDefPointer<const CDefClassBase>& other)
{
    if (Object != other.InternalGetObject()) {
        Release();
        Object = other.InternalGetObject();
        if (Object) Object->AddRef();
    }
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif

template bool CDefinitionManager::GetDef<CInventoryCategoryDef>(long, CDefPointer<const CInventoryCategoryDef>*) const;
