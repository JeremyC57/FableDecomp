#ifndef FABLE_ENGINE_NANIMATIONEVENTS_CISEVENTINDEXEQUALTO_H
#define FABLE_ENGINE_NANIMATIONEVENTS_CISEVENTINDEXEQUALTO_H
// NAnimationEvents::CIsEventIndexEqualTo: base, member and access from the class record of FableWin.pdb; size 4 in Ego_r.pdb.
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
namespace NAnimationEvents {
class CIsEventIndexEqualTo : public std::unary_function<CEvent, bool> {
public:
    CIsEventIndexEqualTo(unsigned long index) : Index(index) { }
    bool operator()(const CEvent& event) const { return event.Index == Index; }
private:
    unsigned long Index;                                                  // +0x00
};
}
#endif
