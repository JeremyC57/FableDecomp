// CXMVPlayer::SetNoHangulWordWrap -- LF1 link-first respell (group 1)
// Leaf: ?SetNoHangulWordWrap@CXMVPlayer@@SIX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BC8A0
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CXMVPlayer setter (SetLeftAlignText / SetNoHangulWordWrap); it writes the static member LeftAlignText / NoHangulWordWrap (Ego_d carved ?LeftAlignText@CXMVPlayer@@0_NA / ?NoHangulWordWrap@CXMVPlayer@@0_NA), which stays the landed data stand-in g_flag_013ca7ea / g_flag_013ca7eb here.
//   Was the stand-in `SetLeftAlignText`.
#define FABLE_RETAIL_CXMVPLAYER_TEXTLAYOUT_SETTERS
#include "engine/CXMVPlayer.h"
extern bool g_flag_013ca7eb;                        // 0x013CA7EB
void __fastcall CXMVPlayer::SetNoHangulWordWrap(bool value)
{
    g_flag_013ca7eb = value;
}
