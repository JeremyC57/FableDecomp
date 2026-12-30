P2='CIntelligentPointer<class CThingObject>'
IPV={P2:'long v[2]; CIntelligentPointer() { } CIntelligentPointer(const CIntelligentPointer& o) { v[0] = o.v[0]; v[1] = o.v[1]; }'}
# a component of a thing: bit KEY of the words at +0x20, and the pair (KEY, component) in the sorted list at +0x44 .. +0x48
TC='''static void Component(long* thing, int key, void* component) { static long pairs[8][6]; static int n; long* p = pairs[n++ & 7]; p[0] = key - 1; p[1] = 0x661; p[2] = key; p[3] = (long)component; p[4] = key + 1; p[5] = 0x662; thing[8 + key / 32] |= 1L << key % 32; thing[0x11] = (long)p; thing[0x12] = (long)(p + 6); }
'''
t('007b9f60','the jug of the slot, an empty pointer for a slot the bar does not have','''
    long jugs[4] = { 0, 0x111, 0, 0x222 }; long bar[6] = { 0, 0, 0, (long)jugs, (long)(jugs + 4), 0 }; typedef CIntelligentPointer<CThingObject> P; CTCTavernBar* b = (CTCTavernBar*)bar;
    long table; { P got = b->GetJug(1); WAS 'b', (long)&got); WAS 'g', (long)(jugs + 2)); WAS 's', (long)&got, 0x222); END; CHECK(got.v[1] == 0x222); table = got.v[0]; CHECK(table != g_base); }
    { P got = b->GetJug(0); WAS 'b', (long)&got); WAS 'g', (long)jugs); WAS 's', (long)&got, 0x111); END; CHECK(got.v[0] == table); }
    { P got = b->GetJug(2); WAS 'b', (long)&got); WAS 's', (long)&got, 0); END; CHECK(got.v[0] == table); }
    { P got = b->GetJug(-1); WAS 'b', (long)&got); WAS 's', (long)&got, 0); END; CHECK(got.v[0] == table); }
''',IP,IPV,pre=PB)
t('0088b870','the first group that can run and stands above the priority; behind the first group that does not, nobody is asked','''
    unsigned char g[3][0x14]; memset(g, 0, sizeof g); g[0][0x11] = 200; g[1][0x11] = 9; g[2][0x11] = 7; long map[6] = { 0, (long)g[0], 0, (long)g[1], 0, (long)g[2] }, brain[12]; memset(brain, 0, sizeof brain); brain[10] = (long)map; brain[11] = (long)(map + 6); CAIBrain* b = (CAIBrain*)brain;
    CHECK(b->FindNextStateGroupToUse(5) == 0); WAS 'r', (long)g[0]); WAS 'r', (long)g[1]); WAS 'r', (long)g[2]); END;
    CHECK(b->FindNextStateGroupToUse(7) == 0); WAS 'r', (long)g[0]); WAS 'r', (long)g[1]); END;
    g[1][0] = 1; CHECK(b->FindNextStateGroupToUse(5) == (CAIStateGroupBase*)g[1]); WAS 'r', (long)g[0]); WAS 'r', (long)g[1]); END;
    g[2][0] = 1; g[1][0] = 0; CHECK(b->FindNextStateGroupToUse(6) == (CAIStateGroupBase*)g[2]); g_did = 0; CHECK(b->FindNextStateGroupToUse(200) == 0); END; CHECK(b->FindNextStateGroupToUse(199) == 0); WAS 'r', (long)g[0]); END;
    brain[11] = (long)map; CHECK(b->FindNextStateGroupToUse(-1) == 0); END;
''',{'CAIStateGroupBase::IsRunnableMain':"{ Did('r', (long)this); return *(char*)this != 0; }"})
t('0088b910','the last zone that begins nearer than the distance','''
    long zones[9] = { 10, 0, 0, 20, 0, 0, 15, 0, 0 }, brain[0x28]; memset(brain, 0, sizeof brain); brain[0x25] = (long)zones; brain[0x26] = (long)(zones + 9); const CAIBrain* b = (const CAIBrain*)brain;
    CHECK((void*)b->GetUpdateZone(100) == zones + 6); CHECK((void*)b->GetUpdateZone(15) == zones); CHECK((void*)b->GetUpdateZone(16) == zones + 6); CHECK((void*)b->GetUpdateZone(10) == 0); CHECK((void*)b->GetUpdateZone(11) == zones);
    brain[0x26] = (long)(zones + 6); CHECK((void*)b->GetUpdateZone(21) == zones + 3 && (void*)b->GetUpdateZone(20) == zones); brain[0x26] = (long)(zones + 3); CHECK((void*)b->GetUpdateZone(11) == zones); brain[0x26] = (long)zones; CHECK((void*)b->GetUpdateZone(100) == 0);
''')
t('008fcf50','the flag at +0x10 and nothing else','''
    unsigned char g[0x20]; memset(g, 0x77, sizeof g); ((CAIStateGroupBase*)g)->ClearTerminateFlag(); for (int i = 0; i < 0x20; ++i) CHECK(g[i] == (i == 0x10 ? 0 : 0x77));
''')
t('00773c00','a new state is kept, the living shop keeper hears of it, and the map markers are made again; the same state does nothing',TC and '''
    static long keeper[0x40]; long shop[8]; memset(shop, 0, sizeof shop); shop[3] = 1; shop[5] = (long)keeper; Component(keeper, 0x90, (void*)0x5150); *(long*)&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = 0x60; CTCShop* s = (CTCShop*)shop; typedef CTCShop::ESTOCK_STATE E;
    s->SetStockState((E)1); END; CHECK(shop[3] == 1);
    s->SetStockState((E)2); WAS 'r', 0x5150, 1); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 2); s->SetStockState((E)1); WAS 'r', 0x5150, 0); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 1); s->SetStockState((E)0); WAS 'r', 0x5150, 1); WAS 'u', 0x60, 0); END;
    ((char*)keeper)[0x91] = 1; s->SetStockState((E)2); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 2); ((char*)keeper)[0x91] = 2; keeper[0xc] = 0; s->SetStockState((E)1); WAS 'u', 0x60, 0); END; shop[5] = 0; s->SetStockState((E)2); WAS 'u', 0x60, 0); END; CHECK(shop[3] == 2);
''',dict(IPQ,**{'CTCShopKeeper::RepressOpinions':"{ Did('r', (long)this, a0); }",'CPlayerGui::UpdateMiniMapMarkers':"{ Did('u', (long)this, a0); }"}),{'CCountedPointer<class CPlayerGui>':'void* p[2];'},pre=TC)
t('006f9640','an extra event of the animation, looked up by the number of its name','''
    static long map[2][3]; long ev0[4] = { 3, 0, 7, 0 }, ev1[2] = { 9, 0 }; map[0][0] = 5; map[0][1] = (long)ev0; map[0][2] = 2; map[1][0] = 8; map[1][1] = (long)ev1; map[1][2] = 1;
    long man[0x10]; memset(man, 0, sizeof man); man[0xb] = (long)map; man[0xc] = (long)(map + 2); const NAnimationEvents::CManager* c = (const NAnimationEvents::CManager*)man; const CCharString& name = *(const CCharString*)0x70;
    g_found = true; g_index = 7; CHECK(c->AnimHasExtraEvent(5, name)); WAS 'f', (long)(man + 2), 0x70, -1); END; g_index = 3; CHECK(c->AnimHasExtraEvent(5, name)); g_index = 9; CHECK(!c->AnimHasExtraEvent(5, name)); CHECK(c->AnimHasExtraEvent(8, name)); g_did = 0;
    g_index = 3; g_found = false; CHECK(!c->AnimHasExtraEvent(5, name)); WAS 'f', (long)(man + 2), 0x70, -1); END; g_found = true; CHECK(!c->AnimHasExtraEvent(6, name)); CHECK(!c->AnimHasExtraEvent(9, name)); CHECK(!c->AnimHasExtraEvent(0, name)); END;
''',{'CSymbolMap::FindSymbol':"{ Did('f', (long)this, (long)&a0, a1); if (g_found) a1 = g_index; return g_found; }"},CS,pre='static bool g_found; static long g_index;\n')
t('0065f056','the nearest building with one of the properties; the handle of the definition is given back','''
    static long def[0x12]; float house[5]; long* h = (long*)house; h[1] = (long)def; house[2] = 4; house[3] = 6; house[4] = 5; long thing[2] = { 0, (long)house }; def[0] = (long)g_deftable; def[1] = 1; def[0xf] = 6;
    float f[6] = { 0, 1, 2, 3, 0, 0 }; long* w = (long*)f; w[0] = 4; CNearestBuildingWithProperty* n = (CNearestBuildingWithProperty*)f; const CIntelligentPointer<CThingBuilding>& p = *(const CIntelligentPointer<CThingBuilding>*)thing;
    (*n)(p); CHECK(w[4] == (long)house && f[5] == 29.0f && def[1] == 1); w[4] = 0x99; f[5] = 29.0f; (*n)(p); CHECK(w[4] == 0x99 && f[5] == 29.0f); f[5] = 29.5f; (*n)(p); CHECK(w[4] == (long)house && f[5] == 29.0f);
    w[4] = 0; w[0] = 9; (*n)(p); CHECK(w[4] == 0 && def[1] == 1); w[0] = 2; h[1] = 0; (*n)(p); CHECK(w[4] == 0); h[1] = (long)def; def[1] = 0; g_did = 0; (*n)(p); CHECK(w[4] == (long)house && g_calls[g_did - 1].What == 'D' && g_calls[g_did - 1].A[0] == (long)def && f[1] == 1 && f[2] == 2 && f[3] == 3);
''',dict(IPQ,**PK,**{'CThing::GetPos':'{ return *(C3DVector*)((char*)this + 8); }'}),DP,pre=DEFP)
STP='CCountedPointer<class C3DAnimationStats const>'
ST={STP:'void* Object; long* Info; CCountedPointer(void* o, long* i) : Object(o), Info(i) { } CCountedPointer(const CCountedPointer& o) : Object(o.Object), Info(o.Info) { }'}
STB={'CMeshDataBank::PeekAnimation':"{ Did('a', (long)this, a0); return (C3DAnimationInfo*)0x80; }",'C3DAnimationInfo::GetAnimationStats':"{ Did('s', (long)this); if (g_info) ++g_info[0]; return CCountedPointer<C3DAnimationStats const>(g_stats, g_info); }",'operator delete':"{ Did('d', (long)a0); }"}
STV='''static float g_stats[4]; static long* g_info; static void __fastcall DeleteStats(void* data, int) { Did('D', (long)data); }
'''
t('006f9130','the time of the event as a part of the length of the animation; 0 for an animation without length','''
    long man[2] = { 0, 0x70 }, info[3] = { 1, (long)DeleteStats, 0x1234 }; const NAnimationEvents::CManager* c = (const NAnimationEvents::CManager*)man; const CCharString& name = *(const CCharString*)0x60; g_info = info; g_stats[3] = 8; g_time = 2;
    CHECK(c->GetEmbeddedEventTime(5, name) == 0.25f); WAS 'a', 0x70, 5); WAS 's', 0x80); WAS 'e', (long)g_stats, 0x60); END; CHECK(info[0] == 1); g_stats[3] = 0.5f; CHECK(c->GetEmbeddedEventTime(5, name) == 0); CHECK(info[0] == 1); g_did = 0;
    info[0] = 0; CHECK(c->GetEmbeddedEventTime(6, name) == 0); WAS 'a', 0x70, 6); WAS 's', 0x80); WAS 'D', 0x1234); WAS 'd', (long)info); END; g_stats[3] = 0.75f; info[0] = 0; g_time = 3; CHECK(c->GetEmbeddedEventTime(6, name) == 4); WAS 'a', 0x70, 6); WAS 's', 0x80); WAS 'e', (long)g_stats, 0x60); WAS 'D', 0x1234); WAS 'd', (long)info); END;
    g_info = 0; CHECK(c->GetEmbeddedEventTime(6, name) == 4); g_stats[3] = 0; CHECK(c->GetEmbeddedEventTime(6, name) == 0);
''',dict(STB,**{'C3DAnimationStats::GetEventTime':"{ Did('e', (long)this, (long)&a0); return g_time; }",'DELTA_NOTIONAL_ZERO':' = 0.5f'}),dict(ST,**CS),pre=STV+'static float g_time; extern const float DELTA_NOTIONAL_ZERO;\n')
t('006f9790','the embedded event when they are used and there is one, else the extra one, times the length of the animation','''
    long man[0x10], info[3] = { 1, (long)DeleteStats, 0x1234 }; memset(man, 0, sizeof man); man[1] = 0x70; const NAnimationEvents::CManager* c = (const NAnimationEvents::CManager*)man; const CCharString& name = *(const CCharString*)0x60; long m = (long)man; g_info = info; g_stats[3] = 8;
    CHECK(c->GetEventTimeInSeconds(5, name) == 4); WAS 'a', 0x70, 5); WAS 's', 0x80); WAS 'y', m, 5, 0x60); END; CHECK(info[0] == 1); ((char*)man)[0x3d] = 1; CHECK(c->GetEventTimeInSeconds(5, name) == 4); WAS 'a', 0x70, 5); WAS 's', 0x80); WAS 'h', m, 5, 0x60); WAS 'y', m, 5, 0x60); END;
    g_has = true; info[0] = 0; CHECK(c->GetEventTimeInSeconds(5, name) == 2); WAS 'a', 0x70, 5); WAS 's', 0x80); WAS 'h', m, 5, 0x60); WAS 'x', m, 5, 0x60); WAS 'D', 0x1234); WAS 'd', (long)info); END; g_info = 0; CHECK(c->GetEventTimeInSeconds(5, name) == 2);
''',dict(STB,**{'NAnimationEvents::CManager::AnimHasEmbeddedEvent':"{ Did('h', (long)this, a0, (long)&a1); return g_has; }",'NAnimationEvents::CManager::GetEmbeddedEventTime':"{ Did('x', (long)this, a0, (long)&a1); return 0.25f; }",'NAnimationEvents::CManager::GetExtraEventTime':"{ Did('y', (long)this, a0, (long)&a1); return 0.5f; }"}),dict(ST,**CS),pre=STV+'static bool g_has;\n')
t('007f50b0','the base first, then the living spaces of the buildings of the village are added up',TC and DEFP and '''
    static long thing[0x40], village[0x20], defs[2][0x12]; long a[2] = { 0, (long)defs[0] }, b[2] = { 0, 0 }, e[2] = { 0, (long)defs[1] }; long head[4], n[3][4]; Component(thing, 0x22, village); thing[8 + 1] &= 0x7fffffff; village[10] = (long)head;
    head[0] = (long)n[0]; n[0][0] = (long)n[1]; n[1][0] = (long)n[2]; n[2][0] = (long)head; n[0][3] = (long)a; n[1][3] = (long)b; n[2][3] = (long)e; defs[0][0] = defs[1][0] = (long)g_deftable; defs[0][1] = 1; defs[1][1] = 0; defs[0][0x11] = 3; defs[1][0x11] = 5;
    long self[8]; memset(self, 0, sizeof self); self[1] = (long)thing; self[5] = 77; self[6] = 88; CTCSoundAtmosphereVillage* s = (CTCSoundAtmosphereVillage*)self;
    s->CTCSoundAtmosphereVillage::OnInitialActivate(); WAS 'o', (long)self, 77); WAS 'p', (long)a); WAS 'p', (long)b); WAS 'p', (long)e); WAS 'D', (long)defs[1]); END; CHECK(self[5] == 8 && self[6] == 88 && defs[0][1] == 1);
    head[0] = (long)head; s->CTCSoundAtmosphereVillage::OnInitialActivate(); WAS 'o', (long)self, 8); END; CHECK(self[5] == 0);
''',dict(IPQ,**PK,**{'CTCSoundAtmosphere::OnInitialActivate':"{ Did('o', (long)this, ((long*)this)[5]); }"}),DP,pre=TC+DEFP)
AC='''static long g_delay; static void* g_table[80];
static long __fastcall Delay(void* self, int) { Did('6', (long)self); return g_delay; }
'''
t('00856a20','the frame of the action comes from its event, the length from the animation, both wait for the delay','''
    long self[0x40], entry[2] = { 12, 0 }; memset(self, 0, sizeof self); self[0] = (long)g_table; g_table[6] = (void*)Delay; self[3] = 0x77; self[4] = 1000; self[5] = -1; self[0x1d] = (long)entry; g_delay = 7; g_time = 1.5f; CMainGameComponent::ConstantFPS = 30; CCombatActionBase* c = (CCombatActionBase*)self; long s = (long)self, n = (long)&PERFORM_ACTION;
    c->InitialiseActionTimes(); WAS 'm'); WAS 'h', 0x90, 12, n); WAS 'q', 0x77, 12); WAS '6', s); END; CHECK(self[4] == 82 && self[5] == -1 && ((char*)self)[0xde] == 0);
    self[5] = 0; c->InitialiseActionTimes(); WAS 'm'); WAS 'h', 0x90, 12, n); WAS 'q', 0x77, 12); WAS '6', s); WAS '6', s); END; CHECK(self[4] == 82 && self[5] == 7);
    g_has = true; c->InitialiseActionTimes(); WAS 'm'); WAS 'h', 0x90, 12, n); WAS 't', 0x90, 12, n); WAS 'q', 0x77, 12); WAS '6', s); WAS '6', s); END; CHECK(self[4] == 82 && self[5] == 52 && ((char*)self)[0xde] == 1 && ((char*)self)[0xdd] == 0 && ((char*)self)[0xdf] == 0);
''',dict(IPQ,**EV,**{'CThingCreatureBase::GetAnimDuration':"{ Did('q', (long)this, a0); return 2.5f; }"}),CS,pre=AC+PE+EXT('PERFORM_ACTION'))
