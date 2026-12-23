// Leaf: ??0CModeKnockedDown@NCreatureMode@@QAE@AAVCThing@@@Z
// NCreatureMode::CModeKnockedDown::CModeKnockedDown(CThing*) -- base CModeBase(thing), own vtable, CAnimFilterOfGroup member at +0x1c built from CCharString(KNOCKED_DOWN, -1): string assigned, CRC of the name stored
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00740820, oracle length 116 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CModeBase::CModeBase ; push -1 ; push offset "KNOCKED_DOWN" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeKnockedDown::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x20] ; mov ecx,edi ; mov dword ptr [esi+0x1c],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x24],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a CModeBase-derived class: the base constructor @ 0x0073EAC0
// runs with the owner, this class's vtable (0x01267E78) is installed, then the CAnimFilterOfGroup member at
// +0x1c (vtable 0x01267568) is constructed from a CCharString temporary built from the
// literal: the member's own constructor is inlined -- default-construct its string
// (@ 0x0099E4B0), assign the name (@ 0x0099EFB0) and store the name's CRC
// (Calc @ 0x004014A0, `__fastcall(seed, data, length)`, run over the empty literal when the
// string has no data block). The temporary is destroyed (@ 0x0099EAE0) before returning
// `this`. Names come from rtti-vtables.tsv. One of 46 bodies of this shape.
// Shared headers (editor ED2, 2026-12-23): CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

namespace NCreatureMode {
struct CModeKnockedDown : CModeBase {
    CAnimFilterOfGroup m_name;                         // +0x1c
public:
    // slot 0: the implicit destructor, 0x007408C0
    virtual unsigned long GetType() const;                                                     // slot 1  0x007408A0
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x007408B0
    virtual void OnActivate();                                                                 // slot 5  0x008D9480
    virtual void OnDeactivate();                                                               // slot 6  0x008D6740
public:

    CModeKnockedDown(CThing& thing);
};
} using NCreatureMode::CModeKnockedDown;

CModeKnockedDown::CModeKnockedDown(CThing& thing)
    : CModeBase(thing)
    , m_name("KNOCKED_DOWN")                        // implicit CCharString conversion: the temporary is re-addressed with lea (an explicit CCharString("..", -1) would reuse the constructor's returned pointer)
{
}
