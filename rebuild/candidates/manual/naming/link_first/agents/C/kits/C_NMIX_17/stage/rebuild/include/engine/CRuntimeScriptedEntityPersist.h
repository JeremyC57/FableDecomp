#ifndef FABLE_ENGINE_CRUNTIMESCRIPTEDENTITYPERSIST_H
#define FABLE_ENGINE_CRUNTIMESCRIPTEDENTITYPERSIST_H
#include "fable_string.h"
// Nested-type declaration: no enclosing object is instantiated by these rows.
// Layout: Ego_r CPersistInfo sizeof 16/alignment 8, UID +0/PersistScript +8;
// native pair copy cbcb3b..cbcb56 confirms second +8 and its string +16.
namespace NScript {
class CRuntimeScriptedEntityPersist {
public:
    class CPersistInfo {
    public:
        unsigned __int64 UID;
        CCharString PersistScript;
    };
#ifdef FABLE_RETAIL_CRUNTIMESCRIPTEDENTITYPERSIST_MEMBERS
    // Retail opt-in (rows 0x00CB7EE0, 0x00CB80F0, 0x00CB8440; default off): the member functions of Ego_r.pdb and FableWin.pdb.
    // GetEntityPersistScript is expanded in its retail callers. Needs the typed member below.
    void Clear();                                                          // 0x00CB80F0
    const CCharString* GetEntityPersistScript(unsigned __int64 id) const {
        CVectorMap<unsigned __int64, CPersistInfo>::const_iterator it = PersistScripts.Find(id);
        return it == PersistScripts.end() ? 0 : &it->second.PersistScript;
    }
    void SetEntityPersistScript(unsigned __int64 id, const CCharString& script);   // 0x00CB82F0
    void LoadFromGameStateScript(const CCharString& script);               // 0x00CB8440
#endif
#ifdef FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
    CVectorMap<unsigned __int64, CPersistInfo> PersistScripts;
#endif
};
}
#endif
