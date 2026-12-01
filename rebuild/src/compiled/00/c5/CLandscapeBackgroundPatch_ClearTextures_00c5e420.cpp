// CSalEvent::~CSalEvent() -- the GameCODA event wrapper's destructor: this class's vftable, then the inline Close() (the handle closed and cleared when one is held)
// Leaf: ??1CSalEvent@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5E420, 32 bytes, thiscall, plain `ret`.
// Identity (T3 nf404; SDK name, descriptive: GameCODA has no PDB here): it stores vftable 0x012B90E8, the one the landed
//   CSalOutputKS constructor 0x00C5ED90 stores for its m_eventTerminate member (table line ??_7CSalEvent@@6B@); the GameCODA 2.10 SDK
//   CODAApi.lib Release/SalOutputKS.obj defines ??1CSalEvent@@UAE@XZ, 32 bytes, byte-identical with relocations masked (the note at
//   engine/CSalOutputKS.h's NF404 block). wfb1 (2026-12-01): was the free stand-in ClearTextures over a CLandscapeBackgroundPatch
//   stub that typed the vftable address in as a number.
// Callees: KERNEL32 CloseHandle through the IAT (__imp__CloseHandle@4, 0x0143FE30).
// Layout: engine/CSalOutputKS.h with the NF404 opt-in FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS (the header-inline ~CSalEvent / Close();
//   it requires FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 and FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputKS.h"

// Emission harness (not a retail function): the destructor is header-inline; a qualified call makes VC7.1 emit its COMDAT, the
// out-of-line copy retail keeps at this address (~CSalOutputKS's unwind funclet jumps to it).
void DestroyCSalEvent(CSalEvent* event)
{
    event->CSalEvent::~CSalEvent();
}
