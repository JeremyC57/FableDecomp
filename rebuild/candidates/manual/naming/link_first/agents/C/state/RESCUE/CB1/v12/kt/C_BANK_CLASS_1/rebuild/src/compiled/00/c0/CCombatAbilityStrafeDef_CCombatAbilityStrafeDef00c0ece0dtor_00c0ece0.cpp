// CStreamSoundBank::~CStreamSoundBank(): deletes what the bank owns and leaves the banks of the sound system.
// Leaf: ??1CStreamSoundBank@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0ECE0, 271 bytes.
// Identity: destructor of the class of table 0x012B25A8; its deleting destructor 0x00C0FFA0 calls it.
// Unit: the destructor of the interface 0x00C0E580, this destructor and the constructor 0x00C0EDF0 stand in one source file: 0x00C0ECE0 and the deleting destructor
//   0x00C0E590 have ~CBank expanded, and only these functions store the table 0x012B221C. The rows 0x00C0E580 and 0x00C0EDF0 are thin rows of this file.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ??1CCombatAbilityStrafeDef_00c0ece0@@QAE@XZ.
#define FABLE_RETAIL_BANK_CLASS
void __cdecl operator delete[](void* block) throw();                    // MSVCR71 import thunk 0x00BFEB1C: it does not throw
#define FABLE_RETAIL_CPTRARRAY_CTOR
#define FABLE_RETAIL_CPTRARRAY_DTOR
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemOwner.h"

LHA::CBank::~CBank()  // 0x00C0E580
{
}

CStreamSoundBank::~CStreamSoundBank()
{
    DeleteAllGroups();
    DeleteAllDrivers();
    DeleteAllSamples();
    RemoveDeferredTriggerTable();
    m_pSystem->m_banks.Remove(this);
}

CStreamSoundBank::CStreamSoundBank(CSoundSystem* system)  // 0x00C0EDF0
    : m_pStream(0), m_pSystem(system), m_items(), m_samples(), m_bufferedSamples(1), m_bDeferred(0), m_highestPriority(1), m_drivers(1), m_deferredTriggers(1), m_70(-1), m_groups(0)
{
    m_pSystem->m_banks.Add(this);
}
