// CSubtitleRenderer::IsTextReadyForClickPast() const -- the shown text may be clicked past: the cutscene allows skipping (or a forced/click display flag 0x48 is set), the text is complete (flag 2) and has been up for more than 0.2 s
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048E072, 48 bytes, plain `ret`.
// Callees: CSubtitleRenderer::IsCutsceneSkippable @ 0x0048DE44 (landed; same TU). Constant: 0.2f @ 0x012305A0.
// Shape: `if (!IsCutsceneSkippable() && !(DisplayFlags & 0x48)) return false; return (DisplayFlags & 2) &&
// TextTimer > 0.2f;` in the subtitle renderer's size TU. Retail keeps `this` in ecx across the call because the
// callee is compiled EARLIER in the same TU and VC7.1 knows it leaves ecx alone (its body is reproduced above
// under `auto_inline(off)`); the false exit after `test al,al` returns the callee's al as is, and the `&&`
// result is the full-register 0/1 (`xor eax,eax ; inc eax`) of a size TU.
// Name: the catalog label "CSubtitleRenderer_EvaluateCutsceneSkippability" and the landed caller's
// "IsTextFullyShown?" are guesses; Ego_r.pdb's CSubtitleRenderer has `?IsTextReadyForClickPast@CSubtitleRenderer@@QBE_NXZ`,
// the only const bool no-argument member that fits a click-past test (IsWaitingForClickPast 0x0048DB46 and
// IsInInteractiveState 0x00490A22 are landed; IsCameraReadyToChange/IsThirdButtonActive read other state).
// Layout: the local retail model of the landed 0x0048DE44 (DisplayFlags +0x7C, TextTimer +0x8C; the engine
// header is the PDB view with 16-byte vectors, 0x10 lower).
// Leaf: ?IsTextReadyForClickPast@CSubtitleRenderer@@QBE_NXZ
#include "../src/compiled/00/48/CSubtitleRenderer_IsCutsceneSkippable_0048de44.cpp"

bool CSubtitleRenderer::IsTextReadyForClickPast() const
{
    if (!IsCutsceneSkippable() && !(DisplayFlags & 0x48))
        return false;
    return (DisplayFlags & 2) && TextTimer > 0.2f;
}
