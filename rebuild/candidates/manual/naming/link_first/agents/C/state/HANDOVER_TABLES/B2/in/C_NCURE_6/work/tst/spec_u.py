# helpers for the rows that build user interface components (from the tests of the inventory screens)
TREE='''// std::set<EClothingSuitPart>: head node { colour, root, first, last }, nodes { colour, parent, left, right, key }; the stand-in keeps the nodes in a chain to the right.
static int Nodes(D* head, D** v) { int n = 0; D* s[40]; int d = 0; for (D* e = (D*)head[1]; e || d; ) { if (e) { s[d++] = e; e = (D*)e[2]; } else { e = s[--d]; v[n++] = e; e = (D*)e[3]; } } return n; }
static void Chain(D* set, D** v, int n) { D* h = (D*)set[0]; h[1] = n ? (D)v[0] : 0; h[2] = n ? (D)v[0] : (D)h; h[3] = n ? (D)v[n - 1] : (D)h; for (int i = 0; i < n; ++i) { v[i][1] = i ? (D)v[i - 1] : (D)h; v[i][2] = 0; v[i][3] = i + 1 < n ? (D)v[i + 1] : 0; } set[1] = n; }
extern "C" D __fastcall SetInsert(D self, D, A2 a) { D* v[40]; D* set = (D*)self; int n = Nodes((D*)set[0], v), i = 0; long key = *(long*)a.v[1]; while (i < n && (long)v[i][4] < key) ++i; CHECK(i == n || (long)v[i][4] != key); for (int k = n; k > i; --k) v[k] = v[k - 1]; v[i] = (D*)malloc(20); v[i][0] = 1; v[i][4] = key; Chain(set, v, n + 1); ((D*)a.v[0])[0] = (D)v[i]; *(char*)(a.v[0] + 4) = 1; return a.v[0]; }
extern "C" D __fastcall SetErase(D self, D, A1 a) { D* v[40]; D* set = (D*)self; int n = Nodes((D*)set[0], v), i = 0; long key = *(long*)a.v[0]; Look(); Put("erase(%ld) ", key); while (i < n && (long)v[i][4] != key) ++i; if (i == n) return 0; Give(v[i]); for (; i + 1 < n; ++i) v[i] = v[i + 1]; Chain(set, v, n - 1); return 1; }
'''
_T='$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@'
SETS={}
SETS={'?insert_unique@?'+_T+'QAE?AU?$pair@U?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@std@@_N@2@ABW4EClothingSuitPart@@@Z':('SetInsert',2),'?erase@?'+_T+'QAEIABW4EClothingSuitPart@@@Z':('SetErase',1)}
UI='''static void Held(D v);
// What an action holds: its kind and the two rings of parameters. The parameters have kinds and values of their own.
static void EndRing(D* h, bool values) { for (D* n = (D*)h[0]; n != h; ) { D* k = n; n = (D*)n[0]; if (values) { Piece* p = Part(k[2]); if (p && p->live) { p->live = false; if (((long*)k[2])[1] == 4) EndText(k[2] + 8); } } Give(k); } Give(h); }
static void Action(D* a) { Put("[%ld:", (long)a[0]); for (D* n = (D*)*(D*)a[1]; n != (D*)a[1]; n = (D*)n[0]) { D* p = (D*)n[2]; if (p[0] == 0x5a5a5a5a) Put(" no table"); Put(" %ld", (long)p[1]); if (p[1] == 4) Put("='%s'", Text((D)&p[2])); else { Put("="); Value(p[2], 0); } } Put(" valid %d]", *(char*)&a[3]); }
extern "C" void __fastcall EndAction(D* a, D) { Look(); Put("end"); Action(a); Put(" "); EndRing((D*)a[1], true); EndRing((D*)a[2], false); Give(a); }
static void EndActions(D* v) { D* at = (D*)v[0]; for (; at < (D*)v[1]; at += 2) { Put("kept*%ld", *(long*)at[1]); Action((D*)at[0]); Put(" "); if (--*(long*)at[1] == 0) { EndAction((D*)at[0], 0); Give((void*)at[1]); } } Give((void*)v[0]); v[0] = v[1] = v[2] = 0; }
extern "C" void __fastcall AddTarget(D self, D, A2 a) { D* c = (D*)a.v[1]; Look(); Action((D*)c[0]); Put("*%ld.AddParam(", *(long*)c[1]); Value(a.v[0], 0); Put(",%s) ", c[0] == self ? "itself" : "?"); }
'''
UH={'?DeleteData@?$CCountedPointer@VCAction@NUISystem@@@@SIXPAX@Z':('EndAction',0),'?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z':('AddTarget',2)}
UDEF='''if (o->counted) { FIELD(o->at, 0x184, float) = 0.5f; FIELD(o->at, 0xc4, long) = (long)Answer("action", 12); FIELD(o->at, 0xcc, long) = (long)Answer("selected", 13); FIELD(o->at, 0x18c, long) = (long)Answer("left", 14); FIELD(o->at, 0x190, long) = (long)Answer("right", 15);
        FIELD(o->at, 0xe0, long) = (long)Answer("lclick", 65); FIELD(o->at, 0xe4, long) = (long)Answer("lup", 65); FIELD(o->at, 0xe8, long) = (long)Answer("lheld", 65); FIELD(o->at, 0xec, long) = (long)Answer("rclick", 65); FIELD(o->at, 0x1d8, D) = Word("movie.bik");
        FIELD(o->at, 0x164, float) = 100; FIELD(o->at, 0x168, float) = 20; FIELD(o->at, 0x16c, float) = 1.5f; FIELD(o->at, 0x170, float) = 2.5f; FIELD(o->at, 0x174, float) = (float)Answer("max", 9); FIELD(o->at, 0x178, float) = 10; FIELD(o->at, 0x17c, float) = 0.25f; FIELD(o->at, 0x180, float) = 0.75f; }'''
