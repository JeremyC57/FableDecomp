// CPersistTraits<CThingComponentSet>::~CPersistTraits() -- ends the default set the traits hold: its entries go back with delete[], the pointer and the size byte become 0
// Leaf: ??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00676AD0, 26 bytes, thiscall; nothing in Fable.exe calls it, the Transfer functions expand it.
// Name: FableWin.pdb has it in thing_base_def.obj, the object of CThingBaseDef::Transfer 0x00676BE0. In Fable.exe it stands right before that function, between the other members
//   of these traits: TransferBinaryIn 0x00676A60, TransferBinaryOut 0x00676A80, the constructor 0x00676AC0 and the Transfer bodies 0x00676AF0..0x00676B90.
//   ~CThingComponentSet itself, with the same bytes, is 0x00450BA0.
// Callee: operator delete[] 0x00BFEB1C.
// Option S thin row: VC7.1 writes the function in the object of 0x00676BE0, included below; no code of its own.
#include "../src/compiled/00/67/CThingBaseDef_Transfer_00676be0.cpp"
