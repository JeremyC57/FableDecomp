// behaviour test for 0x00C27BC0 CSoundPlayParameterOverride::GetGainSendFaders (descriptive names, descriptive_names.tsv): (base & ~mask) | word | mask
#include <cstdio>

struct CSoundPlayParameters {
    unsigned char  m_level, m_offset, m_flags, m_byteD;
    short          m_wordB;
    unsigned short m_gainSendFaders;
    unsigned short GetGainSendFaders() const { return m_gainSendFaders; }
    unsigned short GetByteD() const { return m_byteD; }
    void SetGainSendFaders(unsigned short value) { m_gainSendFaders = value; }
    void SetByteD(unsigned char value) { m_byteD = value; }
};

struct CSoundPlayParameterOverride {
    unsigned int   m_flags;
    unsigned short m_gainSendFadersMask, m_byteDMask;
    CSoundPlayParameters   m_sign;
    void SetGainSendFaders(unsigned short mask, unsigned short value) { m_gainSendFadersMask = mask; m_sign.SetGainSendFaders(value); }
    unsigned short GetGainSendFaders(unsigned short base) const;
};

unsigned short CSoundPlayParameterOverride::GetGainSendFaders(unsigned short base) const
{
    base &= ~m_gainSendFadersMask;
    base |= m_sign.GetGainSendFaders() | m_gainSendFadersMask;
    return base;
}

int main()
{
    CSoundPlayParameterOverride r; r.m_gainSendFadersMask = 0x00F0; r.m_sign.m_gainSendFaders = 0x0102;
    bool ok = r.GetGainSendFaders(0xFFFF) == (unsigned short)((0xFFFF & ~0x00F0) | 0x0102 | 0x00F0);
    ok = ok && r.GetGainSendFaders(0x0F0F) == 0x0FFF && r.GetGainSendFaders(0) == 0x01F2;
    r.m_gainSendFadersMask = 0; r.m_sign.m_gainSendFaders = 0;
    ok = ok && r.GetGainSendFaders(0x1234) == 0x1234;
    if (!ok) { std::printf("00c27bc0_TEST FAIL\n"); return 1; }
    std::printf("00c27bc0_TEST PASS\n");
    return 0;
}