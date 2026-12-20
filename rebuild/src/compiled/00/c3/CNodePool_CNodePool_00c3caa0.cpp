// CCodaObjectList::~CCodaObjectList() -- destroy a GameCODA object list: release its storage when it still counts objects or has
//   recycling on (free count >= 0), then fall back to the CCodaObjectBase vftable
// Leaf: ??1CCodaObjectList@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CAA0, 86 bytes (+ int3 padding), thiscall, plain `ret`; EH frame (FuncInfo 0x0136F09C,
//   funclet 0x01214EE0, __ehhandler 0x01214EE8) around the base-class state.
// Name: GameCODA SDK 2.10 CODAApi.lib ObjectList.obj ??1CCodaObjectList@@UAE@XZ (strong COMDAT, 38 bytes): the same test and
//   ?Release@CCodaObjectList@@QAEXXZ call; retail is the /EHsc build of that body (the SDK object carries no EH frame). One source,
//   descriptive line. Was ??1CNodePool@@UAE@XZ (libpk light name).
// Model: engine/CCodaContext.h CCodaObjectList (FABLE_RETAIL_CCODAOBJECTLIST_CDTOR, FABLE_RETAIL_CCODAOBJECTLIST_API: Release 0x00C3C930);
//   engine/CCodaObjectBase.h FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR (the base destructor is the inline pick-any member: the closing
//   0x012B5868 vptr store is in place).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#include "engine/CCodaContext.h"

CCodaObjectList::~CCodaObjectList()
{
    if (m_nObjects != 0 || m_nFree >= 0)
        Release();
}
