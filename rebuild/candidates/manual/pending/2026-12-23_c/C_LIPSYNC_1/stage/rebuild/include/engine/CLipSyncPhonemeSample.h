#ifndef FABLE_ENGINE_CLIPSYNCPHONEMESAMPLE_H
#define FABLE_ENGINE_CLIPSYNCPHONEMESAMPLE_H
// CLipSyncPhonemeSample -- one phoneme of a lip-sync track. Type record in Ego_r.pdb: 16 bytes, Symbol, ID, SampleFrame; the two constructors, the
// destructor and operator= below as recorded there (0x103 = made by the compiler: the copy constructor, the destructor and operator=).
// The STLport helpers of vector<CLipSyncPhonemeSample> at 0x00A49B70 to 0x00A4AE00 work on it.
#ifndef FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING
#endif
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CSpeechFrame;
class CDataOutputStream;

class CLipSyncPhonemeSample {
public:
#ifdef FABLE_RETAIL_CLIPSYNCPHONEMESAMPLE_ASSIGN              // for the row that defines operator= itself
    CLipSyncPhonemeSample& operator=(const CLipSyncPhonemeSample& other);      // 0x00A49CE0
#endif
    void WriteToFile(CDataOutputStream& stream) const;                         // 0x00A48B50
    CCharString                   Symbol;                  // +0x00
    unsigned long                 ID;                      // +0x04
    CCountedPointer<CSpeechFrame> SampleFrame;             // +0x08
};

#endif
