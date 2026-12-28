#ifndef FABLE_ENGINE_THITLOCATIONINTERSECTIONELEMENT_H
#define FABLE_ENGINE_THITLOCATIONINTERSECTIONELEMENT_H
// The record CTCHitLocations' two intersection searches (0x008168B0, 0x008169B0) collect and sort, and its comparator.
// Ego_r.pdb: both file-local, THitLocationIntersectionElement 32 bytes with these members, the comparator empty.
#include "engine/C3DVector.h"
namespace NHitLocations { class CHitLocation; }
namespace {
struct THitLocationIntersectionElement {             // implicit memberwise copy, trivial assignment
    long                         key;                // +0x00
    NHitLocations::CHitLocation* hit_location;       // +0x04
    C3DVector                    intersection_pos;   // +0x08
    C3DVector                    outward_normal;     // +0x14
};
struct THitLocationIntersectionElementPred {         // passed by value in a 4-byte slot
    bool operator()(const THitLocationIntersectionElement& a, const THitLocationIntersectionElement& b) const { return a.key < b.key; }
};
}
#endif
