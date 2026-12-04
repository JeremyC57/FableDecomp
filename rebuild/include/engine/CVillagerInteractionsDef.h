#ifndef FABLE_ENGINE_CVILLAGERINTERACTIONSDEF_H
#define FABLE_ENGINE_CVILLAGERINTERACTIONSDEF_H
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"

// The retail constructor at 00456F09 and Copy at 0045E620 establish the member offsets.
class CVillagerInteractionsDef : public CParentDefClassBase {
public:
    CDefString Animation1;                                  // +0x3C
    CDefString Animation2;                                  // +0x40
    float      Distance;                                    // +0x44
};
#endif
