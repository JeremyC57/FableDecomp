#if defined(FABLE_RETAIL_CTCDHEROSUIT_PASS33) && !defined(FABLE_ENGINE_CTCDHEROSUIT_PASS33_H)
#define FABLE_ENGINE_CTCDHEROSUIT_PASS33_H
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
// Static API only. No instance layout is assumed here.
class CTCDHeroSuit {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType();
};
#endif