USPEC='''if (!strcmp(s.name, "LoadAndReturnDef")) { Object* d = Named("def1"); if (!d) { d = Make("def1", 0x200, t_Def, true); Fill(d, "def1", "", a); Known(d); } ++*(long*)(d->at + 4); *(D*)hidden = (D)d->at; return; }'''
UI_HELD='static void Held(D v) { if (v) Action((D*)v); else Put("0"); }\n'
WIDE='''// Texts are joined, compared and copied as they are; "/" stands for the end of a line.
static void Join(D to, const char* a, const char* b) { char t[2000]; _snprintf(t, 1999, "%s%s", a, b); t[1999] = 0; NewText(to, t); }
static const char* Narrow(D wide) { static char t[100]; int k = 0; for (const unsigned short* w = (const unsigned short*)wide; *w && k < 99; ++w) t[k++] = *w == '\\n' ? '/' : (char)*w; t[k] = 0; return t; }
extern "C" D __fastcall NoText(D self, D) { NewText(self, ""); return self; }
extern "C" D __fastcall WideText(D self, D, A1 a) { NewText(self, Narrow(a.v[0])); return self; }
extern "C" D __fastcall JoinWideText(D to, D a, A1 b) { Join(to, Narrow(a), Text(b.v[0])); return to; }
extern "C" D __fastcall JoinTexts(D to, D a, A1 b) { Join(to, Text(a), Text(b.v[0])); return to; }
extern "C" D __fastcall JoinTextWide(D to, D a, A1 b) { Join(to, Text(a), Narrow(b.v[0])); return to; }
extern "C" D __fastcall JoinCharText(D to, D a, A1 b) { Join(to, (const char*)a, Text(b.v[0])); return to; }
extern "C" D __fastcall AddText(D self, D, A1 a) { char t[2000]; _snprintf(t, 1999, "%s%s", Text(self), Text(a.v[0])); t[1999] = 0; Set(self, t); return self; }
extern "C" D __fastcall UpperText(D self, D, A1 to) { char t[200]; _snprintf(t, 199, "UPPER(%s)", Text(self)); NewText(to.v[0], t); return to.v[0]; }
extern "C" D __fastcall TextsDiffer(D self, D, A1 a) { return strcmp(Text(self), Text(a.v[0])) != 0; }
extern "C" D __fastcall TextLength(D self, D) { return strlen(Text(self)); }
extern "C" void __cdecl PrintNumber(D self, const unsigned short* form, long n) { char t[30]; sprintf(t, Narrow((D)form), n); Set(self, t); }
'''
WH={'??0CWideString@@QAE@XZ':('NoText',0),'??0CWideString@@QAE@PBG@Z':('WideText',1),'??H@YI?AVCWideString@@PBGABV0@@Z':('JoinWideText',1),'??H@YI?AVCWideString@@ABV0@0@Z':('JoinTexts',1),'??H@YI?AVCWideString@@ABV0@PBG@Z':('JoinTextWide',1),'??H@YI?AVCCharString@@PBDABV0@@Z':('JoinCharText',1),'??YCWideString@@QAEABV0@ABV0@@Z':('AddText',1),'?GetAsUpperCase@CCharString@@QBE?AV1@XZ':('UpperText',1),'??9CCharString@@QBE_NABV0@@Z':('TextsDiffer',1),'?GetLength@CWideString@@QBEJXZ':('TextLength',0),'?Sprintf@CWideString@@QAAXPBGZZ':'_PrintNumber'}
GAME='''// Regions, states of components and things as plain memory; numbers of regions are read from their names.
extern "C" D __fastcall CopyRegion(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x58); return self; }
extern "C" D __fastcall NoRegion(D self, D) { memset((void*)self, 0, 0x58); return self; }
extern "C" void __fastcall EndRegion(D, D) { }
extern "C" D __fastcall NoStateDef(D self, D) { memset((void*)self, 0, 0x7c); return self; }
extern "C" D __fastcall CopyStateDef(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x7c); return self; }
extern "C" D __fastcall NoState(D self, D) { memset((void*)self, 0, 0x24); return self; }
extern "C" D __fastcall CopyState(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x24); return self; }
extern "C" D __fastcall StateOf(D self, D, A1 a) { memset((void*)self, 0, 0x24); float* p = (float*)(a.v[0] + 0x48); FIELD(self, 8, float) = p[0]; FIELD(self, 12, float) = p[1]; FIELD(self, 0x14, D) = *(D*)(a.v[0] + 0x68); for (int k = 0; k < 0x7c; k += 4) if (k < 0x48 || k > 0x4c) if (k != 0x68) if (D v = *(D*)(a.v[0] + k)) { Put("def+%x=", k); Value(v, 0); Put(" "); } return self; }
extern "C" void __fastcall EndResource(D, D) { }
extern "C" D __fastcall NumberOf(D self, D, A1 a) { Look(); const char* t = Text(a.v[0]); long n = 0; for (const char* c = t; *c; ++c) if (*c >= '0' && *c <= '9') { n = atol(c); break; } if (strstr(t, "GetRegionN") && Answer("one region", 0)) n = 1; if (strstr(t, "Guild")) n = (long)Answer("guild", 5); if (Answer("lost", -1) == n) n = 0; Put("number of '%s'=%ld ", t, n); return n; }
extern "C" D __fastcall Shown(D self, D) { return self + 0x1c; }
static void* t_Pointer[2]; static int g_pointers;
extern "C" void __fastcall EndPointer(D self, D) { if (FIELD(self, 0, D) == (D)g_bare) Put("bare "); --g_pointers; }
extern "C" D __fastcall DropPointer(D self, D, A1 a) { --g_pointers; if (a.v[0] & 1) operator delete((void*)self); return self; }
extern "C" D __fastcall MakePointer(D* self, D) { t_Pointer[0] = g_bare[0] = (void*)DropPointer; self[0] = (D)g_bare; self[1] = 0; ++g_pointers; return (D)self; }
extern "C" void __fastcall SetPointer(D* self, D, A1 a) { self[1] = a.v[0]; }
extern "C" D __fastcall MoveBytes(const char* first, const char* last, A1 to) { memmove((void*)to.v[0], first, last - first); return to.v[0] + (last - first); }

static void EndAll(D* h, D* n) { if (!n) return; EndAll(h, (D*)n[2]); EndAll(h, (D*)n[3]); Give(n); }
// Everything that a component holds in its states at the end, by key.
static void States(D* h, D* n) { if (!n) return; States(h, (D*)n[2]); Put("%ld:%g %g/", n[4], *(float*)&n[7], *(float*)&n[8]); for (int k = 0; k < 9; ++k) if (k != 2 && k != 3 && (k == 8 ? n[5 + k] & 0xff : n[5 + k])) { Put(" +%x=", 4 * k); Value(k == 8 ? n[5 + k] & 0xff : n[5 + k], 0); } Put("; "); States(h, (D*)n[3]); Give(n); }
static void AllStates() { Look(); for (int i = 0; i < g_count; ++i) { D* m = (D*)(g_objects[i].at + 0x24); D* h = g_objects[i].size == 0x400 ? (D*)m[0] : 0; Object* o = h ? Find((D)h) : 0; if (!o || strcmp(o->name, "states") || !h[1]) continue; Put("states of %s ", g_objects[i].name); States(h, (D*)h[1]); h[1] = 0; h[2] = h[3] = (D)h; m[1] = 0; Known(o); } Known(Named("this")); }
static void NoStates(D* m) { Object* h = Make("states", 0x40); D* p = (D*)h->at; p[2] = p[3] = (D)p; m[0] = (D)p; m[1] = 0; Known(h); }
static D NewHead(int size) { D* h = (D*)Take(size); memset(h, 0, size); h[2] = h[3] = (D)h; return (D)h; }
// The copies that the function ends itself: the four texts and the head of the map belong to the copy.
extern "C" D __fastcall CopyWhole(D self, D, A1 a) { memcpy((void*)self, (void*)a.v[0], 0x58); static const int at[] = { 0x18, 0x1c, 0x20, 0x28 }; for (int i = 0; i < 4; ++i) NewText(self + at[i], Text(a.v[0] + at[i])); FIELD(self, 0x38, D) = NewHead(0x20); return self; }
static void Numbers(D set, const char* name) { static long key[9]; static const char* names[] = { "%s", "%s.1", "%s.2", "%s.3", "%s.4", 0 }; for (int i = 0; names[i]; ++i) { char b[60]; sprintf(b, names[i], name); if (i) if (long k = (long)Answer(b, 0)) { D* v[40]; int n = Nodes(*(D**)set, v); v[n] = (D*)malloc(20); v[n][0] = 1; v[n][4] = k; Chain((D*)set, v, n + 1); } } }
static void Whom(D region) { Put("%s", Text(region + 0x18)); }
static void Things(D* list, int n, D* things) { D* h = (D*)list; h[0] = h[1] = (D)h; static D nodes[12][4]; static int at; for (int i = 0; i < n; ++i) { D* k = nodes[at++ % 12]; k[2] = (D)t_Pointer; k[3] = things[i]; k[0] = (D)h; k[1] = h[1]; ((D*)h[1])[0] = (D)k; h[1] = (D)k; } }
extern "C" D __fastcall EndObject(D self, D, A1 a) { Look(); Object* o = Find(self); Put("%s.end(%ld) ", o ? o->name : "?", a.v[0]); return self; }
extern "C" void __fastcall EndHeld(D self, D) { EndObject(self, 0, A1()); }
static void Held(D v) { if (!v) { Put("0"); return; } Object* o = Find(v); if (o) Put("%s", o->name); else Action((D*)v); }
extern "C" void __fastcall EndBody(D* a, D) { Look(); Put("end"); Action(a); Put(" "); EndRing((D*)a[1], true); EndRing((D*)a[2], false); a[1] = a[2] = 0; }
extern "C" D __fastcall MakeHolder(D* p, D, A1 a) { p[0] = a.v[0]; p[1] = 0; if (a.v[0]) { D* c = (D*)operator new(12); c[0] = 1; c[1] = (D)EndHeldOnce; c[2] = a.v[0]; p[1] = (D)c; } return (D)p; }
extern "C" void __fastcall ResetHolder(D* p, D, A1 a) { D* c = (D*)p[1]; if (c && --c[0] == 0) { EndHeldOnce((D*)c[2], 0); operator delete(c); } MakeHolder(p, 0, a); }
'''.replace('extern "C" D __fastcall MakeHolder','extern "C" void __fastcall EndHeldOnce(D* v, D) { Look(); Put("%s let go ", Find((D)v)->name); }\nextern "C" D __fastcall MakeHolder')
GH={'??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z':('DropPointer',1),'??0CRegion@@QAE@ABV0@@Z':('CopyRegion',1),'??4CRegion@@QAEAAV0@ABV0@@Z':('CopyRegion',1),'??0CRegion@@QAE@XZ':('NoRegion',0),'??1CRegion@@QAE@XZ':('EndRegion',0),'??0CUIStateDef@NUISystem@@QAE@XZ':('NoStateDef',0),'??0CUIStateDef@NUISystem@@QAE@ABV01@@Z':('CopyStateDef',1),'??0CUIState@NUISystem@@QAE@XZ':('NoState',0),'??0CUIState@NUISystem@@QAE@ABV01@@Z':('CopyState',1),'??0CUIState@NUISystem@@QAE@ABVCUIStateDef@1@@Z':('StateOf',1),'??1CResource@@UAE@XZ':('EndResource',0),
 '?GetRegionNumberFromName@CWorldMap@@QBEJABVCCharString@@@Z':('NumberOf',1),'?GetDisplayName@CRegion@@QBEABVCCharString@@XZ':('Shown',0),'??0CBaseIntelligentPointer@@QAE@XZ':('MakePointer',0),'??1CBaseIntelligentPointer@@UAE@XZ':('EndPointer',0),'?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z':('SetPointer',1),'?__copy_trivial@std@@YIPAXPBX0PAX@Z':('MoveBytes',1),'??$fill_n@PAPAVCComponent@NUISystem@@IPAV12@@std@@YIPAPAVCComponent@NUISystem@@PAPAV12@IABQAV12@@Z':None,
 '??1CAction@NUISystem@@QAE@XZ':('EndBody',0),'??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z':('MakeHolder',1),'?Reset@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXPAVCComponent@NUISystem@@@Z':('ResetHolder',1),'?DeleteData@?$CCountedPointer@VCComponent@NUISystem@@@@SIXPAX@Z':('EndHeldOnce',0),'?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z':'_Rebalance'}
