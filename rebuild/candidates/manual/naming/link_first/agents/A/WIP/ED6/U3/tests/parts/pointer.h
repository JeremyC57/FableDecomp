// CIntelligentPointer: +0 class table, +4 control block (item, count of pointers). The stand-ins below count like 0x00A01B10 .. 0x00A01C10 of Fable.exe.
struct Control { void* Item; int Count; }; struct Pointer { void** Table; Control* Block; };
static Control g_controls[8]; static Control* const DEAD = (Control*)0xDEAD0001;
static void* ItemOf(int k) { return k < 0 ? 0 : &g_controls[k]; }
static void Release(Pointer* p) { CHECK(p->Block != DEAD); if (p->Block && p->Block != DEAD) { CHECK(p->Block->Count > 0); --p->Block->Count; } }
extern "C" void* __fastcall PointerCtor(Pointer* p) { p->Block = 0; return p; }
extern "C" void* __fastcall PointerGet(const Pointer* p) { CHECK(p->Block != DEAD); return p->Block && p->Block != DEAD ? p->Block->Item : 0; }
extern "C" void __fastcall PointerSet(Pointer* p, void*, void* item) { Release(p); p->Block = 0; for (int k = 0; item && k < 8; ++k) if (g_controls[k].Item == item) p->Block = &g_controls[k]; CHECK(!item || p->Block); if (p->Block) ++p->Block->Count; }
extern "C" void __fastcall PointerDtor(Pointer* p) { Release(p); p->Block = DEAD; }
//A 00a01b10 PointerCtor 4
//A 00a01b50 PointerGet 4
//A 00a01b90 PointerSet 12
//A 00a01c10 PointerDtor 4
static void Fresh() { for (int k = 0; k < 8; ++k) { g_controls[k].Item = &g_controls[k]; g_controls[k].Count = 0; } }
static void* g_plain_table[4]; extern "C" void __fastcall PlainDelete(Pointer* p, void*, int flags) { CHECK(!(flags & 1)); PointerDtor(p); }
static void Make(Pointer* p, int k) { g_plain_table[0] = (void*)PlainDelete; p->Table = g_plain_table; p->Block = (Control*)ItemOf(k); if (p->Block) ++p->Block->Count; }
typedef void (__fastcall *Delete)(Pointer*, void*, int);
static void Destroy(Pointer* p) { ((Delete)p->Table[0])(p, 0, 0); }        // through the class table that the function under test has set
static bool Holds(const Pointer* p, int k) { return p->Block == (Control*)ItemOf(k); }
