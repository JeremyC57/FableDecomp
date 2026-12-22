// NProgressDisplay::StartProgress(bool a, bool b, bool c, bool d, bool e, bool f) -- forward the six start flags to the installed progress display (virtual slot 1) when one is set
// Leaf: ?StartProgress@NProgressDisplay@@YIX_N00000@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E9EF0, length 45 bytes. PDB: ?StartProgress@NProgressDisplay@@YIX_N00000@Z
//   (`__fastcall`: a/b in ecx/edx, the other four on the stack, `ret 10h`).
// Callees: CAProgressDisplay::StartProgress through vtable slot 1 (`call [esi+4]`; CProgressDisplay is the implementation).
// Globals: the CCountedPointer<CAProgressDisplay> progress display @ 0x013CAA38 (its Data word; set by the landed
//   SetProgressDisplay 0x009E9FD0; the landed StopProgress 0x009E9F20 calls slot 2 the same way).
// Shape: the pointer loaded once into eax and reused as `this`; the four stack flags are re-pushed through edi as whole
//   dwords (bool parameters are not re-widened), then edx and ecx.
class CCharString;

class CAProgressDisplay                            // abstract progress-display interface
{
public:
    virtual ~CAProgressDisplay();                                                          // slot 0
    virtual void StartProgress(bool a, bool b, bool c, bool d, bool e, bool f) = 0;       // slot 1
    virtual void StopProgress(bool a, bool b) = 0;                                         // slot 2
    virtual void DisplayProgress(const CCharString& text, float progress, bool a, bool b) = 0;   // slot 3
};

class CCountedPointerInfo;
#include "engine/CCountedPointer.h"

namespace NProgressDisplay {
extern CCountedPointer<CAProgressDisplay> PProgressDisplay;   // 0x013CAA38 (both PDBs; was ::g_ProgressDisplay)
void __fastcall StartProgress(bool a, bool b, bool c, bool d, bool e, bool f)
{
    if (PProgressDisplay.Data)
        PProgressDisplay->StartProgress(a, b, c, d, e, f);
}
}