UI2=UI.replace('''{ D* p = (D*)n[2]; if (p[0] == 0x5a5a5a5a) Put(" no table"); Put(" %ld", (long)p[1]);''','''{ D* p = (D*)n[2]; if (Find((D)p)) { Put(" "); Value((D)p, 0); continue; } if (p[0] == 0x5a5a5a5a) Put(" no table"); Put(" %ld", (long)p[1]);''').replace('''Put(" valid''','''if (*(D*)a[2] != a[2]) { Put(" |"); for (D* m = (D*)*(D*)a[2]; m != (D*)a[2]; m = (D*)m[0]) Put(" %ld", (long)m[2]); } Put(" valid''')
def L_(*n):return ' || '.join('Like(name, "%s")'%x for x in n)
LIKE=[(L_('PC_WORLD_MAP','UI_WORLD_MAP'),'CZoomingComponent'),(L_('PC_SUB_LIST','UI_SUB_LIST','PC_MAP_LIST','PC_TELEPORT_LIST','UI_LIST_MAP','UI_LIST_TELEPORT','PC_QUESTS_MENU','UI_QUESTS_SELECTION_MENU','the list','the frame list','PC_LOGBOOK_CATEGORIES','Category_Child_Sell_List'),'CList'),
 ('strstr(name, "SPRITE") || strstr(name, "ICON") || strstr(name, "MARKER")','CSprite'),('strstr(name, "VIEWPORT")','CViewport'),('strstr(name, "CONTAINER")','CComponentContainer'),(L_('PC_MODEL'),'CMesh'),('strstr(name, "TITLE") || strstr(name, "ubtitle") || strstr(name, "_TEXT") || strstr(name, "FindFirstChildOfType") || strstr(name, "GOLD_AMOUNT") || Like(name, "PC_DESCRIPTION")','CText')]
