// CCodeSectionManager::UnloadSection(unsigned long) -- for a real handle, clear the section descriptor's loaded flag if it is set
// Leaf: ?UnloadSection@CCodeSectionManager@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F02F0, length 41 bytes.
// Callee: 0x009F0240 ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z (Ego_r.pdb + FableWin.pdb: private, CSectionDesc the nested struct;
// returns a reference into the SectionDesc map, or a static empty descriptor when the handle is unknown; called twice because it is out of line).
// The handle test is against (unsigned long)-1; both calls pass the handle through from its slot.
// DEF77: `this`, CSectionDesc and the callee on engine/CCodeSectionManager.h (opt-in _GETSECTIONDESC); was a row-local pad model whose public
//   GetSectionDesc over a global-scope CSectionDesc bound the made-up ?GetSectionDesc@CCodeSectionManager@@QAEAAUCSectionDesc@@K@Z. Bytes unchanged.
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#include "engine/CCodeSectionManager.h"

void CCodeSectionManager::UnloadSection(unsigned long handle)
{
    if (handle != (unsigned long)-1) {
        if (GetSectionDesc(handle).Loaded)
            GetSectionDesc(handle).Loaded = false;
    }
}
