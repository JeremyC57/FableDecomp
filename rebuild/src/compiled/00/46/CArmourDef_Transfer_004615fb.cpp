// CArmourDef::Transfer(CPersistContext& context) -- persist the armour definition: the augmentation / damage-type response and armour-threshold maps, the three all-hits flags and the damage / block materials
// Leaf: ?Transfer@CArmourDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004615FB, 101 bytes, thiscall, `ret 4` (unaligned entry, def module).
// Identity (proven): slot 18 of the CArmourDef vtable 0x01234AEC (rebuild/manifest/rtti-vtables.tsv; slot 19 is the Copy
//   thunk 0x0046133F of the landed CArmourDef::operator= 0x00461344, slot 0 the landed ??_G 0x004585A1); Ego_r.pdb and
//   FableWin.pdb ?Transfer@CArmourDef@@UAEXAAVCPersistContext@@@Z. The transferred members are Ego_r.pdb's CArmourDef fields at
//   their retail offsets (CParentDefClassBase 0x39 packed, maps 0xC in STLport): AugmentationResponse +0x3c,
//   DamageTypeResponse +0x48, ArmourThresholds +0x54, AllHitsKnockdown/AllHitsNegated/AllHitsCauseRecoil +0x60..+0x62,
//   DamageMaterial +0x64, BlockMaterial +0x68 (the landed operator= 0x00461344 copies the same offsets).
// Callees: CPersistContext::TransferMap 0x00461660 (map<EObjectAugmentationType,float>: CheckCRC, then
//   GFSerialiseMapBinaryOut / landed GFSerialiseMapBinaryIn 0x004616D6) and 0x00461894 (map<EDamageAttribute,float>, x2;
//   its In half is the landed 0x0046190A); CPersistContext::Transfer<bool>(bool&) 0x0043314A (x3), Transfer<long>(long&)
//   0x00431102 (x2). The one-argument TransferMap spelling is descriptive: the PDBs only hold the named
//   TransferMap<V,K>(const char*, map&[, const V&]) forms (as for the landed one-argument Transfer<T>(T&) rows).
// Body: engine/CArmourDef.h (FABLE_RETAIL_CARMOURDEF_TRANSFER_BODY).
// The function stands in the unit of CArmourDef's constructor 0x00458573, which is included here (class table, slot 18, Transfer, TransferMap, GFSerialiseMapBinaryOut).
#include "../src/compiled/00/45/CArmourDef_CArmourDef_00458573.cpp"
