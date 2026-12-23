// CThingCompare_BestForTargeting2::GetThingCompareMultiplier(CThing* thing) const -- targeting weight of a thing: 0 when dead, 0.1 when its TC 9 component flags it (bit 2 of +0xc), the enemy preference factor for enemies of the hero, else 1
// Leaf: ?GetThingCompareMultiplier@CThingCompare_BestForTargeting2@@ABEMPBVCThing@@@Z
// NF167 (2026-11-20, q4949 / q4988): callee 0x0076D2F0 respelt from the free stand-in AreThingsEnemies(CThing*, CThing*) to the PDB static
//   ?AreThingsEnemies@CTCEnemy@@SI_NABVCThing@@0@Z (Ego_r 0x0077B430 / FableWin 0x02606310) through the shared engine/CTCEnemy.h (the call
//   dereferences both thing pointers; same fastcall registers).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F9E70, 129 bytes (`ret 4`, float in st0).
// Callees: CInterfaceMap::LowerBound @ 0x004365B0, AreThingsEnemies(CThing*, CThing*) @ 0x0076D2F0 (`__fastcall`).
// Float pool: 0x0122DEDC = 0.0, 0x0122EE58 = 0.1, 0x0122DED8 = 1.0.
// Layout: CThingCompare_BestForTargeting2 (Ego_r.pdb 52 bytes): Hero +0x00, VectorCompare +0x04,
//   EnemyPreferenceFactor +0x30; retail CThing: interface bitset +0x20 (TC 9 = word +0x20 bit 9), CVectorMap +0x44,
//   Dead +0x91 bit 0; the TC 9 component's flag word at +0xc (bit 2 tested; component class not identified).
// Shape: IS_THING_ALIVE inline; the TC 9 lookup is the out-parameter GetInterface(&tc, 9) (the component re-uses eax;
//   a GetTC return value takes ecx); the hero read once.
#include "../src/compiled/00/80/CThingCompareBestForTargeting2_operator_008098b0.cpp"
