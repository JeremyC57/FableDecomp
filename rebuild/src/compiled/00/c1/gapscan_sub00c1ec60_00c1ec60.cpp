// Address-return member: returns the address of the static libpk CString at 0x0143BB3C, the empty string the dynamic initializer 0x01224B60
//   builds and the atexit thunk 0x0122AE00 destroys (descriptive name g_EmptyCString, registered by this unit; it was the address
//   placeholder g_CString_0143bb3c). The function is the shared slot of nine libpk vftables 0x012B3428..0x012B3578.
// __fastcall this=ecx. wfb1 (2026-12-01): the address is the object's symbol, not a typed-in number.
// Leaf: ?Get@T@@QAEHXZ
class CString;
extern CString g_EmptyCString;                            // 0x0143BB3C
struct T { int Get(); };
int T::Get() { return (int)&g_EmptyCString; }
