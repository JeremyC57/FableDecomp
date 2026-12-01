// Address-return member: returns the address of the static libpk CString at 0x0143BB3C (the object the dynamic initializer 0x01224B60
// defines as g_CString_0143bb3c and the atexit thunk 0x0122AE00 destroys; the spelling those rows and the table use, descriptive).
// __fastcall this=ecx. wfb1 (2026-12-01): the address is the object's symbol, not a typed-in number.
// Leaf: ?Get@T@@QAEHXZ
class CString;
extern CString g_CString_0143bb3c;                       // 0x0143BB3C
struct T { int Get(); };
int T::Get() { return (int)&g_CString_0143bb3c; }
