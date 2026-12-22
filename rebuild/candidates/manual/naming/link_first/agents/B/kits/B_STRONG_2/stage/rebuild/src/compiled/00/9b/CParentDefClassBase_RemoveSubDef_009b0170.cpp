// CParentDefClassBase::RemoveSubDef(const CCharString&) -- erase the sub-def map range keyed by CRC(name) (LowerBound/UpperBound + __copy over the tail), then sort the map if dirty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B0170, length 138 bytes (padded to 144).
// Leaf: ?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z
// Callees: Calc @ 0x004014A0, CVectorMap::LowerBound @ 0x009B20D0, CVectorMap::UpperBound @ 0x009B2190,
// STLport __copy(first, last, result, random_access_iterator_tag, ptrdiff_t*) @ 0x009B1620 (manifest label
// "_Copy_impl<CGenerationPos*>" is a byte-twin), the map's sort @ 0x009B84C0.
// Shape: CVectorMap::EraseFromKey (engine/CVectorMap.h) names the UpperBound result before the
// __copy pushes and keeps the old end in ebx; Update sorts when dirty, as in AddSubDef.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_ERASEFROMKEY
#define FABLE_RETAIL_CVECTORMAP_INSERT
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

void CParentDefClassBase::RemoveSubDef(const CCharString& name)
{
    SubDefInfoMap.EraseFromKey(name.GetCRC());
    SubDefInfoMap.Update();
}
