#ifndef FABLE_LIBPK_CAUDIOFORMAT_H
#define FABLE_LIBPK_CAUDIOFORMAT_H
struct CAudioFormat {
    unsigned long m_length, m_loopStart, m_loopEnd;
    unsigned short m_channels, m_codec;
    unsigned long m_sampleRate;
    unsigned long SamplesToBytes(unsigned long samples);
#ifdef FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
    unsigned long BytesToSamples(unsigned long);
    float BytesToSeconds(unsigned long);
    unsigned long GetPCMBufferSize();
    float GetApproxDurationInSecs();
#endif
};
#endif
