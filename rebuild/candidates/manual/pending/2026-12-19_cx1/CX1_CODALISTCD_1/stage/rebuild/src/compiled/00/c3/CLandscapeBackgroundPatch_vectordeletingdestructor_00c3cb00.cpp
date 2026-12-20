// CCodaObjectList::`scalar deleting destructor'(unsigned int) -- slot 0 of the GameCODA object-list vftable 0x012B586C: destroy the list
//   (out-of-line ~CCodaObjectList 0x00C3CAA0), then free it through CodaFree when bit 0 of the flags is set
// Leaf: ??_GCCodaObjectList@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CB00, 30 bytes (+ int3 padding), thiscall `ret 4`.
// Name: the compiler-generated deleting destructor of CCodaObjectList. GameCODA SDK 2.10 CODAApi.lib ObjectList.obj carries
//   ??_GCCodaObjectList@@UAEPAXI@Z as a pick-any (Any) COMDAT next to the strong ~CCodaObjectList; Fable's copy calls the
//   destructor out of line. Was ?VecDel@T@@QAEPAXI@Z (a group-1 collision spelling shared by many rows).
// Option S include row (CX1_CODALISTCD_1): no code of its own. The destructor's unit 0x00C3CAA0 emits the vftable and this
//   pick-any copy; the copy there equals retail (30 bytes, 0 non-relocation differences: call ??1CCodaObjectList@@UAE@XZ, _CodaFree).
#include "../src/compiled/00/c3/CNodePool_CNodePool_00c3caa0.cpp"
