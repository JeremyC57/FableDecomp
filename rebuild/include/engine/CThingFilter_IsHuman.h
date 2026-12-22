#ifndef FABLE_ENGINE_CTHINGFILTER_ISHUMAN_H
#define FABLE_ENGINE_CTHINGFILTER_ISHUMAN_H
// Ego_r.pdb / FableWin.pdb ??RCThingFilter_IsHuman@@QBE_NABVCThingCreatureBase@@@Z (retail 0x006A7B90, out of line); no data members.
#include "stlport/fable_containers.h"
class CThingCreatureBase;
class CThingFilter_IsHuman : public std::unary_function<CThingCreatureBase,bool> {
public:
    bool operator()(const CThingCreatureBase& creature) const;           // 0x006A7B90
};
#endif
