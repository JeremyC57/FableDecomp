#ifndef FABLE_ENGINE_CISCANDLENEEDINGCHANGING_H
#define FABLE_ENGINE_CISCANDLENEEDINGCHANGING_H
// CIsCandleNeedingChanging: the predicate with which a state group looks for the next candle. Base, member and access from the class record of FableWin.pdb; size 4 in Ego_r.pdb.
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CAIStateGroup_LightHomeCandle;
class CIsCandleNeedingChanging : public std::unary_function<CIntelligentPointer<CThing>, bool> {
public:
    CIsCandleNeedingChanging(const CAIStateGroup_LightHomeCandle* home_candle) : HomeCandle(home_candle) { }
    bool operator()(const CIntelligentPointer<CThing>& thing) const;      // 0x00946C60
private:
    const CAIStateGroup_LightHomeCandle* HomeCandle;                      // +0x00
};
#endif
