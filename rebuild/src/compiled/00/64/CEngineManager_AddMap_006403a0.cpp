// CEngineManager::AddMap(long map) -- tell every registered engine (the STLport list Engines at +4) about the new map through CIEngine virtual slot 42 with a zero flag
// Leaf: ?AddMap@CEngineManager@@QAEXJ@Z
// Naming (NF536, 2026-11-30; F534-4): Ego_r.pdb ?AddMap@CEngineManager@@QAEXJ@Z. The row moves onto the shared headers: engine/CEngineManager.h
//   declares `void AddMap(long map);` (0x006403A0) and the private std::list<CIEngine*> Engines (+0x04), engine/CIEngine.h (FABLE_RETAIL_CIENGINE)
//   declares slot 42 `virtual void AddMap(long, long);`. Was self ?AddMap@CEngineManager@@QAEXPAX@Z over the row-local CEngineManager /
//   SComponentNode / CEngineComponent_00640320 stand-ins.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006403A0, length 45 bytes.
// Callees: virtual slot 42 (+0xa8, AddMap(map, 0)). Shape: the map is loaded into ebx only when the list is non-empty (ebx saved inside the branch); the
// node runs in esi, the engine is loaded straight into ecx, and the loop test re-reads the sentinel from the object (`cmp esi,[edi+4]`).
#define FABLE_RETAIL_CIENGINE
#include "engine/CEngineManager.h"
#include "engine/CIEngine.h"

void CEngineManager::AddMap(long map)
{
    for (std::list<CIEngine*>::iterator it = Engines.begin(); it != Engines.end(); ++it)
        (*it)->AddMap(map, 0);
}
