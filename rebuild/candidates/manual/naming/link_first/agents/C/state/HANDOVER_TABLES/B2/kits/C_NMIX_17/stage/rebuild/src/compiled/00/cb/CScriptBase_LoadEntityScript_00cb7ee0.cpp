// CScriptBase::LoadEntityScript(unsigned __int64 entityID, CActiveEntityScriptBase& script) -- if a persisted script text exists for the entity, feed a copy of it to the entity script's persist loader
// Leaf: ?LoadEntityScript@CScriptBase@@IAEX_KAAVCActiveEntityScriptBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB7EE0, length 117 bytes (+11 int3 padding).
// Identity: the PDB CScriptBase member list has ?LoadEntityScript@CScriptBase@@IAEX_KAAVCActiveEntityScriptBase@@@Z, the only (_K, CActiveEntityScriptBase&)
//   member beside SaveEntityScript 0x00CB83D0.
// Callees: CVectorMap<unsigned __int64, CPersistInfo>::LowerBound(const unsigned __int64&) const 0x00CB97B0 (RuntimeScriptedEntityPersist, +0x30),
//   CCharString(const CCharString&) 0x0099EC30, CScriptBase::DoEntityScriptPersist 0x00CB7DA0, ~CCharString 0x0099EAE0.
// Shape: CRuntimeScriptedEntityPersist::GetEntityPersistScript const is expanded (the const Find on a copy of the key, then the end() test); the copy of the text is a
//   named local in its own block (VC7.1 places it in the dead entityID argument slot).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_CRUNTIMESCRIPTEDENTITYPERSIST_MEMBERS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"

void CScriptBase::LoadEntityScript(unsigned __int64 entityID, CActiveEntityScriptBase& script)
{
    const CCharString* persisted = RuntimeScriptedEntityPersist.GetEntityPersistScript(entityID);
    if (persisted)
    {
        CCharString text(*persisted);
        DoEntityScriptPersist(script, text, false);
    }
}
