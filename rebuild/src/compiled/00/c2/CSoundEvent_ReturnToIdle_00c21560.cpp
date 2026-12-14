// CSoundEvent::ReturnToIdle(CSoundEventManager* owner) -- leave whatever active state the event is in (2..6) through that state's own exit transition, then check that the event ended in the idle state 1
// Leaf: ?ReturnToIdle@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C20720 ?CheckState@CSoundEvent@@QAEXJ@Z (was ?ChangeState@CSoundEvent@@QAEXJ@Z)
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   chunk 431/435's CPanel/CPanelItem names came from propagated UI labels (renamed from 00/c2/CPanelItem_ReturnToIdle_00c21560.cpp).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21560, 180 bytes including its table (`ret 4`, five-entry embedded jump table at 0x00C21600).
//   Descriptive names (no PDB covers this middleware library; chunk 431 names the 0xB4-byte state-machine event
//   CSoundEvent, the landed 0x00C21620 calls it CSteeringAgent_c21620 and this function "Attach"; 0x00C21620 is renamed CSoundEvent::Stop this pass): the manifest's
//   "NUISystem_CScrollableList_OnStateChange" is propagated. Callers 0x00C21644 (OnCreate 0x00C21620), 0x00C21B4B,
//   0x00C21B76.
// Callees: CSoundEvent::ChangeState @ 0x00C20720 (-1 first = any state, 1 at the end), the per-state exit
//   transitions (each checks its own state, moves the event to state 1): state 2 @ 0x00C20920, state 6 @ 0x00C20B50,
//   state 5 @ 0x00C20BB0, state 3 @ 0x00C209C0, state 4 @ 0x00C208E0 (landed as "EnterStateAndAttach").
// Shape: the closing `ChangeState(1)` is tail-duplicated into every case (each with its own `pop esi ; ret 4`), the
//   last case falls into the shared copy that the `ja` default also reaches. Case bodies in source order: retail's
//   table (2 -> 0xC21580, 3 -> 0xC215CB, 4 -> 0xC215E4, 5 -> 0xC215B2, 6 -> 0xC21599) puts 2, 6, 5, 3, 4 in that
//   order; each case/callee pairing verified against the table by hand. The stand-in ChangeState body lets VC7.1
//   keep `this` in esi only (no reload after the first call is needed).

struct CSoundEventManager;

struct CSoundEvent {                             // 0xB4-byte state-machine event
    unsigned char  _pad00[0xac];
    unsigned short m_state;                     // +0xAC
    void  CheckState(long state);              // 0x00C20720
    void  StopWaitingForData(CSoundEventManager* owner);      // 0x00C20920
    struct CStreamBuffer* StopWaitingForPhysicalPlayer(CSoundEventManager* owner);      // 0x00C209C0
    void  StopWaitingForMemory(CSoundEventManager* owner);      // 0x00C208E0
    void  StopVirtual(CSoundEventManager* owner);      // 0x00C20BB0
    struct CStreamBuffer* StopPhysical(CSoundEventManager* owner);      // 0x00C20B50
    void  ReturnToIdle(CSoundEventManager* owner);
};

#pragma auto_inline(off)
// Same-TU stand-in for the retail state helper 0x00C20720 (retail: a byte-indexed jump table over the state word
// whose every case is empty; it touches only eax): compiled above the caller so VC7.1 knows it preserves ecx.
extern long g_soundEventRequestedState;          // stand-in only (not a retail global)
#pragma auto_inline(on)

void CSoundEvent::ReturnToIdle(CSoundEventManager* owner)
{
    CheckState(-1);
    switch (m_state) {
    case 2: StopWaitingForData(owner); break;
    case 6: StopPhysical(owner); break;
    case 5: StopVirtual(owner); break;
    case 3: StopWaitingForPhysicalPlayer(owner); break;
    case 4: StopWaitingForMemory(owner); break;
    }
    CheckState(1);
}