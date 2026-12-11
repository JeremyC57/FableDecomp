// CTCTavernGameCardBase::GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* pdef) -- loads the card-game sub-def of the parent thing's def into a local def pointer and assigns it to *pdef
// Leaf: ?GetCardDef@CTCTavernGameCardBase@@QAEXPAV?$CDefPointer@$$CBVCTavernGameCardBaseDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F0B20, length 92 bytes (ret 4). Name and signature: Ego_r.pdb + FableWin.pdb
// `?GetCardDef@CTCTavernGameCardBase@@QAEXPAV?$CDefPointer@$$CBVCTavernGameCardBaseDef@@@@@Z`.
// Callee: CDefClassBase::GetSubDef<CTavernGameCardBaseDef>(CDefPointer<const CTavernGameCardBaseDef>*) @ 0x008F27A0 (bool,
// result unused), called on the def object the parent thing holds at +0x70; the def's virtual slot 1 destroys it.
// Shape: the local def pointer is null-constructed in the `push ecx` frame slot after its address is pushed; then the
// inline CDefPointer::operator= and the local's inline destructor (null test, `dec [esi+4] ; jne`, slot-1 destroy).
// Name fix (NF96 part 2, q11339 self row): the old row defined ?GetCardDef@CTCTavernGameCardBase@@QAEXPAV?$CDefPointer@VCTavernGameCardBaseDef@@@@@Z
//   (non-const CDefPointer) as a stand-in body over local CDefPointee / CDefPointer / CDefClassBase / CThing / CTCTavernGameCardBase
//   models and a made-up callee FindDef_CDefClassBase_GetSubDef_0. It then sat (superseded by the fix below) on the shared headers with the define / include set of
//   its landed TU-mate GetPackPosition 0x008F0B80 (engine/card_sorting_types.h, the Ego_r.pdb CTCTavernGameCardBase;
//   engine/CDefClassBase_GetSubDef.h with GETSUBDEF_NOINLINE, so GetSubDef stays the out-of-line call to 0x008F27A0). This body is
//   the one the TU-mates 0x008F0B80 / 0x008F0BD0 / 0x008F0EB0 / 0x008F10B0 carry as same-TU strong copies (local new_pdef and the
//   GetParentThing() accessor as the landed 0x008F0BD0 copy, whose Ego_d.pdb scopes name pdef / new_pdef: egod_e10 NOTES).
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, C32W form, 2026-12-11): the row defined CTCTavernGameCardBase::GetCardDef strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x008F12D0, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now carries that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   GetCardDef is not a header inline: Codex's two TU-mate rows (0x008F12D0 ProcessInput, 0x008F18C0 UpdateHighlightedCard) carry
//   its body as a row-local `inline` definition (visible to c2, called out of line), so this row uses that definition verbatim.
//   Was: a strong out-of-line definition on the GetPackPosition 0x008F0B80 define / include set.
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_TYPENAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTPROCESSTAVERNGAME_PRESSED_ACCESS
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CTAVERNGAMEDEF
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CPlayerGui.h"
#include "engine/CWorld.h"
#include "fable_game.h"
#include "engine/CRGBColour.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CInputProcessGameBase.h"
#include "engine/CInputProcessTavernGame.h"
#include "engine/CThingObject.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGameCardBase.h"
#include "fable_assert.h"
#include "engine/CTCPhysicsBase.h"
inline void CTCTavernGameCardBase::GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* pdef)
{
    CDefPointer<const CTavernGameCardBaseDef> new_pdef;
    GetParentThing().PeekBaseDef().GetSubDef(&new_pdef);
    *pdef = new_pdef;
}
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CTCTavernGameCardBase::GetCardDef out of line as a pick-any COMDAT (retail 0x008F0B20 is
// that out-of-line copy). Internal to this TU; never called.
void (CTCTavernGameCardBase::* ReferenceGetCardDef())(CDefPointer<const CTavernGameCardBaseDef>*)
{
    return &CTCTavernGameCardBase::GetCardDef;
}
}
