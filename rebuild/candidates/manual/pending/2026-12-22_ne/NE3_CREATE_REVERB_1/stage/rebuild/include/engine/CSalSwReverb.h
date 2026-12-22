#ifndef FABLE_CSAL_SW_REVERB_H
#define FABLE_CSAL_SW_REVERB_H
#include "engine/CSalOpenALReverb.h"
// The software reverb of the GameCODA library, declared for CSalPlatform::CreateReverb 0x00C3E640, which allocates 0x824 bytes for it when the
// platform has no hardware device. Names: SDK 2.10 CODAApi.lib, ??0CSalSwReverb@@QAE@XZ and ??_7CSalSwReverb@@6B@.
// Retail: constructor 0x00C54090 (base constructor 0x00C6AD70, class table 0x012B89C8, member 0x00C6AFC0 at +0x2F8). The table has the eight
// slots of CSalBaseReverb; those that differ from the base table 0x012B95C4 are declared here. The members past the base are not modelled.
class CSalSwReverb:public CSalBaseReverb {
public:
 CSalSwReverb();                                    // 0x00C54090
 virtual ~CSalSwReverb();
 virtual int Create(CSalPlatform*);                 // slot 1 0x00C547A0
 virtual void Release();                            // slot 2 0x00C54170
 virtual bool IsSoftware()const;                    // slot 3 0x00C54100
 virtual void Update(const CCodaEnvironment*);      // slot 5 0x00C54190
 virtual void Process();                            // slot 6 0x00C546E0
private:
 unsigned char Opaque220[0x824-0x220];
};
FABLE_STATIC_ASSERT(sizeof(CSalSwReverb)==0x824);
#endif
