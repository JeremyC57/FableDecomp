// CTCUnholyPower::PerCreatureInfo & std::map<CThingCreatureBase *, CTCUnholyPower::PerCreatureInfo, std::less<CThingCreatureBase *>, std::allocator<std::pair<CThingCreatureBase *c... -- STLport map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo>::operator[]: lower_bound the creature, insert a default per-creature record when absent, return the record
//   Was the stand-in label: UnholyPowerCreatureMap::operator[](CThingCreatureBase* const& key) -- STLport map<CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo>::operator[]: lower_bound the cr...
// Leaf: ??A?$map@PAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@U?$less@PAVCThingCreatureBase@@@std@@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@5@@std@@QAEAAUPerCreatureInfo@CTCUnholyPower@@ABQAVCThingCreatureBase@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00798330, 211 bytes (+ int3 padding to 224), __fastcall `ret 4`. Byte
//   twin of 0x007934F0 (the other spell's TU).
// Identity: Ego_r.pdb names `CTCUnholyPower::PerCreatureInfo` and the map<CThingCreatureBase*, PerCreatureInfo> member
//   LastFrameCreaturesHit (the CTCDivineWrath twin's donor ??A is 0x0079DE20); eight callers in CTCUnholyPower's TU. The catalog's "IcicleAssault_FindInsertionPoint" is descriptive.
// Callees: CBaseIntelligentPointer() 0x00A01B10 (x2), CTCUnholyPower::PerCreatureInfo copy constructor 0x00793A80
//   (out of line; catalogued as "SIcicleRecord_0078e4a0" for the DivineWrath one), STLport `_Rb_tree::insert_unique(
//   iterator, const value_type&)` 0x00797F40 (iterator by value, returned through a hidden pointer), ~CBaseIntelligentPointer
//   0x00A01C10 (x4).
// Layout: node: color +0, parent +4, left +8, right +0xc, key +0x10, PerCreatureInfo +0x14 (Ego_r.pdb: ActualCreature
//   CIntelligentPointer<CThingCreatureBase> +0, FramesToGetHit +8, Effect CIntelligentPointer<CThing> +0xc, DefaultChannel
//   CEnginePrimitiveThemeChannelDesc +0x14 -- its constructor zeroes the first three bytes).
// TU: VC7.1 emits ??A?$map@PAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@U?$less@PAVCThingCreatureBase@@@std@@V?$allocator@U?$pair@QAVCThingCreatureBase@@UPerCreatureInfo@CTCUnholyPower@@@std@@@5@@std@@QAEAAUPerCreatureInfo@CTCUnholyPower@@ABQAVCThingCreatureBase@@@Z as a pick-any COMDAT in the landed row 0x00795300 (CTCUnholyPower_FrameUpdate_00795300.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/79/CTCUnholyPower_FrameUpdate_00795300.cpp"
