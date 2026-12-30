#ifndef FABLE_LIBPK_CAUDIOFORMAT_H
#define FABLE_LIBPK_CAUDIOFORMAT_H
struct CAudioFormat {
    unsigned long m_length, m_loopStart, m_loopEnd;
    unsigned short m_channels, m_codec;
    unsigned long m_sampleRate;
#ifdef FABLE_RETAIL_CAUDIOFORMAT_DEFAULT_CTOR    // opt-in (row 0x00C267E0, where it is expanded): one channel at 44.1 kHz, no data yet
    CAudioFormat() : m_length(0), m_loopStart(0), m_loopEnd(0), m_channels(1), m_codec(0), m_sampleRate(44100) { }
#endif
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
#ifdef FABLE_RETAIL_CAUDIOFORMAT_PCM_CTOR
    // Opt-in (row 0x00C2D920 GetPCMBufferSize, where it is expanded): 16-bit PCM at 44.1 kHz with this number of channels, no data yet
    CAudioFormat(unsigned short channels)
    {
        m_length = 0;
        m_loopStart = 0;
        m_loopEnd = 0;
        m_sampleRate = 44100;
        m_channels = channels;
        m_codec = 0;
    }
#endif
#ifdef FABLE_RETAIL_CAUDIOFORMAT_CHECKPLAYABLE_DECL
    // Retail opt-in (row 0x00C26090): declaration of 0x00C2D7B0 only, under its decided name and types; off by default, no layout change.
public:
    long CheckPlayable();   // 0x00C2D7B0
#endif
#ifdef FABLE_RETAIL_CAUDIOFORMAT_LOOP            // opt-in, declarations only: the byte rate and the loop of the sample
    float GetBytesPerSecond();                   // 0x00C2D840
    long HasLoop();                              // 0x00C2D8E0
    unsigned long GetLoopStart() const;          // 0x00C2D900
    unsigned long GetLoopEnd() const;            // 0x00C2D910
    unsigned long GetBlockAlign();               // 0x00C2D7D0
    float GetBytesPerSample();                   // 0x00C2D970
#endif
};
#endif
