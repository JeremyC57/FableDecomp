// CSalMutex::CSalMutex() -- the vtable, then the critical section at +4 initialised
// Leaf: ??0CSalMutex@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D550, 23 bytes, no caller (retail expands it in its users, e.g. 0x00C5ED90).
// Name: GameCODA SDK 2.10 CODAApi.lib Release/SalMutex.obj ??0CSalMutex@@QAE@XZ (SDK name, in no PDB set). Vtable 0x012B8FC8; ~CSalMutex 0x00C5D570,
//   Enter 0x00C5D590, Leave 0x00C5D5A0 and the deleting destructor 0x00C5D5B0 follow. Was the propagated label CFireEffectCreationSet.
// Callee: KERNEL32 InitializeCriticalSection (IAT 0x0143FEE4).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMUTEX_CTOR_OUTOFLINE
#include "engine/CSalOutputKS.h"

CSalMutex::CSalMutex()
{
    InitializeCriticalSection(&m_critSection);
}
