// libpk/CAudioFormat.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CAudioFormat
#ifdef FABLE_RETAIL_CAUDIOFORMAT_BYTESTOSAMPLES_DECL
public:
    unsigned long BytesToSamples(unsigned long);
#endif
// class CAudioFormat
#ifdef FABLE_RETAIL_CAUDIOFORMAT_GETBYTESPERSECOND_DECL
public:
    float GetBytesPerSecond();
#endif
// class CAudioFormat
#ifdef FABLE_RETAIL_CAUDIOFORMAT_GETLOOPEND_DECL
public:
    unsigned long GetLoopEnd();
#endif
