// Address-return member: returns the address of the static libpk CString at 0x0143BB3C, the empty string the dynamic initializer 0x01224B60
//   builds and the atexit thunk 0x0122AE00 destroys (descriptive name g_EmptyCString, registered by this unit; it was the address
//   placeholder g_CString_0143bb3c). The function is the shared slot of nine libpk vftables 0x012B3428..0x012B3578.
// __fastcall this=ecx. wfb1 (2026-12-01): the address is the object's symbol, not a typed-in number.
// Leaf: ?ReturnConstant_00c1ec60@T@@QAEHXZ
// Name: ReturnConstant_00c1ec60 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReturnConstant) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token T is a pre-existing stand-in, kept because renaming it would move other symbols.
class CString;
extern CString g_EmptyCString;                            // 0x0143BB3C
struct T { int ReturnConstant_00c1ec60(); };
int T::ReturnConstant_00c1ec60() { return (int)&g_EmptyCString; }
