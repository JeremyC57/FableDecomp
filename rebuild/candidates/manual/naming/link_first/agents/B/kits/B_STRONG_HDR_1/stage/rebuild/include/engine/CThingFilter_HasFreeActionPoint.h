#ifndef FABLE_ENGINE_CTHINGFILTER_HASFREEACTIONPOINT_H
#define FABLE_ENGINE_CTHINGFILTER_HASFREEACTIONPOINT_H
#include "stlport/fable_containers.h"
class CThing;
// Ego_r.pdb + FableWin.pdb ??RCThingFilter_HasFreeActionPoint@@QBE_NABVCThing@@@Z, out of line at 0x006A8B40. Empty filter with the
// family's std::unary_function<CThing,bool> base (engine/CThingFilter_None.h): the empty temporary gets no byte store in the callers.
class CThingFilter_HasFreeActionPoint : public std::unary_function<CThing,bool> {
public: bool operator()(const CThing& thing) const;                      // 0x006A8B40
};
#endif
