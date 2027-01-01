// Hooks of a test: what a new object holds, and what a call writes back or answers of its own.
#ifndef QUIET
#define QUIET ""   // the calls that a test does not log, as another test shows them
#endif
static bool Quiet(const char* name) { return strstr("GetInstance,GetMainPlayer,GetChildren," QUIET, name) != 0; }
static void Whose(const char*, D, bool) { }
// A vector of counted pointers to `n` children of a component; GetName gives their names.
static void Children(Object* o, const char* const* names, int n) { static D arrays[64][8]; static int at; static long count = 1000; D* v = arrays[at++ & 63]; for (int i = 0; i < n; ++i) { char b[72]; _snprintf(b, 71, names[i], o->name); b[71] = 0; Object* c = Named(b); if (!c) c = Make(b, 0x400, t_CComponent); v[2 * i] = (D)c->at; v[2 * i + 1] = (D)&count; } FIELD(o->at, 0xb0, D) = (D)v; FIELD(o->at, 0xb4, D) = FIELD(o->at, 0xb8, D) = (D)(v + 2 * n); }
static void Fill(Object* o, const char* name, const char*, D*)
{
    static const char* const pad[] = { "UI_TRADING_MENU_CLOTHING_ENTRY", "UI_TRADING_MENU_WEAPONS_ENTRY", "another entry", "UI_TRADING_MENU_ITEMS_ENTRY" }; static const char* const mouse[] = { "PC_TRADING_MENU_CLOTHING_ENTRY", "PC_TRADING_MENU_WEAPONS_ENTRY", "another entry", "PC_TRADING_MENU_ITEMS_ENTRY" }; static const char* const any[] = { "%.40s.a", "%.40s.b" };
    if (Like(o->name, "UI_TRADING_GOODS_LIST")) Children(o, pad, (int)Answer("children", 4)); else if (Like(o->name, "PC_TRADING_GOODS_LIST")) Children(o, mouse, (int)Answer("children", 4));
    else if (strstr(o->name, "_CLOTHING_LIST")) Children(o, any, (int)Answer("kids", 1)); else if (strstr(o->name, "_WEAPONS_LIST")) Children(o, any, (int)Answer("kids", 2)); else if (strstr(o->name, "_ITEMS_LIST")) Children(o, any, (int)Answer("kids", 1)); else if (o->size == 0x400) FIELD(o->at, 0xb0, D) = 0x20000, FIELD(o->at, 0xb4, D) = 0x20000;
    if (!strcmp(name, "GetBuildingThing")) Component(o, 83, (D)Make("shop", 0x10)->at);
    if (strstr(name, "ControlledCreature")) { Component(o, 17, (D)Make("inventory", 0x10, t_CTCInventoryBaseX)->at); Component(o, 4, (D)Make("stats", 0x100)->at); FIELD(Named("stats")->at, 0x3c, long) = (long)Answer("money", 700); Component(o, 41, (D)Make("part", 0x20)->at); FIELD(Named("part")->at, 0xc, char) = (char)Answer("usable", 1); }
    if (!strcmp(name, "GetValue")) FIELD(o->at, 0, D) = Word("Old title"); if (!strcmp(name, "GetInstance")) FIELD(o->at, 0, D) = (D)t_Manager; if (o->counted && Named("definitions")) FIELD(o->at, 0x1c, D) = (D)Named("definitions")->at;
    if (!strcmp(name, "GetSelectedCategory")) FIELD(o->at, 0x24, long) = 5;
}
// Every category has a number of its own, in the order of the function's questions; item 11 is of the first one, 12 of the second and so on.
static long Usual(const char* name, const char* words, D first)
{
    static const char* const all[] = { "FOOD", "MELEE_WEAPONS", "RANGED_WEAPONS", "CLOTHES_HEADWEAR", "CLOTHES_TORSO_WEAR", "CLOTHES_GLOVES", "CLOTHES_LEGWEAR", "CLOTHES_FOOTWEAR", "CLOTHES_SUITS", "GIFTS", "TROPHIES", "POTIONS" };
    if (!strcmp(name, "GetDefGlobalIndexFromName") && !strncmp(words, "INVENTORY_CATEGORY_", 19)) for (int i = 0; i < 12; ++i) if (!strcmp(words + 19, all[i])) return i + 1;
    return !strcmp(name, "GetInventoryCategory") ? (long)first - 10 : !strcmp(name, "GetUIInventoryCategory") ? (long)first % 6 : !strcmp(name, "GetInventoryType") ? 17 : 7;
}
// Items by number: "56" stands for item 15, 100 of it, and item 16, 101 of it; "0" for item 10, none of it; "9" for item 19, one of it.
static void Pairs(D to, const char* list) { D* v = (D*)to; CHECK(v[0] == 0); long n = (long)strlen(list); long* p = n ? (long*)Take(8 * n) : 0; for (long i = 0; i < n; ++i) { p[2 * i] = 10 + (list[i] - '0'); p[2 * i + 1] = list[i] == '0' ? 0 : list[i] == '9' ? 1 : 100 + i; } v[0] = (D)p; v[1] = v[2] = (D)(p + 2 * n); }
static const char* const g_items[] = { "", "1", "142414", "123", "1234", "987654321", "01358", "2230441", "95" };
static void Side(const char* name, D, D* a) { if (!strcmp(name, "GetAllItems")) Pairs(a[0], g_items[(int)Answer("items", 2)]); }
static void Special(const Sig& s, D, D hidden, D*)
{
    if (!strncmp(s.name, "RefreshEntriesAmounts", 21)) { ((D*)hidden)[0] = ((D*)hidden)[1] = 0; return; }
    if (!strcmp(s.name, "GetStockList")) {   // "1230": two of item 11, none of item 13; "/" stands for -1
        *(D*)hidden = NewHead(24); ((D*)hidden)[1] = 0; static const char* const stock[] = { "", "12305062", "11", "1122334054607183", "1/71", "1070" }; for (const char* c = stock[(int)Answer("stock", 1)]; *c; c += 2) Put3(hidden, 10 + (c[0] - '0'), c[1] - '0', 0, false); return; }
    if (!strcmp(s.name, "GetWantedItemsList")) { const char* list = g_items[(int)Answer("wanted", 2)]; int n = (int)strlen(list); long* p = n ? (long*)Take(4 * n) : 0; for (int i = 0; i < n; ++i) p[i] = 10 + (list[i] - '0'); ((D*)hidden)[0] = (D)p; ((D*)hidden)[1] = ((D*)hidden)[2] = (D)(p + n); return; }
    printf("no answer for %s\n", s.name); exit(4);
}
// The branch of the menu for the mouse: three kinds, two branches of each.
extern "C" D __fastcall GetMenuBranchFromDefIndexPC(D, D, A3 a) { Look(); long k = (long)a.v[0]; Put("branch(%ld,", k); Value(a.v[1], 0); Put(",out) "); *(long*)a.v[2] = k % 3; char b[40]; sprintf(b, "branch %ld%c", k % 3, k & 1 ? 'a' : 'b'); Object* o = Named(b); if (!o) { o = Make(b, 0x400, t_CComponent); Known(o); } return (D)o->at; }
extern "C" D __fastcall GetTypeFromDefIndexPC(D, D, A1 a) { Look(); Put("type(%ld) ", (long)a.v[0]); return Answer("type", 0) ? 3 : a.v[0] % 3; }
extern "C" D __fastcall GetNameOf(D self, D, A1 to) { Look(); Object* o = Find(self); CHECK(o != 0); if (!o) return 0; Put("%s.GetName() ", o->name); NewText(to.v[0], o->name); return to.v[0]; }
// The trees: every key is there once; erase(first, last) takes the nodes from first up to last.
extern "C" D __fastcall InsertNumber(D self, D, A3 a) { D* p = (D*)a.v[2]; Put3(self, p[0], p[1], 0, false); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" D __fastcall InsertPairAt(D self, D, A5 a) { D* p = (D*)a.v[3]; Put3(self, p[0], p[1], p[2], false); *(D*)a.v[0] = Found(self, p[0]); return a.v[0]; }
extern "C" void __fastcall EraseNodes(D self, D, A2 a) { D* v[40]; int n = Nodes(*(D**)self, v), i = 0, k = 0; D* w[40]; bool in = false; for (; i < n; ++i) { if ((D)v[i] == a.v[1]) in = false; if ((D)v[i] == a.v[0]) in = true; if (in) Give(v[i]); else w[k++] = v[i]; } Chain((D*)self, w, k); }
CALL(5, AddBuyItemToList, SIG("AddBuyItemToList", true, "iippb", 'b', ""))
CALL(6, AddBuyItemToListPC, SIG("AddBuyItemToListPC", true, "piippb", 'b', ""))
CALL(6, AddSellItemToListPC, SIG("AddSellItemToListPC", true, "piippb", 'b', ""))
CALL(3, AddWantedItemToList, SIG("AddWantedItemToList", true, "ipp", 'v', ""))
CALL(4, AddWantedItemToListPC, SIG("AddWantedItemToListPC", true, "pipp", 'v', ""))
CALL(3, AddItem, SIG("AddItem", true, "pbi", 'b', ""))
CALL(4, AddItem_2, SIG("AddItem", true, "ibii", 'b', ""))
CALL(1, AttachToFrame, SIG("AttachToFrame", true, "p", 'v', ""))
CALL(1, BuyItem, SIG("BuyItem", true, "i", 'v', ""))
CALL0(ConstructActualSpecialInventoryPC, SIG("ConstructActualSpecialInventoryPC", true, "", 'v', ""))
CALL(2, ConstructSpecialShopListPC, SIG("ConstructSpecialShopListPC", true, "Vs", 'p', "CComponent"))
CALL(2, ConstructSubtitles, SIG("ConstructSubtitles", true, "pp", 'v', ""))
CALL(3, ConstructSubtitlesPC, SIG("ConstructSubtitlesPC", true, "ppp", 'v', ""))
CALL0(DeleteComponents, SIG("DeleteComponents", true, "", 'v', ""))
CALL(1, EntryExists, SIG("EntryExists", true, "i", 'b', ""))
CALL(1, GetAllItems, SIG("GetAllItems", true, "V", 'v', ""))
CALL(1, GetCategoryWithIndex, SIG("GetCategoryWithIndex", true, "i", 'p', "CCategory"))
CALL(2, GetCurrentBuyPrice, SIG("GetCurrentBuyPrice", true, "ii", 'i', ""))
CALL(2, GetGlobalIndexFromClassIndex, SIG("GetGlobalIndexFromClassIndex", true, "si", 'i', ""))
CALL0(GetHighlightedItem, SIG("GetHighlightedItem", true, "", 'i', ""))
CALL(1, GetItemInSlotWithIndex, SIG("GetItemInSlotWithIndex", true, "i", 'i', ""))
CALL(1, GetMaxStock, SIG("GetMaxStock", true, "i", 'i', ""))
CALL0(GetName, SIG("GetName", true, "", 'i', ""))
CALL(3, GetPTextEntry, SIG("GetPTextEntry", true, "ib", 'D', ""))
CALL0(GetSelectedCategory, SIG("GetSelectedCategory", true, "", 'p', "CCategory"))
CALL(1, GetStockList, SIG("GetStockList", true, "", 'O', ""))
CALL(1, GetWantedItemsList, SIG("GetWantedItemsList", true, "", 'O', ""))
CALL(1, GetText, SIG("GetText", true, "", 'S', ""))
CALL(1, GetTextInfo, SIG("GetTextInfo", true, "i", 'p', "CDataBankTextEntry"))
CALL0(InitialiseSellableItems, SIG("InitialiseSellableItems", true, "", 'v', ""))
CALL0(IsBuyable, SIG("IsBuyable", false, "i", 'b', ""))
CALL0(IsInvalidCustomTattoo, SIG("IsInvalidCustomTattoo", true, "", 'b', ""))
CALL(2, IsItemAffordable, SIG("IsItemAffordable", true, "ii", 'b', ""))
CALL(1, IsValidStockItem, SIG("IsValidStockItem", true, "i", 'b', ""))
CALL0(PeekPControlledCreature, SIG("PeekPControlledCreature", true, "", 'p', "CThingPlayerCreature"))
CALL(3, RefreshEntriesAmountsAndAvailabilitiesPC, SIG("RefreshEntriesAmountsAndAvailabilitiesPC", true, "pp", 'O', ""))
CALL(1, RemoveAllItemsFromCategory, SIG("RemoveAllItemsFromCategory", true, "i", 'v', ""))
CALL(2, RemoveItem, SIG("RemoveItem", true, "ii", 'v', ""))
CALL(1, ResetInventoryAnim, SIG("ResetInventoryAnim", true, "i", 'v', ""))
CALL(1, SetNumberOfSelectedItemOwned, SIG("SetNumberOfSelectedItemOwned", true, "i", 'v', ""))
CALL0(OnOpenMenus, SIG("OnOpenMenus", false, "", 'v', ""))
CALL0(GetPlayer, SIG("GetPlayer", true, "", 'p', "CPlayer"))
CALL0(GetPHeroInfoScreensManager, SIG("GetPHeroInfoScreensManager", true, "", 'p', "CManagerOfScreens"))
CALL0(GetCurrentScreen, SIG("GetCurrentScreen", true, "", 'p', "CBase"))
CALL(1, SelectScreenOfType, SIG("SelectScreenOfType", true, "i", 'v', ""))
CALL0(OpenInventory, SIG("CTCInventoryBase::OpenInventory", true, "", 'v', ""))
CALL(1, SetInventoryAnimRenderBox, SIG("SetInventoryAnimRenderBox", true, "B", 'v', ""))
CALL(2, ConstructSpecialShopList, SIG("ConstructSpecialShopList", true, "Vs", 'p', "CComponent"))
// Places in class tables.
CALL(1, Enable3DSceneRendering, SIG("Enable3DSceneRendering", true, "b", 'v', ""))
CALL(1, SetPlayerThing, SIG("SetPlayerThing", true, "p", 'v', ""))
CALL0(GetScreenType, SIG("GetScreenType", true, "", 'i', ""))
CALL0(Initialise, SIG("Initialise", true, "", 'v', ""))
CALL(1, ChangeState, SIG("ChangeState", true, "i", 'v', ""))
CALL0(GetChildren, SIG("GetChildren", true, "", 'p', ""))
CALL(1, AddChild, SIG("AddChild", true, "g", 'v', ""))
CALL(1, AddPositionChild, SIG("AddPositionChild", true, "p", 'v', ""))
CALL(1, AddNonScrollingChild, SIG("AddNonScrollingChild", true, "g", 'v', ""))
CALL(1, AddNonScrollingChildDynamically, SIG("AddNonScrollingChildDynamically", true, "g", 'v', ""))
CALL(1, SetDefaultChild, SIG("SetDefaultChild", true, "i", 'v', ""))
CALL(3, SetGainFader, SIG("SetGainFader", true, "iff", 'v', ""))
CALL0(ClearActionParams, SIG("ClearActionParams", true, "", 'v', ""))
CALL(1, SetInventoryTrade, SIG("SetInventoryTrade", true, "p", 'v', ""))
CALL0(GetIsEnabled, SIG("GetIsEnabled", true, "", 'b', ""))
CALL0(GetInventoryShoppingValidity, SIG("GetInventoryShoppingValidity", true, "", 'b', ""))
CALL0(AddCloseInventoryEvent, SIG("AddCloseInventoryEvent", true, "", 'v', ""))
CALL(2, RemoveItemFromInventory, SIG("RemoveItemFromInventory", true, "ii", 'v', ""))
template<int N> struct TrapAt { static void __fastcall Hit(D self, D) { Object* o = Find(self); printf("%s: place %d of a class table has no stand-in, on %s, after %s\n", ROW, N, o ? o->name : "?", g_log + (g_len > 600 ? g_len - 600 : 0)); exit(3); } };
template<int N> struct Traps { static void Set(void** t, int n) { Traps<N - 1>::Set(t, n); if (N - 1 < n) t[N - 1] = (void*)&TrapAt<N - 1>::Hit; } };
template<> struct Traps<0> { static void Set(void**, int) { } };
static void* t_Second[8]; static void* t_Engine[80];   // the second base of the screen, and the 3D engine
static void Tables()
{
    Traps<190>::Set(t_CComponent, 190); Traps<24>::Set(t_Def, 24); Traps<60>::Set(t_Manager, 48); Traps<4>::Set(t_Observer, 4); Traps<60>::Set(t_Sound, 60); Traps<100>::Set(t_CTCInventoryBaseX, 90); Traps<8>::Set(t_Second, 8); Traps<80>::Set(t_Engine, 80); Traps<4>::Set(t_HeroScreen, 4); void** c = t_CComponent; t_Second[3] = (void*)IsInventoryScreen; t_Engine[76] = (void*)Enable3DSceneRendering; t_HeroScreen[2] = (void*)GetScreenType; t_Manager[26] = (void*)SetPlayerThing;
    t_Def[0] = t_Def[1] = (void*)EndDef; t_Def[14] = (void*)SubDef; t_Observer[3] = (void*)ObserveEvent; t_Manager[0] = (void*)SetEvent; t_Manager[23] = (void*)SetInventoryTrade; t_Manager[29] = (void*)ClearActionParams; t_Sound[46] = (void*)SetGainFader;
    c[0] = (void*)EndObject; c[3] = (void*)FindChild; c[9] = (void*)FindFirstChildOfType; c[43] = (void*)Initialise; c[48] = (void*)ChangeState; c[53] = (void*)GetChildren; c[59] = (void*)AddChild; c[60] = (void*)AddChildDynamically; c[62] = (void*)SetDeletion; c[83] = (void*)SetName; c[84] = (void*)GetNameOf; c[93] = (void*)MakeUnavailableDynamically; c[95] = (void*)MakeAvailableDynamically; c[124] = (void*)AddPositionChild;
    memcpy(t_CList, c, sizeof t_CList); memcpy(t_CViewport, c, sizeof t_CViewport); c[142] = (void*)GetValue; c[144] = (void*)SetValue; t_CList[145] = (void*)AddNonScrollingChild; t_CList[146] = (void*)AddNonScrollingChildDynamically; t_CList[156] = (void*)InitialiseOffsets; t_CList[158] = (void*)SetDefaultChild; t_CViewport[142] = (void*)AddFakeChild;
    t_CTCInventoryBaseX[79] = (void*)RemoveItemFromInventory; t_CTCInventoryBaseX[81] = (void*)AddItemToInventory;
}
