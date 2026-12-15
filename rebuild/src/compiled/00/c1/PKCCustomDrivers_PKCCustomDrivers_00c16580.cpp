// PKCCustomDrivers::~PKCCustomDrivers() -- stores its own vftable 0x012B2AB0, then releases the script host at +8 through its slot 0 (Post) and clears it
// Leaf: ??1PKCCustomDrivers@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16580, 29 bytes, thiscall, plain `ret`. Callers: CSoundSystem::~CSoundSystem 0x00C093C6 and the
//   deleting destructor 0x00C097F0. Was landed as the propagated label ?ClearAllChildPrimitives@CEnginePrimitiveRenderer@@QAEXXZ with a typed-in vftable
//   address; the vftable store is now the class's own `??_7` (EXTRA_RULES, typed-in retail addresses).
// Name: PKCCustomDrivers is a best guess (no PDB / RTTI / SDK / string name; libpk PKC<Name> style; rebuild/oracles/descriptive_names.tsv);
//   the LHA::CCustomDrivers interface and the override signatures are PDB-backed. Was the placeholder CVtable012b2ab0 (pass 34 r02).
// Text: the Codex pass 33 respell unit (read as data), class respelt from the placeholder.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CScriptHost.h"
#include "libpk/PKCCustomDrivers.h"

PKCCustomDrivers::~PKCCustomDrivers()
{
    if (m_pHelper) {
        m_pHelper->Post();
        m_pHelper = 0;
    }
}
