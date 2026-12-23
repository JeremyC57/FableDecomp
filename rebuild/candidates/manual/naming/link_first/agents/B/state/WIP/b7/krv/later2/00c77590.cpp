// CVtable_012bf0c8::Clear() -- empty default: only the engines with delay memory override it (CFloatReverbDspEngine::Clear 0x00C69B60)
// Leaf: ?Clear@CVtable_012bf0c8@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C77590, 1 byte (ret). Slot 3 of the vftable 0x012BF0C8, its only reference.
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbDspEngine.obj has ?Clear@CReverbDspEngine@@UAEXXZ, the same body, in slot 3 of the same five-slot table; the landed
//   override 0x00C69B60 is Clear too. The class keeps the landed descriptive spelling of its other rows (SDK class CReverbDspEngine).
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"               // vtable 0x012BF050

class CVtable_012bf0c8 : public CReverbDspProcessor {
public:
    virtual ~CVtable_012bf0c8();                                       // slot 0: 0x00C77650 (deleting); body 0x00C775A0
    virtual void SetSettings(const void* settings, bool immediate);    // slot 1: 0x00C774A0
    virtual bool CommitAndProcess_00c774f0(const float* dry, bool active, const float* const* inputs, unsigned long count);   // slot 2
    virtual void Clear();                                              // slot 3: 0x00C77590
    virtual bool Process(const float* dry, bool active, const float* const* inputs, unsigned long count) = 0;   // slot 4
};

void CVtable_012bf0c8::Clear()
{
}
