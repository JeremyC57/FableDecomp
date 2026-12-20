// CCodaObjectList::CCodaObjectList() -- an empty GameCODA object list: no objects, no free chain, recycling off (free count -1)
// Leaf: ??0CCodaObjectList@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C8A0, 27 bytes (+ int3 padding), thiscall, plain `ret`.
// Name: GameCODA SDK 2.10 CODAApi.lib ObjectList.obj ??0CCodaObjectList@@QAE@XZ (strong COMDAT, 27 bytes, 0 non-relocation
//   differences against retail; its vftable store is ??_7CCodaObjectList@@6B@ = retail 0x012B586C). One source (the PDBs hold no
//   GameCODA name), descriptive line. Was ??0CNodePool@@QAE@XZ (libpk light name).
// Model: engine/CCodaContext.h CCodaObjectList (FABLE_RETAIL_CCODAOBJECTLIST_CDTOR; the CCodaObjectBase base of engine/CCodaObjectBase.h).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#include "engine/CCodaContext.h"

CCodaObjectList::CCodaObjectList() : m_pObjects(0), m_pFree(0), m_nFree(-1), m_nObjects(0)
{
}
