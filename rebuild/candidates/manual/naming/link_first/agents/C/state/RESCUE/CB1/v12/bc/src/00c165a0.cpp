// PKCCustomDrivers::PKCCustomDrivers(void* source) -- EH-framed: vftable 0x012B2AB0, the source at +4, then the 0xA4-byte sound bank built from it at +8
// Leaf: ??0PKCCustomDrivers@@QAE@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C165A0, 111 bytes, `ret 4`, /EHsc. Callee: operator new 0x00BFEA1A, CStreamSoundBank::CStreamSoundBank 0x00C0EDF0.
//   Called from CSoundSystem::CSoundSystem 0x00C094A0 with `this`.
// Name: PKCCustomDrivers is a best guess (no PDB / RTTI / SDK / string name; libpk PKC<Name> style; rebuild/oracles/descriptive_names.tsv);
//   the LHA::CCustomDrivers interface and the override signatures are PDB-backed. Was the placeholder CVtable012b2ab0 (pass 34 r02).
// Text: the Codex pass 33 respell unit (read as data), class respelt from the placeholder.
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCCustomDrivers.h"

PKCCustomDrivers::PKCCustomDrivers(void* source) : m_pSource(source), m_pHelper(0)
{
    m_pHelper = new CStreamSoundBank(static_cast<CSoundSystem*>(m_pSource));
}
