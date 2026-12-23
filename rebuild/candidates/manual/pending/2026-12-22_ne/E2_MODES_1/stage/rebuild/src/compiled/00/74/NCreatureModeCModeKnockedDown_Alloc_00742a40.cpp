// Leaf: ?Alloc@CModeKnockedDown@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// NCreatureMode::CModeKnockedDown::Alloc(CThing&) -- factory: new CModeKnockedDown(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00742A40, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x28 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CModeKnockedDown::CModeKnockedDown ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CModeKnockedDown) = 0x28 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x00740820 on it with the
// argument, returning the new object (or null). One of 18 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Shared headers (editor ED2, 2026-12-23): CModeBase and CCharString from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"

namespace NCreatureMode {
class CModeKnockedDown : public CTCCreatureModeManager::CModeBase { public:
    CModeKnockedDown(CThing& thing);                   // 0x00740820
    virtual unsigned long GetType() const;             // 0x007408A0
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& owner);
private:
    unsigned char _body[0x28 - 0x1c];                  // the CAnimFilterOfGroup; sizeof(CModeKnockedDown) = 0x28
};

CTCCreatureModeManager::CModeBase* __fastcall CModeKnockedDown::Alloc(CThing& owner)
{
    return new CModeKnockedDown(owner);
}
}
