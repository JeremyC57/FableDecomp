# Overlay for 0x00837570 CThingTrackNode::Save (B13A run 2)
- engine/CThing.h: current repo header + one add-only opt-in FABLE_RETAIL_CTHING_PEEKTHINGMANAGER (protected inline
  `const CThingManager& PeekThingManager() const { return *PeekPCurrentThingManager(); }`). Evidence: FableWin.pdb (one PDB set)
  ?PeekThingManager@CThing@@IBEABVCThingManager@@XZ at 0x01CF1880 forwarding ?PeekPCurrentThingManager@CThing@@SIPBVCThingManager@@XZ;
  FableWin's CThingTrackNode::Save 0x027FD3A0 calls it before RemapUIDForSerialisation. Default branch untouched; pin_asserts: 0 pinned.
