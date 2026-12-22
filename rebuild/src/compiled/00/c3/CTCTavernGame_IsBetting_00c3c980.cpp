// CCodaObjectList::IsCreated() const -- the list was built: it holds objects or keeps a free count
// Leaf: ?IsCreated@CCodaObjectList@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C980, thiscall.
// Name (descriptive, one source: GameCODA SDK 2.10): CODAApi.lib ObjectList.obj exports this symbol with a byte-identical body, no relocations; the
//   neighbours 0x00C3C930..0x00C3CA50 are landed CCodaObjectList members.
#define FABLE_RETAIL_CCODAOBJECTLIST_ISCREATED
#include "engine/CCodaContext.h"

bool CCodaObjectList::IsCreated() const
{
    return m_nObjects != 0 || m_nFree >= 0;
}
