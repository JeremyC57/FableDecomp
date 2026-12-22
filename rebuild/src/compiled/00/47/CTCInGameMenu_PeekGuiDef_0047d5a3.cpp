// CTCInGameMenu::PeekGuiDef() const -- the "PLAYER_GUI" player-GUI definition, fetched through a temporary counted def pointer
// Leaf: ?PeekGuiDef@CTCInGameMenu@@ABEABVCPlayerGuiDef@@XZ
// Retail: Fable.exe @ 0x0047D5A3, 79 bytes, plain `ret` (`this` unused); no direct callers in the xref index; Ego_r.pdb
// ?PeekGuiDef@CTCInGameMenu@@ABEABVCPlayerGuiDef@@XZ (79-byte body fingerprint; the 63-byte sibling
// ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ is the static one).
// Body: CDefPointer<CPlayerGuiDef> def (zeroed); CCharString name("PLAYER_GUI") (0x01235F20, ctor 0x0099EBF0);
// CGameDefinitionManager::Get() (0x0044C6B0, static __fastcall) ->GetDef(name, 1, def) (0x004858B7);
// ~CCharString (0x0099EAE0); the def pointer's inline release (`dec [esi+4]`, virtual slot 1 at zero); return *def.
// Layout: a counted definition holds its count at +4 behind the vptr (the landed 0x00835B90 model).
// Shape: the def pointer declared before the name, which lives in an inner block (constructed before the argument pushes,
// destroyed before the def is read back); the release tail (`dec [esi+4]`) needs VC7.1 to see that the def slot does not
// escape GetDef, hence the in-TU stand-in body (landed 0x00835B90 idiom).
// Opt: size TU with frame pointers (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// B_SH_ANIMENTRY (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x004858B7 is called under the home row's own name.
// CTCInGameMenu::PeekGuiDef: the PLAYER_GUI definition by class index 1 (the handle releases its reference on return).
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"

const CPlayerGuiDef& CTCInGameMenu::PeekGuiDef() const
{
    CDefPointer<const CPlayerGuiDef> def;
    CGameDefinitionManager::Get().GetDef("PLAYER_GUI", 1, &def);
    return *def;
}
