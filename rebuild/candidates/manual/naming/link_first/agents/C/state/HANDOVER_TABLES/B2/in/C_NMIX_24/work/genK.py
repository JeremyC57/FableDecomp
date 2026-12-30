# tests of the rows that joined in the cure
SHOP={'CTCShop::IsOpeningHours':"{ Did('o', (long)this); return g_open; }",'CTCShop::IsPermanentlyStocked':"{ Did('p', (long)this); return g_permanent; }",'CTCShop::SetStockState':"{ Did('s', (long)this, a0); }",'CTCShopKeeper::GetShopTC':"{ Did('k', (long)this); return (CTCShop*)g_shop; }"}
t('00927df0','runnable when open and the state is 1, closed and the state is 0, or the state is 2; a permanently stocked shop gets state 0 when open and 1 when closed instead; without a shop nothing',TC and '''
    static long self[8], brain[8], creature[0x40], shop[8], keeper[4]; self[1] = (long)brain; brain[6] = (long)creature; Component(creature, 0x90, keeper); g_shop = shop; long h = (long)shop, k = (long)keeper; CAIStateGroup_SetupWares* s = (CAIStateGroup_SetupWares*)self;
    #define RUN s->CAIStateGroup_SetupWares::IsRunnable()
    for (int state = 0; state < 4; ++state) for (int open = 0; open < 2; ++open) for (int stay = 0; stay < 2; ++stay) {
        shop[3] = state; g_open = open != 0; g_permanent = stay != 0; bool out = open && state == 1 || !open && state == 0 || state == 2;
        CHECK(RUN == (out && !stay)); WAS 'k', k); WAS 'o', h); if (!(open && state == 1)) WAS 'o', h); if (out) WAS 'p', h); if (out && stay) { WAS 'o', h); WAS 's', h, open ? 0 : 1); } END; CHECK(shop[3] == state);
    }
    g_shop = 0; CHECK(!RUN); WAS 'k', k); END;
''',SHOP,pre=TC+'static bool g_open, g_permanent; static void* g_shop;\n')
t('00927ea0','open: empty the shop, set it out, state 0; closed: empty it unless it is permanently stocked; the answer is always false',TC and '''
    static long self[8], brain[8], creature[0x40], shop[8], keeper[4]; self[1] = (long)brain; brain[6] = (long)creature; Component(creature, 0x90, keeper); g_shop = shop; long h = (long)shop, k = (long)keeper; CAIStateGroup_SetupWares* s = (CAIStateGroup_SetupWares*)self;
    #define RUN s->CAIStateGroup_SetupWares::InitCreaturePosition()
    g_open = true; CHECK(!RUN); WAS 'k', k); WAS 'o', h); WAS 'r', h); WAS 'd', h); WAS 's', h, 0); END;
    g_open = false; CHECK(!RUN); WAS 'k', k); WAS 'o', h); WAS 'p', h); WAS 'r', h); END; g_permanent = true; CHECK(!RUN); WAS 'k', k); WAS 'o', h); WAS 'p', h); END;
    g_shop = 0; CHECK(!RUN); WAS 'k', k); END; creature[8 + 0x90 / 32] = ~(1L << 0x90 % 32); CHECK(!RUN); END;
''',dict(SHOP,**{'CTCShop::RemoveStockItemsFromShop':"{ Did('r', (long)this); }",'CTCShop::StockDisplay':"{ Did('d', (long)this); }"}),pre=TC+'static bool g_open, g_permanent; static void* g_shop;\n')
t('00946730','for a creature with a village: whether the light of the candle is another than the one asked for; without a village false',TC and '''
    static long self[8], brain[8], creature[0x40], candle[0x40], member[4], light[0x20]; static void* table[20]; table[15] = (void*)Should; self[0] = (long)table; self[1] = (long)brain; brain[6] = (long)creature; Component(creature, 0x23, member); Component(candle, 0x27, light); long me = (long)self, m = (long)member;
    const CAIStateGroup_LightHomeCandle* s = (const CAIStateGroup_LightHomeCandle*)self; const CThing& c = *(const CThing*)candle; g_village = (void*)0x5150;
    for (int lit = 0; lit < 2; ++lit) for (int want = 0; want < 2; ++want) { memset(light, lit ? 0 : 0xff, sizeof light); ((bool*)light)[0x1c] = lit != 0; g_should = want != 0; CHECK(s->IsCandleInNeedOfChanging(c) == (lit != want)); WAS 'v', m); WAS 'l', me); END; }
    g_village = 0; CHECK(!s->IsCandleInNeedOfChanging(c)); WAS 'v', m); END; creature[9] = ~8L; CHECK(!s->IsCandleInNeedOfChanging(c)); CHECK(g_did == 1 && g_calls[0].A[0] != m); g_did = 0;
''',{'CTCVillageMember::GetPVillage':"{ Did('v', (long)this); return (CTCVillage*)g_village; }"},pre=TC+"static bool g_should; static void* g_village; static bool __fastcall Should(void* self, int) { Did('l', (long)self); return g_should; }\n")
t('00946c60','an object with property bit 8, or with bit 9 and a light, not in limbo, whose action point is free and not used: then what the state group says about it',TC and '''
    static long thing[0x40], points[4]; static void* table[60]; table[48] = (void*)Properties; long group = 0x700, it[2] = { 0, (long)thing }; Component(thing, 0x2d, points); thing[0] = (long)table; ((char*)thing)[0x10] = 5; long t = (long)thing, p = (long)points; ((unsigned char*)thing)[0x91] = 0xdf;
    const CIsCandleNeedingChanging& f = *(const CIsCandleNeedingChanging*)&group; const CIntelligentPointer<CThing>& c = *(const CIntelligentPointer<CThing>*)it; g_free = g_need = true; long present = thing[9];
    #define RUN f(c)
    g_properties = 0x100; CHECK(RUN); WAS 'P', t); WAS 'f', p); WAS 'u', p); WAS 'n', 0x700, t); END; g_need = false; CHECK(!RUN); CHECK(g_did == 4); g_did = 0; g_need = true;
    g_properties = ~0x100L; CHECK(!RUN); WAS 'P', t); WAS 'P', t); END; thing[9] = present | 0x80; CHECK(RUN); WAS 'P', t); WAS 'P', t); WAS 'f', p); WAS 'u', p); WAS 'n', 0x700, t); END; g_properties = ~0x300L; CHECK(!RUN); WAS 'P', t); WAS 'P', t); END; g_properties = 0x100;
    g_used = 1; CHECK(!RUN); WAS 'P', t); WAS 'f', p); WAS 'u', p); END; g_used = 0; g_free = false; CHECK(!RUN); WAS 'P', t); WAS 'f', p); END; g_free = true; thing[9] = ~0x2000L; CHECK(!RUN); WAS 'P', t); END; thing[9] = present;
    ((unsigned char*)thing)[0x91] = 0x20; CHECK(!RUN); WAS 'P', t); END; ((unsigned char*)thing)[0x91] = 0; ((char*)thing)[0x10] = 4; CHECK(!RUN); END; ((char*)thing)[0x10] = 6; CHECK(!RUN); END; ((char*)thing)[0x10] = 5; it[1] = 0; CHECK(!RUN); END;
''',dict(IPQ,**{'CTCUserActionPointBase::IsActionPointFree':"{ Did('f', (long)this); return g_free; }",'CTCUserActionPointBase::GetNumberOfActionPointsInUse':"{ Did('u', (long)this); return g_used; }",'CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging':"{ Did('n', (long)this, (long)&a0); return g_need; }"}),pre=TC+"static bool g_free, g_need; static long g_used, g_properties; static long __fastcall Properties(void* self, int) { Did('P', (long)self); return g_properties; }\n")
t('00946850','the whole way to a used candle, and every place at which the group gives up',TC and '''
    static long self[8], brain[8], creature[0x40], candle[0x40], points[4]; self[1] = (long)brain; brain[6] = (long)creature; self[6] = (long)candle; Component(candle, 0x2d, points); g_self = self; long me = (long)self, c = (long)candle, p = (long)points, who = (long)creature; CAIStateGroup_LightHomeCandle* s = (CAIStateGroup_LightHomeCandle*)self;
    #define RUN s->CAIStateGroup_LightHomeCandle::Update()
    // two rounds of walking and two of looking; the changes asked for come one by one
    g_need = -1; g_point = true; g_walk = g_look = 1; RUN; WAS 'u', p); WAS 'n', me, c); WAS 'g', p, who); for (int i = 0; i < 2; ++i) { WAS 'n', me, c); WAS 'm', me, 2, 123, 3); WAS 'M', 0x1101, 0, 0); } WAS 'n', me, c); WAS 'G', c);
    for (int k = 0; k < 2; ++k) { WAS 'n', me, c); WAS 'l', me, 2, 456, 0x11); } WAS 'n', me, c); WAS 'U', who, c, 0); WAS 'a', me, 1, 0); WAS '~'); WAS 'f', p, 77); WAS 'c', 0); WAS '=', 1, 1); WAS 'x'); WAS 't', me); END; CHECK(self[6] == 0);
    RUN; WAS 't', me); END; self[6] = c; g_used = 1; RUN; WAS 'u', p); WAS 't', me); END; g_used = 0; g_need = 0; RUN; WAS 'u', p); WAS 'n', me, c); WAS 't', me); END; g_need = -1; g_point = false; RUN; WAS 'u', p); WAS 'n', me, c); WAS 'g', p, who); WAS 't', me); END; g_point = true;
    // the need ends: before the walk, in its second round, after it, before the look, in its second round, after it (then the group is not ended)
    static const int asks[6] = { 1, 2, 3, 4, 5, 6 }; for (int j = 0; j < 6; ++j) { g_need = asks[j]; g_walk = g_look = 1; RUN; CHECK(g_calls[g_did - (j == 5 ? 1 : 2)].What == 'f' && g_calls[g_did - (j == 5 ? 1 : 2)].A[1] == 77 && (j == 5 || g_calls[g_did - 1].What == 't' && g_calls[g_did - 2 - 1].What == 'n')); int walks = 0, looks = 0; for (int i = 0; i < g_did; ++i) { walks += g_calls[i].What == 'm'; looks += g_calls[i].What == 'l'; } CHECK(walks == (j < 2 ? j : 2) && looks == (j < 3 ? 0 : j - 3 < 2 ? j - 3 : 2)); g_did = 0; }
    // the walk and the look fail; the candle goes away in each of them
    g_need = -1; g_walk = 0; g_end = 3; RUN; CHECK(g_did == 8 && g_calls[6].What == 'f' && g_calls[7].What == 't'); g_did = 0; g_end = 2; g_look = 0; g_lookend = 3; RUN; CHECK(g_calls[g_did - 1].What == 'f' && g_calls[g_did - 2].What == 'l'); g_did = 0; g_lookend = 2;
    for (int e = 0; e < 2; ++e) { g_walk = g_look = e; g_lose = 'm'; RUN; CHECK(g_calls[g_did - 1].What == 't' && g_calls[g_did - 2].What == 'f' && g_calls[g_did - 3].What == 'M'); g_did = 0; self[6] = c; g_walk = 0; g_look = e; g_lose = 'l'; RUN; CHECK(e ? g_calls[g_did - 1].What == 't' && g_calls[g_did - 2].What == 'f' && g_calls[g_did - 3].What == 'l' : g_calls[g_did - 1].What == 'f' && g_calls[g_did - 2].What == 'l'); g_did = 0; self[6] = c; }
''',{'CBaseIntelligentPointer::GetPItem':"{ return (CBaseObject*)((long*)this)[1]; }",'CBaseIntelligentPointer::~CBaseIntelligentPointer':"{ Did('x'); }",'CAIStateGroupBase::Terminate':"{ Did('t', (long)this); }",
'CIntelligentPointer::operator=':"{ Did('=', (void*)this == g_self + 5, a0.v[0] == 0x99); v[1] = a0.v[1]; return *this; }",'CIntelligentPointer::CIntelligentPointer':"{ Did('c', (long)a0); v[0] = 0x99; v[1] = (long)a0; }",
'CTCUserActionPointBase::SetActionPointAsFree':"{ Did('f', (long)this, a0); }",'CTCUserActionPointBase::GetNumberOfActionPointsInUse':"{ Did('u', (long)this); return g_used; }",'CTCUserActionPointBase::GetFreeActionPoint':"{ Did('g', (long)this, (long)&a0); float* f = (float*)&a1; f[0] = 1; f[1] = 2; f[2] = 3; a3 = 77; memset(&a2, 0x11, 0x18); return g_point; }",
'CCreatureAction_UseObject::~CCreatureAction_UseObject':"{ Did('~'); }",'CCreatureAction_UseObject::CCreatureAction_UseObject':"{ g_action = this; Did('U', (long)&a0, (long)&a1, a2); }",
'CAIStateGroupBase::AIAction_PerformActionAndWait':"{ Did('a', (long)this, (void*)&a0 == g_action, a1); return (EAIActionReturn)2; }",
'CAIStateGroupBase::AIAction_LookAtPos':"{ Did('l', (long)this, a0, (long)(a1.f[0] * 100 + a1.f[1] * 10 + a1.f[2]), a2); if (a3 != 0.0027777f) ++g_bad; if (g_lose == 'l') { g_lose = 0; g_self[6] = 0; } return (EAIActionReturn)(g_look-- > 0 ? 4 : g_lookend); }",
'CThing::GetPos':"{ Did('G', (long)this); static float at[3] = { 4, 5, 6 }; return *(C3DVector*)at; }",
'CAIStateGroupBase::AIAction_MoveToPos':"{ Did('m', (long)this, a0, (long)(a1.f[0] * 100 + a1.f[1] * 10 + a1.f[2]), a3); Did('M', a4 * 0x1000 + a5 * 0x100 + a7 * 1, (long)a6, *(long*)&a8); a2 = true; if (g_lose == 'm') { g_lose = 0; g_self[6] = 0; } return (EAIActionReturn)(g_walk-- > 0 ? 4 : g_end); }",
'CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging':"{ Did('n', (long)this, (long)&a0); return g_need < 0 || g_need-- > 0; }"},{'C3DVector':'float f[3];','CIntelligentPointer<class CThing>':'long v[2];','CCreatureAction_UseObject':'long v[60];'},pre=TC+'static long* g_self; static void* g_action; static int g_need, g_walk, g_look, g_lose, g_end = 2, g_lookend = 2; static long g_used; static bool g_point;\n')
T['009b4a20']='// Behaviour test of 0x009B4A20, run on the object of the row: numbers are appended one by one, the array grows when it is full and keeps what it holds; a number of the array itself can be appended\n#define ROW "009b4a20"\n'+PRE+'''template <class T> class CArray { public: void push_back(const T& value); T* First; T* Last; T* End; };
int main()
{
    CArray<unsigned short> list = { 0, 0, 0 }; unsigned short after = 0x1234;
    for (int i = 0; i < 40; ++i) { unsigned short x = (unsigned short)(1000 * i + 7); unsigned short* old = list.First; bool full = list.Last == list.End; (Dirty(), list).push_back(x); CHECK(list.Last - list.First == i + 1 && list.End >= list.Last && x == (unsigned short)(1000 * i + 7) && (full || list.First == old)); for (int k = 0; k <= i; ++k) CHECK(list.First[k] == (unsigned short)(1000 * k + 7)); }
    while (list.Last != list.End) list.push_back(after); int n = list.Last - list.First; list.push_back(list.First[3]); CHECK(list.Last - list.First == n + 1 && list.First[n] == 3007 && list.First[n - 1] == (n > 40 ? after : 39007 % 65536)); list.First[n + 1] = 0x55; list.push_back(65535); CHECK(list.First[n + 1] == 65535 && list.First[0] == 7);
    if (g_bad) { printf("009b4a20 FAIL\\n"); return 1; }
    printf("009b4a20_TEST PASS\\n");
    return 0;
}
'''
_a=open(__import__('glob').glob(B+'../tree/rebuild/tests/00/a8/*_00a868c0_test.cpp')[0]).read()
_f='return Calculate(f, p, i, level, plane, a, b);'; assert _a.count(_f)==1   # HEAD's test, and the stack is filled before the call
_m='struct List { unsigned short* first;'; assert _a.count(_m)==1 and _a.count('TestSplit(); TestCreate();')==1
_a=_a.replace(_m,'''// Faces whose corners lie anywhere, also exactly on the plane: every face goes into the list of each side that it touches, and the plane is the one of CalculateDividingPlane.
static unsigned long g_seed = 7; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)(g_seed >> 16 & 0x7fff) % n; }
static void TestSides()
{
    int both = 0, one = 0; for (int k = 0; k < 60; ++k) {
        g_points.clear(); g_faces.clear(); int n = 41 + Rnd(20), i; for (i = 0; i < n * 3; ++i) { C3DVector v; v.X = (float)(Rnd(9) - 4); v.Y = (float)(Rnd(7) - 3); v.Z = (float)(Rnd(5) - 2); g_points.push_back(v); }
        for (i = 0; i < n; ++i) { unsigned short corner[3]; for (int j = 0; j < 3; ++j) corner[j] = (unsigned short)Rnd(n * 3); C3DTriangle2 face; memcpy(&face, corner, 6); g_faces.push_back(face); }
        CArray<unsigned short> part, up, down; for (i = n; i--; ) part.push_back((unsigned short)i); CPlane plane, want = Probe::Plane(g_points, g_faces, part, k % 3); memset(&plane, 0x5A, sizeof plane); CHECK(Probe::Split(g_faces, g_points, part, k % 3, plane, up, down)); CHECK(!memcmp(&plane, &want, sizeof plane));
        float* f = (float*)&want; unsigned u = 0, d = 0; for (i = n; i--; ) { bool above = true, below = true; for (int j = 0; j < 3; ++j) { const C3DVector& p = g_points[g_faces[i].GetVertexIndex(j)]; float at = p.X * f[0] + p.Y * f[1] + p.Z * f[2] - f[3]; if (!(at > -0.0001f)) above = false; if (!(at < 0.0001f)) below = false; }
            if (above || !below) { CHECK(u < up.size() && up[u] == i); ++u; } if (!above) { CHECK(d < down.size() && down[d] == i); ++d; } if (!above && !below) ++both; else ++one; }
        CHECK(u == up.size() && d == down.size());
    }
    CHECK(both > 100 && one > 100);
}
'''+_m).replace('TestSplit(); TestCreate();','TestSplit(); TestSides(); TestCreate();')
T['00a868c0']=_a.replace(_f,'Dirty(); '+_f).replace('struct Probe :',"static void FillStack() { char room[0x1800]; memset(room, 0x5A, sizeof room); } static void (*Dirty)() = FillStack;   // so that a start value which is lost shows\nstruct Probe :",1)
