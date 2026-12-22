// CTCSoundPlayer::OnInitialActivate() -- copy the anim-criteria clip distance from the thing def's sound-player sub-def
// Leaf: ?OnInitialActivate@CTCSoundPlayer@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066B040, length 61 bytes; vtable 0x0125B1C4 (CTCSoundPlayer) slot 6,
// the CTCBase OnInitialActivate slot.
// Callees: CDefClassBase::GetSubDef<CSoundPlayerDef>(CDefPointer<T>*) const @ 0x0065F604 (manifest
// "GetSubDef<CAbilityDef>" names a byte-identical instantiation); the sub-def's virtual Destroy (slot 1) on release.
// Layout: the thing keeps its counted def pointer at +0x70 (as CTCAISummon::OnInitialActivate 0x007FDE70);
// CTCSoundPlayer::AnimCriteriaClipDistance (short) +0x1c; the sub-def's clip distance is a short at +0x50.
// Shape: a null-initialised local CDefPointer filled by GetSubDef, read when it succeeds, released at the end
// (one null test, `dec [ecx+4]` in place).
// B_SOUNDDEF_1 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0065F604 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCSOUNDPLAYER_ONINITIALACTIVATE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"

void CTCSoundPlayer::OnInitialActivate()
{
    CDefPointer<const CEntitySoundDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def))
        AnimCriteriaClipDistance = (short)def->AnimCriteriaClipDistance;
}
