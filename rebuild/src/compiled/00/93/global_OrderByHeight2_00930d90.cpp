// OrderByHeight2(CThing const* lhs, CThing const* rhs) -- the door sort's comparator: true when lhs stands lower than rhs (position Z).
// Leaf: ?OrderByHeight2@@YI_NPBVCThing@@0@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00930D90, 42 bytes, fastcall (lhs in ecx, rhs in edx); its address is taken at 0x00931502 by
//   CAIStateGroup_MinionReactToCriminal::Update (the std::sort predicate).
// Identity: Ego_r.pdb and FableWin.pdb both name ?OrderByHeight2@@YI_NPBVCThing@@0@Z in ai_state_group_minion_react_to_criminal.obj
//   (Ego_r right after InitStateGroup, as retail: 0x00930D70 InitStateGroup, then 0x00930D90). Catalog addition (coordinator, p31c).
// TU: Option S thin row. The comparator is defined in the Update translation unit (0x00931390's source), included below with no code of
//   its own (the nf251 0x00B2AB10 / Option S thin-row pattern).
#include "../src/compiled/00/93/CAIStateGroupMinionReactToCriminal_Update_00931390.cpp"