// CTCCameraPointBuilding::IsLeafCriteriaMet() -- a building camera point applies when the observed thing stands in this point's building and the camera tools see the hero from the thing's focal point (entry/exit points never apply)
// Leaf: ?IsLeafCriteriaMet@CTCCameraPointBuilding@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075DAA0, length 229 bytes (+ int3 padding).
// Callees: CTCBase::PeekWorld() const @ 0x00686A80, CGameCameraManager::GetCameraManager(CCameraManager**) (virtual slot 10, +0x28;
// world +0x34), CTCCameraPointBuilding::GetOwnerBuilding @ 0x0075D940, NCameraModes::CBase::GetObservedThing() const @ 0x0084F1B0 (the
// camera manager's current mode, +0x98), CTCGraphicAppearance::GetCameraFocalPos(float) @ 0x004C12D0, CThing::GetPos
// @ 0x004C73D0, GetPBuildingThingOccupying(CThing*) @ 0x006989D0 (__fastcall), CTools::IsLineOfSight @ 0x00877C40 (the
// camera manager's tools at +0x78; 8 arguments).
// Layout = Ego_r.pdb CTCCameraPointBuilding: InMyBuilding +0x40, ExitPoint +0x41, StartPoint +0x42.
// Shape: nested tests sharing one false exit; the observed thing missing clears InMyBuilding; the hero position is copied into
// a local; the owner-building out pointer and the cleared line-of-sight hit-thing out are two locals that share one frame
// word. That sharing needs the same-TU GetOwnerBuilding body (0x0075D940: writes the out pointer only on success,
// the lookup itself behind an extern), which tells VC7.1 the owner's address does not escape; with only a declaration the
// hit-thing gets its own word, and one shared variable swaps the camera/owner words.
// Option S thin row: the function is defined in the unit owner 0x0075D940, included below; no code of its own.
#include "../src/compiled/00/75/CTCCameraPointBuilding_GetOwnerBuilding_0075d940.cpp"
