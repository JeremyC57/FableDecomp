// CSoundEvent::RetryAfterMemory(CSoundEventManager*) (was the placeholder CInputEventProcessor_00c219f0's ProcessEvent(CInputEvent*)) -- runs the two event stages on the input event and returns 0 when the processor's state word reached 6 (finished), else -1
// Leaf: ?RetryAfterMemory@CSoundEvent@@QAEJPAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C219F0, 41 bytes (+7 int3 padding). Callees (both __fastcall on `this`
// with the event): 0x00C208E0 (manifest "CScrollableList::OnDeactivate", a propagated name) and 0x00C21780 (the
// EH-framed input handler that reads CInputEvent::GetKey). Caller 0x00C10D2A loops while the result is >= 0
// (`test eax,eax ; jl`), so the result is a signed long.
// Label: "CSpellContainerList::AddChild" is propagated over byte-identical two-call forwarders. Shape: `xor eax,eax ;
// cmp word ; sete al ; dec eax` is `(state == 6) - 1` on a long result, the ternary `== 6 ? 0 : -1`.
struct CSoundEventManager;

struct CSoundEvent {
    unsigned char _pad00[0xAC];
    short         m_state;                       // +0xAC
    void StopWaitingForMemory(CSoundEventManager* manager);          // 0x00C208E0
    void Play(CSoundEventManager* manager);         // 0x00C21780
    long RetryAfterMemory(CSoundEventManager* manager);
};

long CSoundEvent::RetryAfterMemory(CSoundEventManager* manager)
{
    StopWaitingForMemory(manager);
    Play(manager);
    return m_state == 6 ? 0 : -1;
}