// IS_THING_ALIVE<CIntelligentPointer<T>>(pointer) -- GetPItem @ 0x00A01B50 twice: null, then the dead bit (+0x91 & 1)
// Leaf: ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingPlayerCreature@@@@@@YI_NABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from ?IsThingAlive_0048c740@@YI_NAAV?$CIntelligentPointer@VCThing@@@@@Z to the Ego_r.pdb
//   + FableWin.pdb spelling
//   ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingPlayerCreature@@@@@@YI_NABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z that the
//   landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row emits the body from the copy owner
//   0x00634920's own declarations as the explicit instantiation of the member template; comdat_cmp IDENTICAL to 0x00634920's copy, grade
//   RELOCATION_MATCH.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0048C740, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call GetPItem ; test eax,eax ; je F ; mov ecx,esi ; call GetPItem ; test byte ptr [eax+91h],1 ; jne F ; mov al,1 ; pop esi ; ret ; F: xor al,al ; pop esi ; ret
// Script-side liveness predicate over an intelligent pointer: the item is
// fetched twice through CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (null means not alive),
// and its dead bit (bit 0 of the byte at +0x91) decides; the nested-if form keeps both tests as
// branches with the shared false tail at the end. Fastcall: the reference in ecx. The manifest
// label is propagated; the thing class is opaque. One of 7 bodies of this shape.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_CTCSPECIALABILITIES_CANCELCURRENTMUTEXABILITY
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CPlayer.h"
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessClickPastText.h"
#include "engine/CInputProcessCutScene.h"

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x0048C740 is.
template bool __fastcall IS_THING_ALIVE<CIntelligentPointer<CThingPlayerCreature> >(const CIntelligentPointer<CThingPlayerCreature>&);