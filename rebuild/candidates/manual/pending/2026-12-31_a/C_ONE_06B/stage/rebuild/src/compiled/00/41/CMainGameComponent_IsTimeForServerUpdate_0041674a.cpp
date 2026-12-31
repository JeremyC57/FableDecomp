// CMainGameComponent::IsTimeForServerUpdate(long frame) const -- whether the server should step: never while the component is inactive, always under the forced/unthrottled flags, else when the next present lies more than one world frame past `frame`
// Leaf: ?IsTimeForServerUpdate@CMainGameComponent@@QBE_NJ@Z
// Naming wave 18: the global stand-in g_WorldFramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe @ 0x0041674A, 93 bytes, thiscall `ret 4`; al doubles as the zero register and the false result.
// Body: if (m_b09) { if ((GRenderOnlyWhenRecordingMovie && g_pInputManager->b38 && !GRecordMovie) || g_b13B8688) return true;
// float framesAhead = ConvertGTToWF(GetGameTimeOfNextPresentCompletion() /*0x004166E2*/) - frame; if (framesAhead > 1.0f)
// return true; } return false.
// Layout: CGameComponent base (two vptrs, bool +0x08, bool +0x09) as in the landed ForceRender model; no engine header
// exists for CMainGameComponent. g_pInputManager @ 0x013B8388 (bool at +0x38); the three bool flags 0x013B860C and
// 0x013B8629 have their Ego_d.pdb names, 0x013B8688 is unnamed; CMainGameComponent::GetConstantFPS() is the long at 0x01375550 (1.0f at 0x0122DED8).
// Names: Ego_r.pdb ?IsTimeForServerUpdate@CMainGameComponent@@QBE_NJ@Z (0x00415A13 in Ego_r); ConvertGTToWF is
// ?ConvertGTToWF@CMainGameComponent@@IBENN@Z (out-of-line copy 0x0041623E: gt / (1.0f / WFPS)).
// Shape: the `float framesAhead` local is what keeps a copy for the compare (fisub; fstp st(1); fld st(0); fcomp dword
// 1.0f); a double local or a direct compare gives `fcomp qword` with no copy. The nested if with returns inside the
// m_b09 block gives the single `xor al,al` false exit.
// Opt: size TU (`#pragma optimize("s", on)`: cmp byte [mem], al against the zeroed al).
#pragma optimize("s", on)

class CInputManager { public: char _pad[0x38]; bool b38; };
extern CInputManager* GPInputManager;                   // 0x013B8388 ?GPInputManager@@3PAVCInputManager@@A
extern bool GRenderOnlyWhenRecordingMovie;                           // 0x013B860C
extern bool GRecordMovie;                           // 0x013B8629
extern bool g_b13B8688;                           // 0x013B8688

class CMainGameComponent
{
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
private:
public:
    void* _vfptr;                                 // +0x00 CBaseClass
    void* _vfptrEntry;                            // +0x04 CComponentListEntry
    bool m_b08;                                   // +0x08
    bool m_b09;                                   // +0x09
    protected: double GetGameTimeOfNextPresentCompletion() const; public:   // 0x004166E2 (Ego_r + FableWin: protected)
    bool IsTimeForServerUpdate(long frame) const;
protected:
    double ConvertGTToWF(double gameTime) const { return gameTime / (1.0f / CMainGameComponent::GetConstantFPS()); }
};

bool CMainGameComponent::IsTimeForServerUpdate(long frame) const
{
    if (m_b09) {
        if ((GRenderOnlyWhenRecordingMovie && GPInputManager->b38 && !GRecordMovie) || g_b13B8688) return true;
        float framesAhead = ConvertGTToWF(GetGameTimeOfNextPresentCompletion()) - frame;
        if (framesAhead > 1.0f) return true;
    }
    return false;
}