LIKEF='static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == \'#\'); }\n'
FILLUI='''if (!strncmp(name, "Create", 6) || !strcmp(name, "FindChild") || !strncmp(name, "Construct", 9) || !strncmp(name, "GetMenuEntry", 12) || !strcmp(name, "FindFirstChildOfType")) { NoStates((D*)(o->at + 0x24)); FIELD(o->at, 4, D) = (D)t_Observer; FIELD(o->at, 0xb0, D) = 0x20000; FIELD(o->at, 0xb4, D) = 0x20000 + 24; }
    if (!strcmp(name, "GetRegion")) { long n = atol(words[0] ? words : o->name + 10); char b[40]; const char* form = "Region%ld"; sprintf(b, n == (long)Answer("guild", 5) ? "HeroGuildComplexInside" : form, n); FIELD(o->at, 0x18, D) = Word(b); sprintf(b, "Shown%ld", n); FIELD(o->at, 0x1c, D) = Word(b); sprintf(b, "definition%ld", n); FIELD(o->at, 0x20, D) = Word(b); FIELD(o->at, 0x54, char) = n != (long)Answer("offmap", -1); }
    if (!strcmp(name, "GetPControlledCreature")) { FIELD(o->at, 0x60, D) = (D)Make("physics", 0x20, t_CTCPhysicsBase)->at; }'''
