#ifndef FABLE_LIBPK_CAUDIOFORMAT_H
#define FABLE_LIBPK_CAUDIOFORMAT_H
struct CAudioFormat {
    unsigned long m_length, m_loopStart, m_loopEnd;
    unsigned short m_channels, m_codec;
    unsigned long m_sampleRate;
#ifdef FABLE_RETAIL_CAUDIOFORMAT_CTOR            // CBankProcessor::AddSample 0x00C2E190 stores the codec before the channels
    CAudioFormat(unsigned long length, unsigned short channels, unsigned long sampleRate)
    {
        m_length = length;
        m_loopStart = 0;
        m_loopEnd = 0;
        m_codec = 0;
        m_channels = channels;
        m_sampleRate = sampleRate;
    }
#endif
    unsigned long SamplesToBytes(unsigned long samples);
#ifdef FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
    unsigned long BytesToSamples(unsigned long);
    float BytesToSeconds(unsigned long);
    unsigned long GetPCMBufferSize();
    float GetApproxDurationInSecs();
#endif
};
#endif
