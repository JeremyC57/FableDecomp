// CCreatureDef::~CCreatureDef() -- frees the radius-weight map, the DialogueVoices vector, the PhonemeAnim map and the two vectors of longs, releases the four counted pointers, then runs the destructors of the bases
// Thin row of 0x006765A0: the constructor's unit, which stores the class table.
// Leaf: ??1CCreatureDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006768F0, 352 bytes, thiscall, ends in `jmp` to CResource::~CResource 0x009FC550. Called by the deleting
//   destructor 0x006768D0. Class tables: CCreatureDef 0x0125B43C, CDefPointeeBase 0x01230BA0 (the store of the expanded base destructor).
// Callees: _Rb_tree::_M_erase for map<EHeroTrainableStatType, float> 0x004506ED and map<CCharString, long> 0x0043020A, free 0x00BFEA14,
//   operator delete 0x00BFE9BC (the CCPPointerInfo blocks), CCPPointerInfo::DeleteFunc (__fastcall, through the pointer).
#include "../src/compiled/00/67/CCreatureDef_CCreatureDef_006765a0.cpp"
