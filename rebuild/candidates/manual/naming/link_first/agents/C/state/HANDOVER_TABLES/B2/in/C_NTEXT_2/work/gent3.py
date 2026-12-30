t('00686aa0','a save leaves out a component that does not want to be saved; in every other case the virtual function (slot 1) is called','''
    long object[2], context[8]; void* table[24]; memset(table, 0, sizeof table); table[1] = (void*)OnSerialise; table[23] = (void*)Wants; object[0] = (long)table; memset(context, 0x55, sizeof context); CTCBase* c = (CTCBase*)object; int i, k;
    for (i = 0; i < 6; ++i) for (k = 0; k < 4; ++k) { context[6] = i; g_wants = k & 1; FILL; c->Serialise(*(CPersistContext*)context, (k & 2) != 0); if (i == 1 || i == 3) WAS '?', (long)object); if (i != 1 && i != 3 || k & 1) WAS 's', (long)object, (long)context, k >> 1); END; }
''',pre='''static bool g_wants;
static void __fastcall OnSerialise(void* self, int, void* context, bool saving) { Did('s', (long)self, (long)context, saving); }
static bool __fastcall Wants(void* self, int) { Did('?', (long)self); return g_wants; }
''')
# --- the input of the menu screens
INP={'CInputProcessGameBase::IsEventButtonPressed':"{ return Asked(this, &a0, 1); }",'CInputProcessGameBase::IsEventButtonReleased':"{ return Asked(this, &a0, 2); }",'CInputProcessGameBase::IsEventButtonHeld':"{ return Asked(this, &a0, 3); }",
 'CInputProcessGameBase::IsEventGameAction':"{ Asked(this, &a1, 0); return a0 == g_action; }",'NUISystem::CManager::GetInstance':"{ return (NUISystem::CManager*)g_manager; }",'NUISystem::CManager::ScrollMenu':"{ Did('w', (long)this, a0); }",
 'CProcessedInput::SetAsPerformedEvent':"{ Did('p', (long)this); }",'CInputEvent::GetMouseWheelMovement':"{ if ((long*)this != g_event) ++g_bad; return g_wheel; }",'CPlayer::GetPControlledCreature':"{ if ((long)this != 0x7200) ++g_bad; return (CThingPlayerCreature*)g_hero; }"}
