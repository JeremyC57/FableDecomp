// Leaf: ?SetOverridden@CTCLight@@QAEX_N@Z
// CTCLight::SetOverridden(bool overridden) -- on a change: drop the shared light info when leaving the overridden state, record the flag, and give an overridden light a fresh private CLightInfo
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00640DF0, length 99 bytes (`ret 4`).
// Callees: operator delete @ 0x00BFE9BC (the counted pointer's info block, after its __fastcall DeleteFunc on the data),
// operator new @ 0x00BFEA1A (0x18-byte CLightInfo), CCountedPointer<CTCLight::CLightInfo>::Reset(T*) @ 0x00641EB0
// (manifest label "CCountedPointer<CIPhysicsFacesSegmentBase const>::Reset" is a byte-twin).
// Layout (retail = PDB CTCLight, landed ~CTCLight 0x00640F80): PLightInfo +0x10 (Data, Info), PLightDef +0x18, Active +0x1C,
// Overridden +0x1D.
// Shape: the release is CCountedPointer::ReleaseData of engine/CCountedPointer.h, expanded (re-reads Info after the decrement, then zeroes
// Info and Data in that order); `new CLightInfo` has no ctor so the raw pointer goes straight to Reset.
// TU: tc_light.obj holds this function and CTCLight::SetLightDef 0x00640E60, which expands it. This row is an Option S thin row of the unit 0x00640E60,
//   which defines the function as an ordinary member before its user. Included below with no code of its own.
#include "../src/compiled/00/64/CTCLight_SetLightDef_00640e60.cpp"
