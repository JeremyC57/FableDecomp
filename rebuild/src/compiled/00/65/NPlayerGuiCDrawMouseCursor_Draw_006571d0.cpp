// NPlayerGui::CDrawMouseCursor::Draw(const CEnginePrimitivePrepareInfo&) -- when the mouse cursor is globally visible, mark this drawer as drawing and touch the GUI definition
// Leaf: ?Draw@CDrawMouseCursor@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; the one stack argument (unused) is the drawer's const CEnginePrimitivePrepareInfo&
//   (was modelled as a long). No engine header declares CDrawMouseCursor (NF533-1). Was ?Draw@CDrawMouseCursor@NPlayerGui@@QAEXJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006571D0, length 21 bytes (+ int3 padding).
// Callees: PeekGuiDef @ 0x00438570 (`__fastcall`, no arguments; its result is not used -- the rest of the drawing was compiled out, the call survives).
// The global visibility byte is at 0x0137575B. CDrawBase::Drawing is the byte at +0x18 (PDB CDrawBase: PlayerGui +4 .. Bank +0x14, Drawing +0x18).
// The one stack argument (`ret 4`) is unused (the drawer's Draw(...) signature); it is modelled as a long. Shape: `mov al,[flag] ; test ; je ; mov byte ptr [ecx+18h],1 ; call`.
class CPlayerGuiDef;
class CEnginePrimitivePrepareInfo;
class CPlayerGui {
public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();   // 0x00438570
};    // 0x00438570
namespace NGlobalConsole { extern bool EnableMouseCursor; }   // 0x0137575B (Ego_d)

namespace NPlayerGui {

class CDrawMouseCursor { public:
    unsigned char _pad[0x18];                      // vptr and the cached GUI pointers
    bool          Drawing;                         // +0x18 (CDrawBase::Drawing)
    void Draw(const CEnginePrimitivePrepareInfo& info);
};

void CDrawMouseCursor::Draw(const CEnginePrimitivePrepareInfo&)
{
    if (NGlobalConsole::EnableMouseCursor) {
        Drawing = true;
        (&CPlayerGui::PeekGuiDef());
    }
}

}