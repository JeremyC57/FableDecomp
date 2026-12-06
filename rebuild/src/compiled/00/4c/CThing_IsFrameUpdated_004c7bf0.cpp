// CThing::IsFrameUpdated() const -- a thing is updated this frame when it has no base def, its def says always frame-update, it was rendered
// this frame, or a frame update is being forced. CThing vftable 0x01239ABC slot 44.
// Leaf: ?IsFrameUpdated@CThing@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7BF0, 74 bytes. Name: Ego_r.pdb + FableWin.pdb ?IsFrameUpdated@CThing@@UBE_NXZ (public const virtual;
//   was the QAE stand-in). Callees: CThing virtual slot 27 (+0x6c) through the inlined IsRenderedThisFrame (0x004C78F0).
// Option S thin row (agent BEH15, run rs44): retail thing.obj holds IsRenderedThisFrame and IsFrameUpdated (Ego_r release\thing.obj #24 / #54,
//   FableWin debug\thing.obj #40 / #192), and the inlining comes from that shared translation unit, so the body lives in the owner row
//   0x004C78F0; this row compiles that unit with no code of its own.
#include "../src/compiled/00/4c/CThing_IsRenderedThisFrame_004c78f0.cpp"
