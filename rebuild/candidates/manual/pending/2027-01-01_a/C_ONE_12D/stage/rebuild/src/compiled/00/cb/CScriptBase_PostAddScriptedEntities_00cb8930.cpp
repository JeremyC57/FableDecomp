// CScriptBase::PostAddScriptedEntities() -- Sort pending map entries before lookup.
// Leaf: ?PostAddScriptedEntities@CScriptBase@@QAEXXZ
// Identity: Own derived script constructors call PostAddScriptedEntities00cb8930 after bindings; canonical original name and PDB. EntityScriptBindings+24 after original Threads4 and EntityScripts16. Sort00cbdf70 pair<CCharString,CCountedPointer<CEntityScriptBindingBase>>.
// Layout: original polymorphic bases and STLport containers; no active owner header. CVectorMap Data12, empty Compare byte+12, Dirty+13.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"

void CScriptBase::PostAddScriptedEntities()
{
    EntityScriptBindings.Update();
}
