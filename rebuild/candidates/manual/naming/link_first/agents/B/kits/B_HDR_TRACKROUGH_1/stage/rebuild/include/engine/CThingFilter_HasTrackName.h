#ifndef FABLE_ENGINE_CTHINGFILTER_HASTRACKNAME_H
#define FABLE_ENGINE_CTHINGFILTER_HASTRACKNAME_H
// New header (B3, rows 0x0093CDB0 / 0x0093CC60). Ego_r.pdb CThingFilter_HasTrackName (4 bytes): CCharString TrackName +0x00.
// Methods: FableWin.pdb ??0CThingFilter_HasTrackName@@QAE@ABVCCharString@@@Z (inline; copy-constructs TrackName, 0x0093CC60 calls the
// CCharString copy ctor 0x0099EC30), ??1CThingFilter_HasTrackName@@QAE@XZ (inline, implicit here: destroys TrackName), and
// ??RCThingFilter_HasTrackName@@QBE_NABVCThingTrackNode@@@Z (Ego_r.pdb 0x005A3D40 / FableWin.pdb, out of line in retail at 0x006A7F30:
// compares the node's CThingTrackNode::TrackName +0xE8). The parameter name is descriptive.
#include "fable_string.h"
class CThingTrackNode;
class CThingFilter_HasTrackName {
public:
    CThingFilter_HasTrackName(const CCharString& track_name) : TrackName(track_name) {}
    bool operator()(const CThingTrackNode& node) const;                     // 0x006A7F30
private:
    CCharString TrackName;                                                  // +0x00
};
#endif
