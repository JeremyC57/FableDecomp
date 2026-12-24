#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                                // ~CCharString 0x0099EAE0
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"                          // CDefPointer<T> (forced-inline release)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                              // vtable 0x0125BE0C; ~CTCBase 0x00686830
class CThing;
class CFishingDef;
class CTCFishing : public CTCBase {
public:
    CIntelligentPointer<CThing> PFish;                      // +0x0c
    unsigned char _pad_0x14[0x30];                          // +0x14 Stage .. +0x40 Score (no destructor)
    CCharString Text;                                       // +0x44
    unsigned char _pad_0x48[0x18];                          // +0x48 TextTimer .. +0x5c CurrentFishWeight
    CDefPointer<const CFishingDef> PDef;                    // +0x60
};

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CTCFishing* object)
{
    object->CTCFishing::~CTCFishing();
}
