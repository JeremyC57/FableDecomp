// CThingTrackNode::CThingTrackNode() -- CThingPhysical(10) out of line, the inline CThingGameObject layer (vftable 0x01244F7C, PThingStandingOn
//   default-constructed at +0xC0), then CThingTrackNode's vftable 0x01272CE4, TrackName (+0xE8) constructed, and the links, UIDs and the
//   start / end flags cleared in the body from one `xor eax,eax`
// Leaf: ??0CThingTrackNode@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00837C70, 108 bytes, plain `ret`. Callers: 0x00527360 CThingTrackNode::Alloc (tail jump),
//   0x008383D0 CThingTrackNode::Create.
// Port (agent BEH25, 2026-12-06, landing beh24_u4C9030 open list): the local CCharString / CThing / CThingGameObject / CThingTrackNode models ->
//   the shared headers (the 0x005299C0 CThingVillage ctor's opt-in set). The base call now binds the PDB spelling at 0x005296B0,
//   ??0CThingPhysical@@QAE@K@Z (Ego_r + FableWin; that address's self), not the local ??0CThing@@QAE@J@Z (NAME_FIXES, BEH24).
//   ??0CThingTrackNode@@QAE@XZ: Ego_r + FableWin, user-declared public (R1_CTOR_FLAGS), engine/CThingTrackNode.h _CTOR. The new
//   FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES declares the vftable's CThingTrackNode slot owners, so the emitted ??_7CThingTrackNode@@6B@ names
//   retail's slots. The TU includes the destructor row 0x00836D00 (Option S: the same retail TU, thing_track_node 0x00836C50..0x0083852F),
//   so its ??_GCThingTrackNode inlines ~CThingTrackNode as retail's 0x00838500 does (47 bytes); declared but not defined, the ??_G would be the
//   28-byte call form.
#include "../src/compiled/00/83/CThingTrackNode_CThingTrackNode_00836d00.cpp"

CThingTrackNode::CThingTrackNode()
    : CThingGameObject(10)
{
    NextNode = 0;
    PreviousNode = 0;
    NextNodeUID = 0;
    PreviousNodeUID = 0;
    IsStart = false;
    IsEnd = false;
}
