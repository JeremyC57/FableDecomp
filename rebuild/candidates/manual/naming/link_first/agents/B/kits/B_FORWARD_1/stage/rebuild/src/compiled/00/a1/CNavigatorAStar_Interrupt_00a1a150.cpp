// Leaf: ?Interrupt@CNavigatorAStar@@UAEXXZ
// CNavigatorAStar::Interrupt  @ 00a1a150
// __fastcall void Interrupt(CNavigatorAStar* this)

// Callee: CNavigatorQueueManager::RemoveNavigatorFromQueue(const CNavigatorBase&) 0x00A155C0 (Ego_r.pdb, FableWin.pdb), on the queue manager
//   at NavigationManager +0x2C, as in ~CNavigatorAStar 0x00A1CB40. Was SubObject::Notify.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#include "rebuild_abi.h"
#include "engine/CNavigatorQueueManager.h"

class CNavigatorAStar { public:
    char pad0[0x15];
    unsigned char Interrupted;      // +0x19
    char pad1[0x1c - 0x1a];
    char* sub;                 // +0x1c  (pointer to a block; method lives at +0x2c)
    char pad2[0x88 - 0x20];
    int field88;               // +0x88

    virtual void Interrupt();
};

void CNavigatorAStar::Interrupt()
{
    this->Interrupted = 1;
    this->field88 = 0;
    // sub method at offset +0x2c within the block pointed to by +0x1c,
    // receiving 'this' as its argument.
    ((CNavigatorQueueManager*)(this->sub + 0x2c))->RemoveNavigatorFromQueue(*(const CNavigatorBase*)this);
}
