// CTCOracleMinigame::OutputsFiring() -- true when any of the four symbol slots (SymbolsFiring +0xC0) is firing
// Leaf: ?OutputsFiring@CTCOracleMinigame@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E5D00, thiscall, plain `ret`.
// NF549 (2026-11-30; item 3, class move R522-7): was ?OutputsFiring@CTCOracleMinigame_Methods@@QAE_NXZ (a row-local `_Methods` carrier on
//   the generated layout); now the member engine/CTCOracleMinigame.h declares in its retail branch (FABLE_RETAIL_CTCORACLEMINIGAME_CLASS,
//   the landed 0x007E7000 HasFrameUpdate preamble). Ego_r.pdb / FableWin.pdb ?OutputsFiring@CTCOracleMinigame@@QAE_NXZ.
//   The landed same-TU UpdateTints 0x007E6450 defines this body plain `inline` (retail expands it there) and emits a pick-any copy that
//   reads EQ here (pk); a strong definition in this row is an LNK duplicate against it (measured: definer link +1). So this row defines
//   the body `inline` too and emits its pick-any copy through the anonymous-namespace helper below (NF535-1 / NF540-3 row-carried form,
//   NF543-3: the owner already emits the pick-any copy, so no strong copy is added).
#define FABLE_RETAIL_CTCORACLEMINIGAME_CLASS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCOracleMinigame.h"  // retyped onto the PDB layout; byte parity re-verified

inline bool CTCOracleMinigame::OutputsFiring()
{
    for (int i = 0; i < 4; i++)
    {
        if (this->SymbolsFiring[i] != 0)
            return true;
    }
    return false;
}

namespace {
class CTCOracleMinigameEmit { public: static bool Use(CTCOracleMinigame& minigame); };
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline public member (the row's leaf) as a pick-any COMDAT; internal to this TU,
//   never called.
#pragma inline_depth(0)
bool CTCOracleMinigameEmit::Use(CTCOracleMinigame& minigame)
{
    return minigame.OutputsFiring();
}
#pragma inline_depth()
}
