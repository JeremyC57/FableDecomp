// IS_THING_ALIVE<CIntelligentPointer<T>>(pointer) -- GetPItem @ 0x00A01B50 twice: null, then the dead bit (+0x91 & 1)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655D04, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call GetPItem ; test eax,eax ; je F ; mov ecx,esi ; call GetPItem ; test byte ptr [eax+91h],1 ; jne F ; mov al,1 ; pop esi ; ret ; F: xor al,al ; pop esi ; ret
// Script-side liveness predicate over an intelligent pointer: the item is
// fetched twice through CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (null means not alive),
// and its dead bit (bit 0 of the byte at +0x91) decides; the nested-if form keeps both tests as
// branches with the shared false tail at the end. Fastcall: the reference in ecx. The manifest
// label is propagated; the thing class is opaque. One of 7 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00655d04 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$IS_THING_ALIVE@V?$CIntelligentPointer@$$CBVCThingPhysical@@@@@@YI_NABV?$CIntelligentPointer@$$CBVCThingPhysical@@@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_MAXHEALTH
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISINLIMBO_DIRECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CThingPhysical.h"
#include "engine/ThingAlive.h"

template bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<const CThingPhysical>&);
