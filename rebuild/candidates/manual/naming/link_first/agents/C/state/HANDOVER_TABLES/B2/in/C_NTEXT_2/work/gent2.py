# --- a thing with one component: the bit of its type and the sorted list, with a neighbour on both sides and a mark behind the end
THING='''static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
'''
t('005d8e20','the thing of the item leaves its inventory and the pointer to the inventory is cleared; without an inventory nothing happens','''
    long item[8]; memset(item, 0x55, sizeof item); item[1] = 0x44; item[4] = 0x66; FILL; ((CTCInventoryItem*)item)->RemoveFromInventory(); WAS 'R', 0x66, 0x44); END; CHECK(item[4] == 0 && item[1] == 0x44 && item[3] == 0x55555555 && item[5] == 0x55555555);
    FILL; ((CTCInventoryItem*)item)->RemoveFromInventory(); END; CHECK(item[4] == 0);
''',{'NInventory::CTCInventoryBase::RemoveItemFromInventory':"{ Did('R', (long)this, (long)&a0); }"})
t('005ee365','the def of the ability on the button; a button that is not in the sorted list, below, between and above, gives a null pointer','''
    long buttons[4][2] = { { 2, 0x20 }, { 5, 0x50 }, { 9, 0x90 }, { 11, 0xb0 } }; static long ui[0x80]; ui[0x5b] = (long)buttons; ui[0x5c] = (long)(buttons + 3); ui[0x5d] = (long)(buttons + 4); int i, k; const CTCInventoryAbilities* a = (const CTCInventoryAbilities*)ui;
    for (i = 0; i < 13; ++i) { long result = 0x33; FILL; result = Ask(a, i); k = i == 2 ? 0x20 : i == 5 ? 0x50 : i == 9 ? 0x90 : 0; if (k) WAS 'a', (long)ui, k); END; CHECK(result == (k ? (long)g_def[k >> 4] : 0)); }
    ui[0x5c] = (long)buttons; CHECK(Ask(a, 2) == 0); END;
''',{'CTCInventoryAbilities::GetAbilityPDef':"{ Did('a', (long)this, a0); CDefPointer<CHeroAbilityDef const> p; p.v = (long)g_def[a0 >> 4]; g_def[a0 >> 4][1] = 100; return p; }"},{'CDefPointer<class CHeroAbilityDef const>':'long v; CDefPointer() { } CDefPointer(const CDefPointer& o) : v(o.v) { } ~CDefPointer() { }'},pre='static long g_def[12][2];   // counted objects: the destructor of the pointer in the row gives a reference back\n',post='static long Ask(const CTCInventoryAbilities* a, long button) { return a->GetSpecialAbilityPDefSetToButton(button).v; }\n')
t('005eedcf','the number goes to the end of the list at +0x1bc','''
    static long ui[0x80]; FILL; ((CTCInventoryAbilities*)ui)->AddLearnedExpression(0x1234); WAS 'p', (long)ui + 0x1bc, 0x1234); END;
''',{'std::vector::push_back':"{ Did('p', (long)this, a0); }"})
def heap(r,E,C,conv):
    t(r,'the value climbs from the hole while the parent is smaller, not when it is equal, and never above the top',f'''
    typedef {E} P; typedef {C} L; long h[12][2]; int i; long key[12] = {{ 90, 70, 80, 30, 60, 50, 40, 10, 20, 0, 0, 0 }};
    struct SCase {{ int Hole, Top; long Key; int End; }} cases[] = {{ {{ 9, 0, 95, 0 }}, {{ 9, 0, 75, 1 }}, {{ 9, 0, 70, 4 }}, {{ 9, 0, 60, 9 }}, {{ 9, 0, 61, 4 }}, {{ 9, 1, 95, 1 }}, {{ 9, 4, 95, 4 }}, {{ 10, 0, 65, 4 }}, {{ 10, 0, 5, 10 }}, {{ 0, 0, 5, 0 }}, {{ 3, 0, 200, 0 }}, {{ 5, 2, 200, 2 }} }};
    for (int c = 0; c < 12; ++c) {{
        for (i = 0; i < 12; ++i) {{ h[i][0] = key[i]; h[i][1] = 1000 + i; }} P value; ((long*)&value)[0] = cases[c].Key; ((long*)&value)[1] = 77; L less; FILL; std::__push_heap<P*, int, P, L>((P*)h, cases[c].Hole, cases[c].Top, value, less);
        CHECK(h[cases[c].End][0] == cases[c].Key && h[cases[c].End][1] == 77); int at = cases[c].Hole; while (at != cases[c].End) {{ int up = (at - 1) / 2; CHECK(h[at][0] == key[up] && h[at][1] == 1000 + up); at = up; }}
        for (i = 0; i < 12; ++i) {{ int on = 0; for (at = cases[c].Hole; at > cases[c].End; at = (at - 1) / 2) on |= at == i; if (!on && i != cases[c].End) CHECK(h[i][0] == key[i] && h[i][1] == 1000 + i); }}
    }}
''',data={'std::pair<%s>'%E[E.index('<')+1:-1].replace('EHeroAbility','enum EHeroAbility'):'long First, Second;'})
heap('005f7d85','std::pair<long, EHeroAbility>','CKeyPairCompareLess<long, EHeroAbility>',''); heap('005f7dd4','std::pair<long, long>','CKeyPairCompareLess<long, long>','')
def part(r,E,C):
    t(r,'first, middle and last are handed on, with a null value for the type of the element and the comparison','''
    typedef %s P; %s less; *(char*)&less = 0x77; FILL; std::partial_sort<P*, %s >((P*)0x10, (P*)0x20, (P*)0x30, less); WAS 's', 0x10, 0x20, 0x30, 0); END;
'''%(E,C,C),{'std::__partial_sort':"{ Did('s', (long)a0, (long)a1, (long)a2, (long)a3); if (*(char*)&a4 != 0x77) ++g_bad; }"})
part('005fa0c3','std::pair<long, EHeroAbility>','CKeyPairCompareLess<long, EHeroAbility>'); part('005fa0d5','std::pair<long, long>','CKeyPairCompareLess<long, long>')
t('005fa900','the number is stored at +0x1a4, nothing else is touched','''
    static long ui[0x80]; memset(ui, 0x55, sizeof ui); FILL; ((CTCInventoryMap*)ui)->DropQuest(0x1234); for (int i = 0; i < 0x80; ++i) CHECK(ui[i] == (i == 0x69 ? 0x1234 : 0x55555555));
''')
HERO={'CPlayer::PeekPControlledCreature':"{ Did('c', (long)this); return (const CThingPlayerCreature*)g_hero; }",'CPlayerManager::GetMainPlayer':"{ Did('m', (long)this); return *(CPlayer*)0x72; }",'CTCBase::PeekPlayerManager':"{ Did('p', (long)this); return *(CPlayerManager*)0x71; }"}
WH="WAS 'p', 0x1000); WAS 'm', 0x71); WAS 'c', 0x72); "
t('005fbd20','a living hero and a thing with the component (type 0xdd): the component is told; no hero, a dead hero or no component: nothing','''
    static long hero[0x80], thing[0x80]; const CTCInventoryMap* map = (const CTCInventoryMap*)0x1000; Thing(thing, 0xdd, 0x99); memset(hero, 0xff, sizeof hero); ((char*)hero)[0x91] = (char)0xfe;
    g_hero = hero; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); %s WAS 'T', 0x99); END; ((char*)hero)[0x91] = 1; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); %s END; g_hero = 0; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); %s END;
    memset(hero, 0, sizeof hero); g_hero = hero; thing[0xe] = ~thing[0xe]; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); %s END; thing[0xe] = -1; g_pairs[1][0] = 0xde; FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); %s WAS 'T', 0x13); END;
    thing[0x12] = (long)(g_pairs + 1); FILL; map->TeleportHeroToTeleporter(*(CThing*)thing); %s WAS 'T', 0x99); END;
'''%((WH,)*6),dict(HERO,**{'CTCTeleporter::TeleportHero':"{ Did('T', (long)this); }"}),bases={'CTCInventoryMap':'public CTCBase'},pre='static long* g_hero;\n'+THING)
t('005fc840','a living hero and a living teleporter in the region: he goes to it; else nothing','''
    static long hero[0x80], thing[0x80]; const CTCInventoryMap* map = (const CTCInventoryMap*)0x1000; memset(hero, 0xff, sizeof hero); memset(thing, 0xff, sizeof thing); ((char*)hero)[0x91] = ((char*)thing)[0x91] = (char)0xfe;
    g_hero = hero; g_thing = thing; FILL; map->TeleportHeroToRegionTeleporter(7); %s WAS 'w', 0x1000); WAS 'r', 0x73, 7); WAS 't', 0x1000, 0x74); WAS 'T', 0x1000, (long)thing); END;
    ((char*)thing)[0x91] = 1; FILL; map->TeleportHeroToRegionTeleporter(8); %s WAS 'w', 0x1000); WAS 'r', 0x73, 8); WAS 't', 0x1000, 0x74); END; g_thing = 0; FILL; map->TeleportHeroToRegionTeleporter(8); %s WAS 'w', 0x1000); WAS 'r', 0x73, 8); WAS 't', 0x1000, 0x74); END;
    ((char*)hero)[0x91] = 1; FILL; map->TeleportHeroToRegionTeleporter(8); %s END; g_hero = 0; FILL; map->TeleportHeroToRegionTeleporter(8); %s END;
'''%((WH,)*5),dict(HERO,**{'CTCInventoryMap::TeleportHeroToTeleporter':"{ Did('T', (long)this, (long)&a0); }",'CTCInventoryMap::GetRegionTeleporter':"{ Did('t', (long)this, (long)&a0); return (CThing*)g_thing; }",'CWorldMap::GetRegion':"{ Did('r', (long)this, a0); return *(CRegion*)0x74; }",'CTCBase::PeekWorldMap':"{ Did('w', (long)this); return *(CWorldMap*)0x73; }"}),bases={'CTCInventoryMap':'public CTCBase'},pre='static long* g_hero; static long* g_thing;\n')
t('00612980','region, name, position, length, graphic and angle go over, the name through its copy constructor','''
    typedef CTCInventoryMap::CUIMiniMapMarker M; long from[8] = { 1, 2, 3, 4, 5, 6, 7, 8 }, to[8]; memset(to, 0x55, sizeof to); CHECK(new (to) M(*(const M*)from) == (M*)to); WAS 'c', (long)(to + 1), (long)(from + 1)); END; for (int i = 0; i < 8; ++i) CHECK(to[i] == (i == 1 ? 0x99 : i == 7 ? 0x55555555 : i + 1));
''',{'CCharString::CCharString':"{ Did('c', (long)this, (long)&a0); v = 0x99; }"},{'CCharString':'long v;'})
t('00616870','the base destroys the list','''
    long list[1] = { 0x44 }; typedef std::list<const CThingBuilding*> L; FILL; ((L*)list)->~L(); WAS 'b', (long)list); END;
''',{'std::_List_base::~_List_base':"{ Did('b', (long)this); }"})
t('00619b40','a new node goes left or right of its parent as key, place and hint say; the ends of the tree and the count follow; the tree is balanced after it','''
    typedef std::pair<long const, CRegion> V; typedef std::_Rb_tree<long, V, std::_Select1st<V>, std::less<long>, std::allocator<V> > T; typedef std::_Rb_tree_node_base N; typedef std::_Rb_tree_iterator<V, std::_Nonconst_traits<V> > I; int c;
    //            parent key, new key, x, w, parent is: 0 the head, 1 first and last, 2 neither; left
    struct SCase { long Parent, Key; int X, W, Ends, Left; } cases[] = { { 0, 5, 0, 0, 0, 1 }, { 10, 5, 0, 0, 1, 1 }, { 10, 15, 0, 0, 1, 0 }, { 10, 10, 0, 0, 1, 0 }, { 10, 9, 0, 0, 2, 1 }, { 10, 11, 0, 0, 2, 0 }, { 10, 15, 1, 0, 2, 1 }, { 10, 5, 0, 1, 2, 0 }, { 10, 5, 1, 1, 1, 0 } };
    for (c = 0; c < 9; ++c) {
        long head[4] = { 0x55, 0x51, 0x52, 0x53 }, parent[8], tree[3] = { (long)head, 7, 0x55 }, value[4] = { cases[c].Key, 0x66 }; memset(parent, 0x55, sizeof parent); parent[4] = cases[c].Parent; long* y = cases[c].Ends ? parent : head; if (cases[c].Ends == 1) head[2] = head[3] = (long)parent;
        { void* old = malloc(0x6c); memset(old, 0x5a, 0x6c); free(old); } FILL; I it = ((T*)tree)->_M_insert(cases[c].X ? (N*)0x40 : 0, (N*)y, *(const V*)value, cases[c].W ? (N*)0x41 : 0); long* n = (long*)it.Node;
        WAS 'r', (long)(n + 5), (long)(value + 1)); WAS 'b', (long)n, (long)(head + 1)); END; CHECK(n[4] == cases[c].Key && n[1] == (long)y && n[2] == 0 && n[3] == 0 && tree[1] == 8 && tree[0] == (long)head && tree[2] == 0x55);
        if (!cases[c].Ends) CHECK(head[1] == (long)n && head[2] == (long)n && head[3] == (long)n); else { CHECK(parent[2] == (cases[c].Left ? (long)n : 0x55555555) && parent[3] == (cases[c].Left ? 0x55555555 : (long)n) && head[1] == 0x51);
            CHECK(head[2] == (cases[c].Ends == 2 ? 0x52 : cases[c].Left ? (long)n : (long)parent) && head[3] == (cases[c].Ends == 2 ? 0x53 : cases[c].Left ? (long)parent : (long)n)); } free(n);
    }
''',{'CRegion::CRegion':"{ Did('r', (long)this, (long)&a0); }",'std::_Rb_global::_Rebalance':"{ Did('b', (long)a0, (long)&a1); }"},{'std::_Rb_tree_iterator<struct std::pair<long const, class CRegion>, struct std::_Nonconst_traits<struct std::pair<long const, class CRegion>>>':'void* Node; _Rb_tree_iterator(void* node) : Node(node) { } ~_Rb_tree_iterator() { }'})
t('0062f6d0','the copy shares the object and counts one more; an empty one is copied without a count; no place, no copy','''
    typedef CCountedPointer<CCombatActionBase::CStrikeEvent> P; long count = 3, from[2] = { 0x44, (long)&count }, to[3] = { 0x51, 0x52, 0x53 }; FILL; std::_Construct<P, P>((P*)to, *(const P*)from); CHECK(to[0] == 0x44 && to[1] == (long)&count && to[2] == 0x53 && count == 4 && from[1] == (long)&count);
    from[0] = 0x48; from[1] = 0; FILL; std::_Construct<P, P>((P*)to, *(const P*)from); CHECK(to[0] == 0x48 && to[1] == 0 && count == 4); from[1] = (long)&count; FILL; std::_Construct<P, P>((P*)0, *(const P*)from); CHECK(count == 4);
''')
t('006409a0','the light info is freed','''
    FILL; CCountedPointer<CTCLight::CLightInfo>::DeleteData((void*)0x44); WAS 'd', 0x44); END;
''',D)
t('00643e9a','the display at +0x28 gets the flag','''
    FILL; ((NPlayerGui::CDrawMiniMap*)0x1000)->UpdateMarkers(true); WAS 'u', 0x1028, 1); END; FILL; ((NPlayerGui::CDrawMiniMap*)0x1000)->UpdateMarkers(false); WAS 'u', 0x1028, 0); END;
''',{'CMiniMapDisplay::UpdateMarkers':"{ Did('u', (long)this, a0); }"})
t('00643eb1','nothing is touched','''
    long gui[32]; memset(gui, 0x55, sizeof gui); FILL; ((NPlayerGui::CDrawAutoPickups*)gui)->Update(); for (int i = 0; i < 32; ++i) CHECK(gui[i] == 0x55555555); END;
''')
def stat(r,f,at,no):
    t(r,'the word of the first entry of the list; the fixed answer in the mode 1 and for an empty list',f'''
    long bar[0x20], head[4], node[4] = {{ (long)head, 0x51, 0x1000, 0x2000 }}; int i; for (i = 0; i < 0x20; ++i) bar[i] = 0x55; bar[0x1a] = (long)head; head[0] = (long)node; head[1] = 0x52; head[2] = 0x61; head[3] = 0x62; const NPlayerGui::CMultiStatBar* b = (const NPlayerGui::CMultiStatBar*)bar;
    for (i = -1; i < 4; ++i) {{ bar[0xa] = i; CHECK(b->{f}() == (i == 1 ? {no} : {at})); }} head[0] = (long)head; CHECK(b->{f}() == {no}); bar[0xa] = 1; CHECK(b->{f}() == {no});
''')
stat('00646d90','GetCurrentType','0x1000',6); stat('00646da7','GetCurrentChange','0x2000',0)
t('00655145','the base is built, the table is the one of the pointer and the item is set','''
    typedef CIntelligentPointer<const CThingPhysical> P; long p[3] = { 0x51, 0x52, 0x53 }; CHECK(new (p) P((const CThingPhysical*)0x44) == (P*)p); WAS 'c', (long)p); WAS 's', (long)p, 0x44); END; CHECK(p[0] != 0x51 && p[1] == 0x52 && p[2] == 0x53); long base[2]; new (base) CBaseIntelligentPointer; g_did = 0; CHECK(p[0] != base[0]);
    (*(void (__fastcall**)(void*, int, unsigned))p[0])(p, 0, 0); WAS '~', (long)p); END; (*(void (__fastcall**)(void*, int, unsigned))p[0])(p, 0, 1); WAS '~', (long)p); WAS 'd', (long)p); END;
''',dict(D,**{'CBaseIntelligentPointer::SetPItem':"{ Did('s', (long)this, (long)a0); }",'CBaseIntelligentPointer::CBaseIntelligentPointer':"{ Did('c', (long)this); }",'CBaseIntelligentPointer::~CBaseIntelligentPointer':"{ Did('~', (long)this); }"}),bases={'CIntelligentPointer<class CThingPhysical const>':'public CBaseIntelligentPointer'},first=('CBaseIntelligentPointer',),data={'CBaseIntelligentPointer':'long Item;'})
t('00669390','the last owner tells the primitive (slot 3), then gives his reference back and forgets it','''
    long icon[13], primitive[4]; void* table[4] = { 0, (void*)Gone, 0, (void*)Unlink }; memset(icon, 0x55, sizeof icon); icon[11] = (long)primitive; primitive[0] = (long)table; primitive[1] = 2; primitive[2] = 0x55;
    FILL; ((CTCEmoteIcon*)icon)->ClearPrimitives(); END; CHECK(icon[11] == 0 && icon[10] == 0x55555555 && icon[12] == 0x55555555 && primitive[1] == 1); FILL; ((CTCEmoteIcon*)icon)->ClearPrimitives(); END; CHECK(icon[11] == 0 && primitive[1] == 1);
    icon[11] = (long)primitive; FILL; ((CTCEmoteIcon*)icon)->ClearPrimitives(); WAS 'u', (long)primitive, (long)(icon + 10)); WAS 'r', (long)primitive); END; CHECK(icon[11] == 0 && primitive[1] == 0);
''',pre='static void __fastcall Unlink(void* self, int, void* handle) { Did(\'u\', (long)self, (long)handle); }\n')
t('0066f060','the event of every button for pressed, held and released; the four numbers between the buttons and everything outside give 0','''
    static const long want[3][13] = { { 0, 4, 10, 7, 0, 0, 0, 0, 0x16, 0x17, 0x18, 0x19, 0x1a }, { 0, 5, 11, 8, 0, 0, 0, 0, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f }, { 0, 6, 12, 9, 0, 0, 0, 0, 0x20, 0x21, 0x22, 0x23, 0x24 } }; long event[3] = { 0x51, 0, 0x53 };
    for (int type = -1; type < 6; ++type) for (int button = -2; button < 16; ++button) { event[1] = button; CHECK(((const CInputTypeMouseButtonEvent*)event)->GetEventTypeFromGeneralButtonType((EInputButtonEventType)type) == (type >= 1 && type <= 3 && button >= 0 && button <= 12 ? want[type - 1][button] : 0)); }
''')
t('00672210','the words go over from the last to the first, the new begin comes back; ranges that overlap upwards are right','''
    typedef ENavigatorType N; const std::__false_type& tag = *(std::__false_type*)0; long v[8] = { 1, 2, 3, 4, 5, 6, 7, 8 }; CHECK((void*)std::__copy_backward_ptrs<N*, N*>((N*)v, (N*)(v + 4), (N*)(v + 6), tag) == v + 2); long w[8] = { 1, 2, 1, 2, 3, 4, 7, 8 }; CHECK(!memcmp(v, w, sizeof v));
    CHECK((void*)std::__copy_backward_ptrs<N*, N*>((N*)v, (N*)v, (N*)(v + 6), tag) == v + 6); CHECK(!memcmp(v, w, sizeof v)); CHECK((void*)std::__copy_backward_ptrs<N*, N*>((N*)(v + 6), (N*)(v + 7), (N*)(v + 1), tag) == v); CHECK(v[0] == 7 && v[1] == 2);
''')
