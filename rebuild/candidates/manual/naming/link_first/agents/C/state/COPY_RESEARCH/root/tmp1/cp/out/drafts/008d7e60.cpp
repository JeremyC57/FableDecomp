// NCreatureMode::CModeJackOfBladesFlash::CModeJackOfBladesFlash(CThing& thing) -- the CModeStandBase base constructor with the owner, this mode's vtable,
//   the CAnimFilterOfGroup member Filter (+0x70) built from "JACK_OF_BLADES_FLASH", the three empty intelligent pointers PTarget / PEmitter / PSpotLight,
//   then PCreature = the owner (Timer / BurnCounter are left for OnActivate)
// Leaf: ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D7E60, 174 bytes, thiscall, `ret 4`. Vtable 0x012857A8 (RTTI .?AVCModeJackOfBladesFlash@NCreatureMode@@).
// Retail bytes:  push ebx ; mov ebx,[esp+8] ; push esi ; push edi ; push ebx ; mov esi,ecx ; call CModeStandBase::CModeStandBase ; push -1 ; push offset
//   "JACK_OF_BLADES_FLASH" ; lea ecx,[esp+18h] ; mov dword ptr [esi],offset `vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+74h] ;
//   mov ecx,edi ; mov dword ptr [esi+70h],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; ... operator= ; Calc ; mov [esi+78h],eax ;
//   ~CCharString ; then three times: lea edi,[esi+80h/88h/90h] ; mov ecx,edi ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov dword ptr [edi],
//   offset CIntelligentPointer<..>::`vftable' ; pop edi ; mov [esi+7Ch],ebx ; mov eax,esi ; pop esi ; pop ebx ; ret 4
// Identity: Ego_r.pdb 0x008191C0 + FableWin.pdb 0x02849430 ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z (user-declared public ctor taking
//   CThing&); callers NCreatureMode::CModeJackOfBladesFlash::Alloc 0x0073A2E0 and CCreatureAction_JackFlash::FinishAction 0x008C0C00.
// Respell (agent BEH65, run uJF): was ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@PAVCThing@@@Z (CThing*) on row-local CModeStandBase / CCharString /
//   CAnimFilterOfGroup / CIntelligentPointer models; now the shared engine/NCreatureMode_CModeJackOfBladesFlash.h (Ego_r layout, sizeof 0x98) through its
//   add-only opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT, over engine/CModeStandBase.h (??0CModeStandBase@@QAE@AAVCThing@@@Z 0x00861E00),
//   engine/CAnimFilterOfGroup.h (inline ctor) and engine/CIntelligentPointer.h, the BEH64 uCG modeunits form (0x0073FCE0).
// Vtable model: the typed CModeBase view (FABLE_RETAIL_CMODEBASE_VIRTUALS) with CModeStandBase's overrides (PASS22_VTABLE AnimUpdate / GetMovementSpeed /
//   IsAllowingPlayerSpecialMovementMoves) and the class's own GetType / FrameUpdate (existing JACK_FLASH_FRAME_PASS29 opt-in) / GetAnimFilter / OnActivate /
//   OnDeactivate and the implicit destructor (retail 0x008E3720, called by the slot-0 ??_G 0x008E3700; this object's ??1 COMDAT matches it), so ??_7CModeJackOfBladesFlash@NCreatureMode@@6B@ has
//   retail's 12 slots.
// Shape: PCreature is a ctor-body assignment (stored after every member is built, from ebx).
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27                   // 0x0041CCE4: ??_GCAnimFilterBase is size code (31 bytes, pop ecx)
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32          // 0x004D6915: ??_G of CIntelligentPointer<CThingCreatureBase> is size code
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_JACK_FLASH_FRAME_PASS29
#define FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeJackOfBladesFlash.h"
namespace NCreatureMode {
CModeJackOfBladesFlash::CModeJackOfBladesFlash(CThing& thing)
    : CModeStandBase(thing), Filter("JACK_OF_BLADES_FLASH")
{
    PCreature = (CThingCreatureBase*)&thing;
}
}
