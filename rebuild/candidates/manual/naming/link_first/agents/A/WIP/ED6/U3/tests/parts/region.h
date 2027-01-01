// CRegion: 0x58 bytes, two lists of maps at +0 and +0xC, a tree at +0x38 (three owners here), a number in between at +0x28
struct Region { Vec Maps, Seen; char Names[0x10]; int Number; char More[0xC]; Vec Exits; char Rest[0x14]; };
static int g_ends; static Region* g_raw;
static void Make(Region* r, int value) { memset(r, 0x5B, sizeof *r); Fill(&r->Maps, value); Fill(&r->Seen, value ? value + 4 : 0); Fill(&r->Exits, value ? value + 8 : 0); r->Number = value; }
static bool Is(const Region* r, int value) { return r->Number == value && ValueOf(&r->Maps) == value && ValueOf(&r->Seen) == (value ? value + 4 : 0) && ValueOf(&r->Exits) == (value ? value + 8 : 0); }
extern "C" void* __fastcall RegionCopy(Region* r, void*, const Region* x) { Make(r, x->Number); return r; }
extern "C" void* __fastcall RegionSet(Region* r, void*, const Region* x) { OwnerSet(&r->Maps, 0, &x->Maps); OwnerSet(&r->Seen, 0, &x->Seen); OwnerSet(&r->Exits, 0, &x->Exits); r->Number = x->Number; return r; }
extern "C" void __fastcall RegionEnd(Region* r) { OwnerEnd(&r->Maps); OwnerEnd(&r->Seen); OwnerEnd(&r->Exits); ++g_ends; }
//A 00519b80 RegionSet 12
//A 0051a900 RegionCopy 12
//A 0051a110 RegionEnd 4
static void Change(Region* r) { Vec* v[3] = { &r->Maps, &r->Seen, &r->Exits }; for (int i = 0; i < 3; ++i) if (v[i]->First && v[i]->First != LOST) memset(v[i]->First, 0x22, v[i]->Last - v[i]->First); }
