#include "rebuild_abi.h"
// CTCMultiStrike::CancelForCutscene @ 0x007cc9c0
// Naming (NF481 gen): 0x004C9840 ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z (was ?Cancel@Sub@@QAEXH@Z, MEMBER)
#include "engine/ETCInterfaceType.h"
class CThing { public: void RemoveTC(ETCInterfaceType); };  // NF481: PDB declaration (bodiless, r3)
struct Sub { void Cancel(int n); };
class CTCMultiStrike { public: char pad4; Sub *m_sub; char pad[0x14-8]; char m_active; void CancelForCutscene(); };
void CTCMultiStrike::CancelForCutscene(){
    if (!m_active) return;
    reinterpret_cast<CThing*>(m_sub)->RemoveTC((ETCInterfaceType)(0x87));
}