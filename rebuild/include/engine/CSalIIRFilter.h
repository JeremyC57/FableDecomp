#ifndef FABLE_ENGINE_CSALIIRFILTER_H
#define FABLE_ENGINE_CSALIIRFILTER_H
// GameCODA debug CodeView: class V, size12, private int members +0/+4/+8.
// Named release object Process overloads are exact retail byte twins.
class CSalIIRFilter {
public:
    CSalIIRFilter();
    void SetLowPass(int iLevelHF,float fFrequencyRef);
#ifdef FABLE_RETAIL_CSALIIRFILTER_INLINE_CLEAR
    // Retail opt-in (NFB24, row 0x00C551D0): CSalSw3DVoice::InitParams expands Clear in line (0x00C55254 `mov [esi+22Ch],ebx` /
    // 0x00C5525A `mov [esi+238h],ebx`, the m_iZ words of m_filterDirect / m_filterEnvironment; the SDK 2.10 COMDAT has the same two
    // stores at +0x1A4 / +0x1B0), so the method is an inline of the class body there.
    void Clear() { m_iZ = 0; }
#else
    void Clear();
#endif
    bool IsSilent() const;
    void Process(short* pOutput,const short* pInput);
    void Process(short* pBuffer);
private:
    int m_iA;
    int m_iB;
    int m_iZ;
};
#endif
