// CAudioSystem::DiscardEvent(CAudioEvent* event) -- give a pooled event back: notify it (slot 4), take it off the active chain of the pool its kind selects (slot 1: +0x30, else +0x1c), then park it on that pool's free chain when recycling is enabled or delete it
// Leaf: ?DiscardEvent@CAudioSystem@@QAEXPAUCAudioEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D610, 75 bytes (+ int3 padding), __thiscall `ret 4`:
//   push esi ; mov esi,[esp+8] ; mov eax,[esi] ; push edi ; mov edi,ecx ; mov ecx,esi ; call [eax+10h] ;
//   mov edx,[esi] ; mov ecx,esi ; call [edx+4] ; test al,al ; je a ; add edi,30h ; jmp b ; a: add edi,1Ch ;
//   b: push esi ; mov ecx,edi ; call CNodePool::RemoveActive ; mov eax,[edi+0Ch] ; test eax,eax ; jl del ;
//   push esi ; mov ecx,edi ; call CNodePool::PushFree ; ... ret 4 ; del: mov eax,[esi] ; push 1 ; mov ecx,esi ;
//   call [eax] ; ... ret 4
// Naming (sweep1, 2026-10-25): was landed as CCombatActionManager_00c3d610::RecycleAction (manifest
//   "CCombatSequenceBase::HandleAction", propagated; FINDINGS chunk 438: libpk audio event code). `this` is the audio
//   system singleton 0x0143BB58: the libpk API thunk 0x00C35980 (`mov ecx,0143BB58h ; jmp 0x00C3D610`, called from
//   0x00C27AAB / 0x00C496B4) reaches it, and agent437's AudioSystem_* wrappers name that global CAudioSystem.
//   CAudioEvent and its slot names are descriptive (no PDB covers libpk); the other callers are the event factories
//   0x00C3DB46 / 0x00C3DC22 (discarding an event whose set-up failed).
// Shape: the pool address is selected into edi; `delete` of the polymorphic node emits no null test.
// Family (sweep1, 2026-10-25): libpk's two-chain node pool (agent438's CNodePool / CPooledNode, whose landed rows
//   Init 0x00C3C8C0, Clear 0x00C3C930, RemoveActive 0x00C3C9E0, RemoveFree 0x00C3CA50 carried address suffixes) -- one
//   name set here: CNodePool {owner, active head +4, free head +8, free count +0xc (negative: no recycling), active
//   count +0x10} over CPooledNode {vtable, prev +4, next +8}. The game names on these rows (CCombatActionPool,
//   CPooledCombatAction, WordWrap, CLinkedItem) are propagated labels (FINDINGS chunk 438). Users: the audio system
//   singleton 0x0143BB58's event pools at +0x1c / +0x30 / +0x44 and the global pool 0x0143BC00. Descriptive names (no
//   PDB covers libpk).
// CX1_CODALIST_1: the pools are the shared engine/CCodaContext.h CCodaObjectList (opt-in FABLE_RETAIL_CCODAOBJECTLIST_API) over
//   engine/CCodaObject.h nodes (FABLE_RETAIL_CCODAOBJECT_CTOR: the destructor slot only): the pool calls take their GameCODA SDK names
//   (byte-identical ObjectList.obj members), so this row binds them without casts.
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"

struct CAudioEvent : CCodaObject {              // a pooled libpk / GameCODA event
    virtual bool UsesSecondaryPool();           // slot 1 (+4): selects the +0x30 pool
    virtual void v02();
    virtual void v03();
    virtual void OnDiscard();                   // slot 4 (+0x10)
};

struct CAudioSystem {                           // the libpk audio system singleton (0x0143BB58)
    unsigned char _pad00[0x1c];
    CCodaObjectList m_primaryPool;                    // +0x1c
    CCodaObjectList m_secondaryPool;                  // +0x30
    void DiscardEvent(CAudioEvent* event);
};

void CAudioSystem::DiscardEvent(CAudioEvent* event)
{
    event->OnDiscard();
    CCodaObjectList* pool;
    if (event->UsesSecondaryPool())
        pool = &m_secondaryPool;
    else
        pool = &m_primaryPool;
    pool->Remove(event);
    if (pool->GetNumFree() >= 0)
        pool->AddFree(event);
    else
        delete event;
}
