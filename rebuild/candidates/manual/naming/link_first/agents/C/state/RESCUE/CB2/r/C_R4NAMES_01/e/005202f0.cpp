// Leaf: ?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z
// CThingManager::OnCreateClass(CThing& thing) -- class-observer hook: registers the new thing in the UID-to-thing map (insert of {UniqueID, &thing})
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005202F0, length 49 bytes.
// Callees: map<unsigned __int64, CThing*>::insert(const value_type&) @ 0x0052A200 (returns pair<iterator, bool>
// through the hidden pointer, `ret 8`; manifest "BinaryTree_Insert_WithComparator").
// The catalog name is the FableWin-style decoration ?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z
// (protected virtual void OnCreateClass(CClass&)); the observed class is CThing here (UniqueID,
// an unsigned __int64, at +0x18 as in the PDB). Layout: UIDToThingMap at +0x58 (PDB +0x6c).
// Shape: the 16-byte value_type temporary (key, pointer, pad) and the 8-byte insert result share
// a 0x18-byte frame; the result must be a non-POD (user constructors on the iterator) to come
// back through a hidden pointer; the pair is built by its constructor from the key and &thing.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_LOADSINGLE
#define FABLE_RETAIL_CTHING
#include "stlport/fable_containers.h"
#include "engine/CThingManager.h"
#include "engine/CThing.h"

void CThingManager::OnCreateClass(CClass& cls)
{
    CThing& thing = static_cast<CThing&>(cls);
    UIDToThingMap.insert(std::pair<const unsigned __int64, CThing*>(thing.GetUniqueID(), &thing));
}
