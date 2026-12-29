// CSubtitleRenderer::PrepareForLoad() -- leave cutscene mode and reset the four display flags.
// Leaf: ?PrepareForLoad@CSubtitleRenderer@@QAEXXZ
// NF535 item 4 probe (2026-11-30; F532-10 pattern): the self respelled from the made-up ResetCutsceneState (in no PDB name set) to its own
//   class's PDB name ?PrepareForLoad@CSubtitleRenderer@@QAEXXZ (Ego_r.pdb + FableWin.pdb), the spelling the table binds at this address. Binder 0x00438460.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004933E6, length 40 bytes.
// Callee: CSubtitleRenderer::SetAsInCutscene(bool) @ 0x0049319C with `false` (the manifest labels the callee
// CSubtitleRenderer and this body "CAIStateGroup_MinionBehaviourSad::CleanupLeaf", a propagated AI label --
// the +0xe0.. flag bytes and the subtitle callee place it in the renderer; module/leaf are descriptive).
// Shape: the call first (`push 0` before `mov esi,ecx` is scheduling), then one `true` and three `false`
// byte stores at +0xe0, +0xe1, +0xe2, +0xe6 in statement order.
// Size mode: 0x004933E6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
class CSubtitleRenderer { public:
    unsigned char _pad[0xe0];
    bool m_visible;                         // +0xe0
    bool m_fading;                          // +0xe1
    bool m_queued;                          // +0xe2
    unsigned char _pade3[3];                // +0xe3
    bool m_forced;                          // +0xe6
    void SetAsInCutscene(bool inCutscene);  // 0x0049319C
    void PrepareForLoad();
};

void CSubtitleRenderer::PrepareForLoad()
{
    SetAsInCutscene(false);
    m_visible = true;
    m_fading = false;
    m_queued = false;
    m_forced = false;
}