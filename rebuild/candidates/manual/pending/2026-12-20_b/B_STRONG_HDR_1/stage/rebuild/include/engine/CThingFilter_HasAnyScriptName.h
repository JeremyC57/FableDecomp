#ifndef FABLE_ENGINE_CTHINGFILTER_HASANYSCRIPTNAME_H
#define FABLE_ENGINE_CTHINGFILTER_HASANYSCRIPTNAME_H
// CThingFilter_HasAnyScriptName: empty predicate, Ego_r.pdb / FableWin.pdb ??RCThingFilter_HasAnyScriptName@@QBE_NABVCThing@@@Z (out of line,
// retail 0x006A74F0), FableWin.pdb ??0CThingFilter_HasAnyScriptName@@QAE@XZ (inline in retail). Rows 0x004B26B0 / 0x004BAA50.
#include "stlport/fable_containers.h"
class CThing;
class CThingFilter_HasAnyScriptName : public std::unary_function<CThing,bool> {
public:
    CThingFilter_HasAnyScriptName(){}
    bool operator()(const CThing& thing) const;                          // 0x006A74F0
};
#endif
