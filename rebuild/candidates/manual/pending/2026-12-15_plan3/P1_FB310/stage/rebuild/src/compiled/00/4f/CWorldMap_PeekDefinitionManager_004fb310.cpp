// CWorldMap::PeekDefinitionManager() const -- the protected accessor: returns Component.PeekDefinitionManager() (CMainGameComponent, 0x00415FBC).
// Leaf: ?PeekDefinitionManager@CWorldMap@@IBEABVCGameDefinitionManager@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FB310, 8 bytes, thiscall: `mov ecx,[ecx+0Ch] ; jmp 0x00415FBC`.
// Identity: Ego_r.pdb / FableWin.pdb ?PeekDefinitionManager@CWorldMap@@IBEABVCGameDefinitionManager@@XZ; FableWin calls it at the three AddToRelevantBuilding sites of
//   CWorldMap::PopulateRegionWithVillagers, where retail expands it inline (0x00505791 / 0x005057C2 / 0x005057E5).
//   Was ?Run@T@@QAEXXZ (a stand-in forwarder on a padded struct).
// TU: the accessor is an inline member (engine/CWorldMap.h, FABLE_RETAIL_CWORLDMAP_PEEKDEFINITIONMANAGER_INLINE). VC7.1 emits its out-of-line
//   copy as a pick-any COMDAT in a TU that uses it: the landed row 0x00502E90 (CWorldMap_PopulateRegionWithVillagers_00502e90.cpp), included
//   below with no code of its own (the 0x00741370 / 0x008D4720 precedent; coordinator ruling 2026-12-18). Option S: one retail compiland.
// Pick-any: this TU also carries the parent's copies of ?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ (retail 0x00485033) and
//   ??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ (retail 0x0048550C), which differ from retail
//   (0x00502E90's existing debt; PK_DEBT / T3 line of kit P1_FB310: one fix in the parent clears both).
#include "../src/compiled/00/50/CWorldMap_PopulateRegionWithVillagers_00502e90.cpp"
