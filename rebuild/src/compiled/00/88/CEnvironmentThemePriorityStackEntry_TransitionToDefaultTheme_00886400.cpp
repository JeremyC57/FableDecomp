// public: void __thiscall NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::TransitionToDefaultTheme(float)
// Leaf: ?TransitionToDefaultTheme@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00886400, length 36 bytes.
// Callees: GFGetTime @ 0x009E1BC0 (a double in st0, stored straight into +0x20). Shape: the -1 store is an immediate, the weight copy goes through ecx as a dword;
// `ret 4`.
// Name: as in the PDB name sets; the class is the one of the shared header.
double __fastcall GFGetTime();                        // 0x009E1BC0

namespace NEnvironmentInternal {
class CEnvironmentThemePriorityStackEntry {
public:
    float         m_currentWeight;                 // +0x00
    unsigned char _pad[0x10];
    long          m_targetTheme;                   // +0x14
    float         m_weight;                        // +0x18
    bool          m_transitioning;                 // +0x1c
    unsigned char _pad1d[3];
    double        m_startTime;                     // +0x20
    float         m_transitionParam;               // +0x28
    void TransitionToDefaultTheme(float transitionTime);
};
}

void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::TransitionToDefaultTheme(float transitionTime)
{
    m_targetTheme = -1;
    m_transitioning = true;
    m_startTime = GFGetTime();
    m_transitionParam = transitionTime;
    m_weight = m_currentWeight;
}
