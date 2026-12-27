// NScript::CQ_NewOakValeIntroScript::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCQ_NewOakValeIntroScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DBEFA0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c676): slot 0 of vtable 0x012D7A28 (??_7CQ_NewOakValeIntroScript@NScript@@6B@, stored by 0x00DAAC00); calls ~CQ_NewOakValeIntroScript 0x00DBEFC0 then delete on bit 0.
// Callees: NScript::CQ_NewOakValeIntroScript::~CQ_NewOakValeIntroScript 0x00DBEFC0 (??1CQ_NewOakValeIntroScript@NScript@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table; the file of 0x00DAAC00 emits both and is included with no code of its own.
#include "../src/compiled/00/da/NScriptCQNewOakValeIntroScript_CQ_NewOakValeIntroScript_00daac00.cpp"
