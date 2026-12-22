struct Sub; extern void __fastcall sub_00c49ff0(Sub* p);
// Leaf: ?CallMemberAndCount_00c49640@S@@QAEXXZ
// Name: CallMemberAndCount_00c49640 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (CallMemberAndCount) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token S is a pre-existing stand-in, kept because renaming it would move other symbols.
struct S { char pad[0x70]; int cnt; void CallMemberAndCount_00c49640(); };
void S::CallMemberAndCount_00c49640(){ sub_00c49ff0((Sub*)((char*)this+0x1c)); this->cnt++; }