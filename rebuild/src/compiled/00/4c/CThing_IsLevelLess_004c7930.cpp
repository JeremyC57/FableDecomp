// CThing::IsLevelLess() const -- true when the thing's base def is set and is marked LevelLess
// Leaf: ?IsLevelLess@CThing@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C7930, oracle length 18 bytes.
// Retail bytes:  mov ecx,[ecx+70h] ; xor al,al ; test ecx,ecx ; je R ; test byte ptr [ecx+41h],8 ; je R ; mov al,1 ; R: ret
// engine/CThing.h: PBaseDef +0x70 (CDefPointer<const CThingBaseDef>); engine/CThingBaseDef.h: LevelLess, bit 3 of +0x41.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x004C9470 + FableWin.pdb 0x01CF0D50 ?IsLevelLess@CThing@@QBE_NXZ, the spelling the retail
//   callers bind at 0x004C7930 (41 call sites, 17 landed caller rows); was a made-up free `__fastcall` function on a padded view.
// Form: `inline` out of class on the shared engine/CThing.h declaration, the same body the landed callers 0x004C84B0, 0x004C9120 and
//   0x004CAA00 define, emitted here as a pick-any COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to
//   a NODUPLICATES home", the r16 / 0x008C3510 form). All three copies are comdat_cmp IDENTICAL.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_SERIALISE
#define FABLE_RETAIL_CTCBASE_SERIALISELEVELSTATE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_SAVE
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_PEEKWORLD
#define FABLE_RETAIL_CTHINGMANAGER_LOADSINGLE
#define FABLE_RETAIL_CTHINGMANAGER_ACCESSORS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_DEFAULTCTOR
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_STRINGSAVE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
inline bool CThing::IsLevelLess() const
{
    bool level_less = false;
    if (!PBaseDef.IsNull() && PBaseDef->LevelLess)
        level_less = true;
    return level_less;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CThing::*IsLevelLessPtr)() const;
IsLevelLessPtr AddressOfIsLevelLess() { return &CThing::IsLevelLess; }
}
