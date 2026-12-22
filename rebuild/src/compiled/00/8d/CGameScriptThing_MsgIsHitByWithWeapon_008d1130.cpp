// CGameScriptThing::MsgIsHitByWithWeapon(const CCharString& attackerScriptName, const CCharString& weaponDefName) const -- whether the live thing got a hit event (TC 0x42) since the running quest script's last frame from a thing with that script name, with the named weapon (by global def index) or, for "NO_WEAPON", with no weapon
// Leaf: ?MsgIsHitByWithWeapon@CGameScriptThing@@UBE_NABVCCharString@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D1130, 499 bytes, `ret 8`.
// Name: Ego_r.pdb 0x009081A0 + FableWin.pdb 0x02B012D0.
// TU: Option S, one retail compiland (game_script_thing.obj in both PDBs) with its two callees GetEvent 0x008D48F0 / 0x008D49B0. The body is in the
//   0x008D48F0 file; this row adds no code. Was a model of its own (thing, component map, strings, quest manager, filters) with strong same-TU
//   stand-ins `CTCEntityEventsNative::GetEvent` for the two callees.
#include "../src/compiled/00/8d/CTCEntityEvents_GetEvent_008d48f0.cpp"
