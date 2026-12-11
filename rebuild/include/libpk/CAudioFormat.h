#ifndef FABLE_LIBPK_CAUDIOFORMAT_H
#define FABLE_LIBPK_CAUDIOFORMAT_H
struct CAudioFormat {
    unsigned long m_length, m_loopStart, m_loopEnd;
    unsigned short m_channels, m_codec;
    unsigned long m_sampleRate;
    unsigned long SamplesToBytes(unsigned long samples);
};
#endif