FILLUI+='''
    if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager;
    if (!strcmp(name, "PeekWorld") && Answer("recall", 0)) { FIELD(o->at, 0x154, float) = 3; FIELD(o->at, 0x158, float) = 4; }
    if (o->counted) { static const float ring[] = { 100, 200, 300, 400 }; memcpy(o->at + 0xe0, ring, 16); FIELD(o->at, 0x1f8, float) = 10; FIELD(o->at, 0x1fc, float) = 20; FIELD(o->at, 0x200, float) = 5; static const long way[] = { 1002 }, picture[] = { 55 }; NewMap((D)o->at + 0x188, 1, way, (const float*)picture); }'''
SIDEUI='''if (!strcmp(name, "GetRegionsToDisplay")) Numbers(a[0], "show"); 
    if (!strcmp(name, "CreateMapMarkers")) { D* v = (D*)a[1]; Put("for"); for (D r = v[0]; r < v[1]; r += 0x58) { Put(" "); Whom(r); } Put("; "); }'''
WHOSE='if (strstr("GetWorldMapOffset GetWorldMapNameGraphic GetNameGraphicOffset", name)) { if (!known) { Whom(self); Put("."); } const char* t = Text(self + 0x18); for (; *t; ++t) if (*t >= \'0\' && *t <= \'9\') g_shift = 100.0f * (*t - 48); }'
QUIET='GetInstance,PeekWorld,PeekWorldMap,GetWorldMap,GetStates,GetChildren,GetMainPlayer'
TABS['Manager']=['?SetEvent@CObservable@NUISystem@@UAEXW4EEvent@2@@Z','','?AddObserver@CObservable@NUISystem@@UAEXPAVCObserver@2@@Z']+['']*42
TABS['Manager'][17]='?SetQuestInventory@CManager@NUISystem@@UAEXPAVCTCInventoryQuests@@@Z';TABS['Manager'][26]='?SetPlayerThing@CManager@NUISystem@@UAEXPAVCThing@@@Z'
TABS['Observer']=['']*3+['?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z']
UTAB=['Manager','Observer','CComponent','CZoomingComponent','CList','CViewport','CComponentContainer','CText','CSprite','CMesh','CWorld','CWorldMap','CTCPhysicsBase','HeroScreen']
UTYPE={'CComponent':'CComponent','CWorld':'CWorld','CWorldMap':'CWorldMap'}
UINIT='''Object* game = Make("game", 0x60); g_PMainGameComponent[0] = (D)game->at; FIELD(game->at, 0x14, D) = (D)Make("texts", 0x10)->at; Object* world = Make("world", 0x200, t_CWorld); FIELD(game->at, 0x24, D) = (D)world->at; FIELD(game->at, 0x1c, D) = (D)Make("players", 0x10)->at;
FIELD(self, 0x130, D) = (D)t_HeroScreen; Object* hero = Make("hero", 0x100); FIELD(self, 4, D) = (D)hero->at; '''
CARDS='''static D things[4]; int n = (int)Answer("cards", 2); for (int i = 0; i < n; ++i) { char b[20]; sprintf(b, "thing%d", i + 1); Object* t = Make(b, 0x100); things[i] = (D)t->at; sprintf(b, "card%d", i + 1); Object* c = Make(b, 0x60); Component(t, 108, (D)c->at); sprintf(b, "deed%d", i + 1); Object* d = Make(b, 0x80, t_Def, true); FIELD(c->at, 0xc, D) = (D)d->at; FIELD(c->at, 0x28, D) = Word(i ? "SecondQuest" : "FirstQuest"); FIELD(c->at, 0x2c, long) = 100 + i; FIELD(c->at, 0x30, long) = 200 + i; FIELD(d->at, 0x59, char) = Answer("vignette", -1) == i; FIELD(d->at, 0x68, long) = i ? 0 : (long)Answer("boasts", 3); FIELD(d->at, 0x38, long) = 70 + i; NewMap((D)d->at + 0x5c, 0, 0, 0); if (Answer("renown", -1) == i) { static const long key[] = { 0, 1, 2, 3, 4, 5 }; long levels[6] = { 9, 9, 9, 9, 9, 9 }; NewMap((D)d->at + 0x5c, 6, key, (const float*)levels); } }
'''
MANAGER='Object* quests = Make("quests", 0x100); g_quests[0] = (D)quests->at; g_quests[1] = 0; static D active[2]; Things(active, (int)Answer("active", n), things); FIELD(quests->at, 0x5c, D) = (D)active; '
VARS={'?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A':'g_gui','?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A':'g_quests'}
DATA={'g_'+k:'extern "C" float g_%s; float g_%s = %s;'%(k,k,v) for k,v in dict(BackBufferWidth='1280',BackBufferHeight='960',DefaultBackBufferWidth='640',DefaultBackBufferHeight='480',DELTA_NOTIONAL_ZERO='0.0001f').items()}
DATA['g_IsUsingRelativeCoords']='extern "C" bool g_IsUsingRelativeCoords; bool g_IsUsingRelativeCoords = true;'
def sc(say,args,init,call,after,cases,**k):
    hand=dict(UH);hand.update(WH);hand.update(GH)
    if k.pop('whole',0):hand['??0CRegion@@QAE@ABV0@@Z']=('CopyWhole',1)
    nm=[v[0] for v in hand.values() if v and not isinstance(v,str)]+['Action','EndRing','EndActions','Join','Narrow','PrintNumber','Whom','Things','Held','Numbers','States','AllStates','NoStates','NewHead','Like','Set','Nodes','Chain','SetInsert','SetErase','CopyWhole','EndObject','EndHeld','DropPointer','EndAll','Take','Give','Find','Make','Named','Known','Text','Keep','Answer','Value','Look','Put','Do','Part','Component','Append']
    d=dict(say=say,own=1,rec=1,ends='EndObject',holds='Held(v[0])',names=nm,hand=hand,args=args,vars=VARS,data=DATA,tables=UTAB,types=UTYPE,like=LIKE,pre=TREE+UI2+WIDE+GAME,whose=WHOSE,quiet=QUIET,side=SIDEUI,fill=FILLUI,special='',init=UINIT+init,call=call,after='AllStates(); '+after+' CHECK(g_pointers == 0); g_pointers = 0;',cases=cases);d.update(k);return d
