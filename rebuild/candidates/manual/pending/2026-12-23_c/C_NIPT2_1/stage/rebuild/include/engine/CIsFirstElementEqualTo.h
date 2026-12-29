#ifndef FABLE_ENGINE_CISFIRSTELEMENTEQUALTO_H
#define FABLE_ENGINE_CISFIRSTELEMENTEQUALTO_H
// CIsFirstElementEqualTo -- the predicate of tcd_explosion.cpp for the emitters of an explosion: is the thing of the (thing, frame) pair the held one?
// Class record in Ego_r.pdb and FableWin.pdb: unnamed namespace, 8 bytes, public constructor and operator(), private member Value at +0x00; copy constructor,
// destructor and assignment are written by the compiler. CTCDExplosion::FrameUpdate 0x0080D750 hands it to std::remove_if 0x0080E2F0.
// The includer sets FABLE_RETAIL_CINTELLIGENTPOINTER and, when it copies the predicate, FABLE_RETAIL_CINTELLIGENTPOINTER_COPY.
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
namespace {
class CIsFirstElementEqualTo {
public:
    CIsFirstElementEqualTo(const CIntelligentPointer<CThing>& value) : Value(value) { }                                   // 0x0080E1A0
    // FableWin.exe 0x02770170 calls operator==(entry.first, Value), which compares the two GetPItem results.
    bool operator()(const std::pair<CIntelligentPointer<CThing>, long>& entry) const { return entry.first.GetPItem() == Value.GetPItem(); }
private:
    CIntelligentPointer<CThing> Value;                                                                                   // +0x00
};
}
#endif
