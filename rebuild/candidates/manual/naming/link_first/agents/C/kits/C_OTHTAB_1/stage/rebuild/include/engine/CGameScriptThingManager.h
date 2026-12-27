#ifndef FABLE_ENGINE_CGAMESCRIPTTHINGMANAGER_H
#define FABLE_ENGINE_CGAMESCRIPTTHINGMANAGER_H
// CGameScriptThingManager (new, account C, 2026-12-26; rows 0x00704A80, 0x008D1890, 0x008D1B80, 0x008D1DD0, 0x008D21B0). Ego_r.pdb and FableWin.pdb: no base, no virtual
// function; protected members ScriptThings (+0x00) and NullThing. Fable.exe has NullThing at +0x04 (0x00704730 copies it from there, 0x00704AF0 stores it): its
// std::list is one pointer, the PDBs' list is 12 bytes. Written in both PDBs: the default constructor, the destructor, GetNullScriptThing.
// The includer sets FABLE_RETAIL_NSCRIPT and FABLE_RETAIL_STLP_LIST first.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
class CGameScriptThingManager {
public:
    class CScriptThingInfo {                                             // Ego_r.pdb, 16 bytes
    public:
        unsigned __int64              ThingUID;                          // +0x00
        CCountedPointer<CScriptThing> PScriptThing;                      // +0x08
        CScriptThingInfo() { }
    };
    CGameScriptThingManager();                                           // 0x00704A80
    ~CGameScriptThingManager();
    CScriptThing GetNullScriptThing();                                   // 0x00704730
protected:
    std::list<CScriptThingInfo> ScriptThings;                            // +0x00
    CScriptThing                NullThing;                               // +0x04
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CGameScriptThingManager) == 0x10);
#endif // FABLE_ENGINE_CGAMESCRIPTTHINGMANAGER_H