INM={'CTCInventoryMap::PanMap':"{ Did('m', (long)this, a0.X, a0.Y); }",'CMainGameComponent::AddGameEvent':"{ const unsigned char* e = (const unsigned char*)&a0; Did('g', (long)this, *(const long*)e, e[4], e[0x25] | e[0x26] << 8 | e[0x27] << 16); }",'CPlayerManager::GetMainPlayerNumber':"{ if ((long)this != 0x7100) ++g_bad; return 3; }"}
INPP=THING+'''static long g_hero[0x80], g_manager[0x40], g_event[8], g_screen[8]; static int g_button, g_action; static float g_wheel; static bool g_observed;
static bool Asked(const void* screen, const void* event, int button) { if (screen != g_screen || event != g_event) ++g_bad; return button == g_button; }
static void __fastcall SetEvent(void* self, int, long event) { Did('e', (long)self, event); }
static bool __fastcall IsExclusivelyObserved(void* self, int) { if (self != g_manager) ++g_bad; return g_observed; }
static void __fastcall SetRightStickForce(void* self, int, const long* force) { Did('f', (long)self, force[0], force[1]); }
static void __fastcall GetPInventory(void* self, int) { Did('i', (long)self); }
static const long ONE = 0x3f800000, MINUS = 0xbf800000;
'''
def screen(r,C,say,extra,body,own):
    t(r,say,'''
    static long processed; void* table[40]; memset(table, 0, sizeof table); table[0] = (void*)SetEvent; table[8] = (void*)IsExclusivelyObserved; table[38] = (void*)SetRightStickForce; g_manager[0] = (long)table; void* own[10] = { 0 }; own[9] = (void*)GetPInventory; g_screen[0] = (long)own; g_screen[6] = 0x7200;
    static long game[16]; game[7] = 0x7100; %s* s = (%s*)g_screen; int a, b, k, e;
%s'''%(C,C,body),dict(INP,**extra),dict({'C2DVector':'long X, Y; C2DVector(const C2DVector& o) : X(o.X), Y(o.Y) { }'} if own else {}),pre=INPP)
MENU='''    static const long events[3][4] = { { 0x1a, 5, 6, 7 }, { 0x1c, 0x1d, -1, -1 }, { 0x1f, 0x20, 6, 7 } };   // select, unselect, up, down for a pressed, released and held button
'''
def two(trade):
    I="WAS 'i', (long)g_screen); " if trade else ''
    return MENU+'''    CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; g_event[3] = 0x1111; g_event[4] = 0x2222;
    for (k = 0; k < 4; ++k) for (b = 0; b < 5; ++b) for (a = 0; a < 0x120; ++a) {
        Thing(g_hero, 0x1b, 0x99); if (k & 1) g_hero[8] = ~g_hero[8]; g_observed = (k & 2) != 0; g_button = b; g_action = a; g_wheel = k & 1 ? -300.0f : 130.0f; long* m = g_manager; m[0x2c] = m[0x2d] = 0x55; bool done = true;
        FILL; s->%s::ProcessInput(*(CInputEvent*)g_event, *(CProcessedInput*)&processed); '''%('CInputProcessInventoryTradeScreen' if trade else 'CInputProcessInventoryExperienceScreen')+I+'''
        if (b >= 1 && b <= 3) {
            e = a == 0x19 ? events[b - 1][0] : a == 0x4c ? events[b - 1][1] : a == 0x58 ? events[b - 1][2] : a == 0x59 ? events[b - 1][3] : -1;
            if (b == 1 && a >= 0x25 && a <= 0x28) e = a == 0x25 ? 0 : a == 0x26 ? 1 : a == 0x27 ? 5 : 4;
            if (e >= 0) { if (%s) WAS 'e', (long)m, e); }
            else if (b == 2 && a == 0x48 && !%s) WAS 'g', (long)game, 0x1b, 3, 0x000100);
            else if (b == 3 && a == 0x67) { WAS 'f', (long)m, ONE, ONE); WAS 'e', (long)m, 0xc); } else if (b == 3 && a == 0x66) { WAS 'f', (long)m, MINUS, MINUS); WAS 'e', (long)m, 0xd); }
            else if (b == 3 && a >= 0x68 && a <= 0x6b) { if (!(k & 1)) WAS 'm', 0x99, a == 0x68 ? MINUS : a == 0x69 ? ONE : 0, a == 0x6a ? ONE : a == 0x6b ? MINUS : 0); }
            else done = false;
        } else if (a == 0x47) { WAS 'e', (long)m, 0x19); CHECK(m[0x2c] == 0x1111 && m[0x2d] == 0x2222); } else if (a == 0x65) WAS 'w', (long)m, k & 1 ? -3 : 1); else done = false;
        if (done) WAS 'p', (long)&processed); END; if (b >= 1 && b <= 3 || a != 0x47) CHECK(m[0x2c] == 0x55);
    }
    Thing(g_hero, 0x1b, 0x99); g_pairs[1][0] = 0x1a; g_pairs[2][0] = 0x1c; g_button = 3; g_action = 0x69; FILL; s->%s::ProcessInput(*(CInputEvent*)g_event, *(CProcessedInput*)&processed); '''%('1' if trade else '!(g_observed && b == 1 && (a == 0x27 || a == 0x28))','0' if trade else 'g_observed','CInputProcessInventoryTradeScreen' if trade else 'CInputProcessInventoryExperienceScreen')+I+'''WAS 'm', 0x13, ONE, 0); WAS 'p', (long)&processed); END;
'''
screen('0068b2e0','CInputProcessInventoryExperienceScreen','every action number up to 0x11f for a pressed, a released, a held and no button, with and without a map and with a manager that is observed: the event, the movement of the map or the game event, and whether it is marked as done',INM,two(0),1)
screen('0068b7c0','CInputProcessInventoryTradeScreen','every action number up to 0x11f for a pressed, a released, a held and no button, with and without a map: the event, the movement of the map or the game event, and whether it is marked as done; the inventory is asked for first',INM,two(1),1)
screen('00691130','CInputProcessQuestCompletionUI','every action number up to 0x11f for a pressed, a released, a held and no button, while the screen is open; nothing when it is closed, is closing or is missing',{'CTCQuestCompletionUI::Deactivate':"{ Did('q', (long)this); }"},MENU+'''    long ui[12]; g_event[3] = 0x1111; g_event[4] = 0x2222;
    for (k = 0; k < 7; ++k) for (b = 0; b < 5; ++b) for (a = 0; a < 0x120; ++a) {
        Thing(g_hero, 0xfc, (long)ui); memset(ui, 0, sizeof ui); ((char*)ui)[0xc] = k != 4; ((char*)ui)[0x1c] = k == 5; ui[8] = k; if (k == 6) g_hero[0xf] = ~g_hero[0xf]; bool open = k < 4; g_button = b; g_action = a; g_wheel = k & 1 ? -300.0f : 130.0f; long* m = g_manager; m[0x2c] = m[0x2d] = 0x55; bool done = open;
        FILL; s->CInputProcessQuestCompletionUI::ProcessInput(*(CInputEvent*)g_event, *(CProcessedInput*)&processed); (void)game;
        if (open) {
            if (b >= 1 && b <= 3) { e = a == 0x19 ? events[b - 1][0] : a == 0x4c ? events[b - 1][1] : a == 0x58 ? events[b - 1][2] : a == 0x59 ? events[b - 1][3] : -1; if (e >= 0) WAS 'e', (long)m, e); else if (b == 1 && a == 0x48) { if (k < 2) WAS 'q', (long)ui); } else done = false; }
            else if (a == 0x47) { WAS 'e', (long)m, 0x19); CHECK(m[0x2c] == 0x1111 && m[0x2d] == 0x2222); } else if (a == 0x65) WAS 'w', (long)m, k & 1 ? -3 : 1); else done = false;
        }
        if (done) WAS 'p', (long)&processed); END;
    }
''',0)
# --- others
t('0069c380','the old object loses one owner and is destroyed with the last, the new one gains one; the same count changes nothing','''
    typedef CCountedPointer<NCameraModes::CScriptModuleBase> P; long old[3] = { 2, (long)Destroy, 0x88 }, fresh[3] = { 5, (long)Destroy, 0x89 }, a[2] = { 0x10, (long)old }, b[2] = { 0x20, (long)fresh }, none[2] = { 0x30, 0 };
    CHECK(&(*(P*)a = *(const P*)b) == (P*)a); END; CHECK(a[0] == 0x20 && a[1] == (long)fresh && old[0] == 1 && fresh[0] == 6 && b[0] == 0x20); b[0] = 0x21; FILL; *(P*)a = *(const P*)b; END; CHECK(fresh[0] == 6 && a[0] == 0x20);
    a[1] = (long)old; FILL; *(P*)a = *(const P*)none; WAS 'x', 0x88); WAS 'd', (long)old); END; CHECK(a[0] == 0x30 && a[1] == 0 && old[0] == 0); FILL; *(P*)a = *(const P*)b; END; CHECK(a[0] == 0x21 && a[1] == (long)fresh && fresh[0] == 7);
''',D,pre='static void __fastcall Destroy(void* data) { Did(\'x\', (long)data); }\n')
GI={'CBaseIntelligentPointer::GetPItem':"{ Did('g', (long)this); return (CBaseObject*)((const long*)this)[1]; }"}
t('006aeb60','the followers are asked in order until the thing is found; no thing and an empty list give false','''
    long head[4], n[3][4], f[4] = { 0x51, 0x52, 0x53, (long)head }; const CTCRegionFollower* r = (const CTCRegionFollower*)f; head[0] = (long)n[0]; n[0][0] = (long)n[1]; n[1][0] = (long)n[2]; n[2][0] = (long)head; for (int i = 0; i < 3; ++i) n[i][3] = 0x100 + i; n[2][3] = 0;
    CHECK(r->IsRegionFollower((const CThing*)0x101)); WAS 'g', (long)(n[0] + 2)); WAS 'g', (long)(n[1] + 2)); END; CHECK(!r->IsRegionFollower((const CThing*)0x200)); g_read = 3; END; CHECK(!r->IsRegionFollower(0)); END; CHECK(r->IsRegionFollower((const CThing*)0x100)); g_read = 1; END; head[0] = (long)head; CHECK(!r->IsRegionFollower((const CThing*)0x100)); END;
''',GI)
def atmos(r,f,ret,cb,want):
    t(r,'the map of the world is asked for the block; no game or sound themes that are off give 0','''
    static long game[16], world[4], map[32]; void* table[13] = { 0 }; table[12] = (void*)GetWorldMap; world[0] = (long)table; world[1] = (long)map; game[9] = (long)world; long block[2] = { 3, 4 }; ((char*)map)[0x4b] = ((char*)map)[0x4d] = 1;
    CAtmosProcess::CMyAtmosMap* m = (CAtmosProcess::CMyAtmosMap*)0x10; CHECK(m->CAtmosProcess::CMyAtmosMap::%s(*(const C2DCoordI*)block) == 0); END; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; CHECK(m->CAtmosProcess::CMyAtmosMap::%s(*(const C2DCoordI*)block) == %s); WAS 'w', (long)world); WAS 'w', (long)world); WAS 'b', (long)map, 3, 4); END;
    ((char*)map)[0x4c] = 1; CHECK(m->CAtmosProcess::CMyAtmosMap::%s(*(const C2DCoordI*)block) == 0); WAS 'w', (long)world); END;
'''%(f,f,want,f),{cb:"{ Did('b', (long)this, ((const long*)&a0)[0], ((const long*)&a0)[1]); return %s; }"%want},pre='static void* __fastcall GetWorldMap(void* self, int) { Did(\'w\', (long)self); return (void*)((long*)self)[1]; }\n')
atmos('006b1580','GetBlockValue','long','CWorldMap::GetSoundThemeAtBlock','77'); atmos('006b15c0','GetBlockHeight','float','CWorldMap::GetGroundSizeZAtBlock','2.5f')
TC='CIDrawEnvironmentParams::CThemeChannel'
t('006b5fb0','the six vectors of the three texture sets start empty, colours and scalers are left alone','''
    static long c[0x80]; memset(c, 0x55, sizeof c); CHECK(new (c) CIDrawEnvironmentParams::CThemeChannel == (CIDrawEnvironmentParams::CThemeChannel*)c); for (int i = 0; i < 0x80; ++i) CHECK(c[i] == (i >= 0x6a && i < 0x7c ? 0 : 0x55555555));
''')
t('006b6180','the 106 words of colours and scalers go over, then the two vectors of each of the three texture sets','''
    static long a[0x80], b[0x80]; int i; for (i = 0; i < 0x80; ++i) { a[i] = 0x55555555; b[i] = 0x1000 + i; } typedef CIDrawEnvironmentParams::CThemeChannel C; CHECK(&(*(C*)a = *(const C*)b) == (C*)a);
    for (i = 0; i < 3; ++i) { WAS 'l', (long)(a + 0x6a + 6 * i), (long)(b + 0x6a + 6 * i)); WAS 'f', (long)(a + 0x6d + 6 * i), (long)(b + 0x6d + 6 * i)); } END; for (i = 0; i < 0x80; ++i) CHECK(a[i] == (i < 0x6a ? 0x1000 + i : 0x55555555) && b[i] == 0x1000 + i);
''',{'std::vector<long, class std::allocator<long>>::operator=':"{ Did('l', (long)this, (long)&a0); return *this; }",'std::vector<float, class std::allocator<float>>::operator=':"{ Did('f', (long)this, (long)&a0); return *this; }"},sub=(('class CThemeChannel;','struct CThemeChannel;'),('class CIDrawEnvironmentParams::CThemeChannel','struct CIDrawEnvironmentParams::CThemeChannel')))
t('006b6560','every channel of 0x1f0 bytes gets the words and the vectors of the value, first to last; an empty range nothing','''
    typedef CIDrawEnvironmentParams::CThemeChannel C; static long v[4][0x7c], b[0x7c]; int i, k; for (i = 0; i < 0x7c; ++i) { b[i] = 0x1000 + i; for (k = 0; k < 4; ++k) v[k][i] = 0x55555555; } FILL; std::fill<C*, C>((C*)v, (C*)v, *(const C*)b); END; CHECK(v[0][0] == 0x55555555);
    FILL; std::fill<C*, C>((C*)v, (C*)(v + 3), *(const C*)b); for (k = 0; k < 3; ++k) for (i = 0; i < 3; ++i) { WAS 'l', (long)(v[k] + 0x6a + 6 * i), (long)(b + 0x6a + 6 * i)); WAS 'f', (long)(v[k] + 0x6d + 6 * i), (long)(b + 0x6d + 6 * i)); } END;
    for (k = 0; k < 4; ++k) for (i = 0; i < 0x7c; ++i) CHECK(v[k][i] == (k < 3 && i < 0x6a ? 0x1000 + i : 0x55555555));
''',{'std::vector<long, class std::allocator<long>>::operator=':"{ Did('l', (long)this, (long)&a0); return *this; }",'std::vector<float, class std::allocator<float>>::operator=':"{ Did('f', (long)this, (long)&a0); return *this; }"})
t('006c91e0','a new node of 0x24 bytes with a copy of the value stands before the end of the list','''
    long head[2], a[2], b[2]; head[0] = (long)b; b[1] = (long)head; b[0] = (long)a; a[1] = (long)b; head[1] = (long)a; a[0] = (long)head; long list[1] = { (long)head }; typedef std::list<CWitnessesSearchingDeed> L; FILL; ((L*)list)->push_back(*(const CWitnessesSearchingDeed*)0x44); long* n = (long*)head[1];
    WAS 'c', (long)(n + 2), 0x44); END; CHECK(n != a && n != b && n[0] == (long)head && n[1] == (long)a && a[0] == (long)n && a[1] == (long)b && head[0] == (long)b && b[0] == (long)a && list[0] == (long)head); free(n);
''',{'CWitnessesSearchingDeed::CWitnessesSearchingDeed':"{ Did('c', (long)this, (long)&a0); }"})
t('006d5af0','false when the main animation of the thing is of type 7, true for the types beside it; without the component the pointer is not set and what stands on the stack (the creature) is asked','''
    static long thing[0x80], animation[0x20]; unsigned char* type = (unsigned char*)animation + 0x50; Thing(thing, 0x5a, 0x99); g_animation = animation; const CThingAICreature& c = *(const CThingAICreature*)thing; memset(animation, 7, sizeof animation);
    #define ASK g_pIsFacingCorrectDirectionForMovementToPos(c, *(const CBrainOutput*)0, *(const CTCLook*)0, *(const C3DVector*)0)
    CHECK(!ASK); WAS 'a', 0x99); END; *type = 6; CHECK(ASK); WAS 'a', 0x99); END; *type = 8; CHECK(ASK); WAS 'a', 0x99); END; *type = 0; CHECK(ASK); g_read = 1; END;
    thing[10] = ~thing[10]; *type = 7; CHECK(!ASK); WAS 'a', (long)thing); END; *type = 5; CHECK(ASK); WAS 'a', (long)thing); END; thing[10] = -1; g_pairs[1][0] = 0x5b; g_pairs[2][0] = 0x5c; CHECK(ASK); WAS 'a', 0x13); END; thing[0x12] = (long)(g_pairs + 1); CHECK(ASK); WAS 'a', 0x99); END;
''',{'CTCAnimationComplex::PeekAnimation':"{ Did('a', (long)this); return *(const CAnimateThing*)g_animation; }"},own=False,pre='static long* g_animation;\n'+THING,post='class CThingAICreature; class CBrainOutput; class CTCLook; class C3DVector;\nextern bool (__fastcall* g_pIsFacingCorrectDirectionForMovementToPos)(const CThingAICreature&, const CBrainOutput&, const CTCLook&, const C3DVector&);\n')
t('006e5690','every living speaker with a targeting component (type 8) loses the thing he looks at; with the flag the talk component (type 15) of each stops; the dead, the missing and speakers without the component are passed over','''
    static long thing[5][0x80]; long pairs[4][2] = { { 7, 0x11 }, { 8, 0x80 }, { 9, 0x12 }, { 15, 0xf0 } }, end[6][2]; int i, k; long people[5][2]; long c[5] = { 0x51, 0, (long)people, (long)(people + 5), 0 };
    for (i = 0; i < 5; ++i) { people[i][0] = 0x55; people[i][1] = (long)thing[i]; thing[i][0x11] = (long)pairs; thing[i][0x12] = (long)(pairs + 4); thing[i][8] = 1 << 8 | 1 << 15; } people[1][1] = 0; ((char*)thing[2])[0x91] = 1; ((char*)thing[0])[0x91] = (char)0xfe; thing[3][8] = ~(1 << 8 | 1 << 15); thing[4][8] = 1 << 15;
    for (k = 0; k < 2; ++k) { FILL; ((CScriptConversation*)c)->OnCleanup(k != 0); for (i = 0; i < 5; ++i) { if (i == 0) WAS 't', 0x80, 0); if (k && (i == 0 || i == 4)) WAS 's', 0xf0); } END; }
    memset(end, 0, sizeof end); end[0][0] = 9; end[0][1] = 0x91; end[1][0] = 16; end[1][1] = 0x92; end[2][1] = 0x93; thing[0][0x11] = (long)end; thing[0][0x12] = (long)(end + 2); c[3] = (long)(people + 1); FILL; ((CScriptConversation*)c)->OnCleanup(true); WAS 't', 0x93, 0); WAS 's', 0x93); END; c[3] = c[2]; FILL; ((CScriptConversation*)c)->OnCleanup(true); END;
''',{'CBaseIntelligentPointer::GetPItem':"{ return (CBaseObject*)((const long*)this)[1]; }",'CTCTargetingBase::SetPScriptOverrideInterestingThing':"{ Did('t', (long)this, (long)a0); }",'CTCTalk::StopCurrentSpeech':"{ Did('s', (long)this); }"})
t('006eb9f0','the entry of the creature, then the entry of the one it attacks, are looked up by the id of 8 bytes; true for an index of 0 and more','''
    long creature[2][16], m[8]; static long node[2][16]; int i; creature[0][6] = 0x1111; creature[0][7] = 0x2222; creature[1][6] = 0x3333; creature[1][7] = 0x4444; node[0][7] = (long)creature[1]; g_node = node; static const long index[4] = { 0, 1, -1, 0x7fffffff };
    for (i = 0; i < 4; ++i) { g_index = index[i]; CHECK(((CCombatManager*)m)->HasSequenceAgainstAttacked(*(const CThingCreatureBase*)creature[0]) == (i != 2)); WAS 'f', (long)(m + 4), 0x1111, 0x2222); WAS 'f', (long)(m + 4), 0x3333, 0x4444); WAS 'b', (long)m, (long)(node[0] + 6), (long)(node[1] + 6)); END; }
''',{'std::_Rb_tree::_M_find':"{ const long* k = (const long*)&a0; Did('f', (long)this, k[0], k[1]); return (std::_Rb_tree_node<std::pair<unsigned __int64 const, CCombatantInfo> >*)g_node[k[0] == 0x3333]; }",'CCombatManager::GetBestSequenceIndexAttackerOnDefender':"{ Did('b', (long)this, (long)&a0, (long)&a1); return g_index; }"},pre='static long (*g_node)[16]; static long g_index;\n')
