# --- the inventory of the experience screen
CI='NInventory::CTCInventoryBase::'
t('004d2a14','one object of 0x14 bytes is asked for and built on the thing; no memory gives 0','''
    static long memory[8]; g_memory = memory; CHECK((void*)CTCSimpleAppearanceMorph::Alloc(*(CThing*)0x44) == memory); WAS 'n', 0x14); WAS 'c', (long)memory, 0x44); END;
    g_memory = 0; CHECK(CTCSimpleAppearanceMorph::Alloc(*(CThing*)0x44) == 0); WAS 'n', 0x14); END;
''',{'operator new':"{ Did('n', a0); return g_memory; }",'CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph':"{ Did('c', (long)this, (long)&a0); }"},pre='static long* g_memory;\n')
t('0056e59b','the state is stored and the layout is updated after it','''
    static long ui[0x100]; memset(ui, 0x55, sizeof ui); FILL; ((CTCInventoryExperience*)ui)->CTCInventoryExperience::SetInventorySelectionState((NInventory::CTCInventoryBase::EInventorySelectionState)2);
    WAS 'u', (long)ui, 2); END; for (int i = 0; i < 0x100; ++i) CHECK(ui[i] == (i == 7 ? 2 : 0x55555555));
''',{CI+'UpdateLayout':"{ Did('u', (long)this, ((long*)this)[7]); }"},bases={'CTCInventoryExperience':'public NInventory::CTCInventoryBase'})
CAT={CI+'GetSelectedCategory':"{ Did('s', (long)this); return g_category; }",'NInventory::CCategory::GetCategoryIdentifier':"{ Did('i', (long)this); return g_identifier; }"}
CATP='namespace NInventory { class CCategory; enum EInventoryCategoryIdentifier { }; }\nstatic NInventory::CCategory* g_category; static NInventory::EInventoryCategoryIdentifier g_identifier;\n'
EXB={'CTCInventoryExperience':'public NInventory::CTCInventoryBase'}
NOE=(('namespace NInventory { enum EInventoryCategoryIdentifier { }; }\n',''),)
t('0056e674','the entry with the category and the button is found; without a category the search is for 0; without an entry the word behind the table is read','''
    int i; for (i = 0; i < 20; ++i) { g_TrainableAbilityTable[i].Result = 100 + i; g_TrainableAbilityTable[i].Category = i / 4; g_TrainableAbilityTable[i].Button = i % 4; } g_TrainableAbilityTable[20].Result = 777;
    CTCInventoryExperience* ui = (CTCInventoryExperience*)0x1000; g_category = (NInventory::CCategory*)0x2000;
    for (i = 0; i < 20; ++i) { g_identifier = (NInventory::EInventoryCategoryIdentifier)(i / 4); CHECK(ui->GetHeroTrainableAbilityType(i % 4) == 100 + i); WAS 's', 0x1000); WAS 'i', 0x2000); END; }
    CHECK(ui->GetHeroTrainableAbilityType(4) == 777); g_identifier = (NInventory::EInventoryCategoryIdentifier)5; CHECK(ui->GetHeroTrainableAbilityType(0) == 777); g_read = 4; END;
    g_category = 0; CHECK(ui->GetHeroTrainableAbilityType(3) == 103); WAS 's', 0x1000); END;
''',CAT,bases=EXB,pre=CATP,sub=NOE+(('struct STrainableEntry;','struct STrainableEntry { long Result, Category, Button; };'),('STrainableEntry * g_TrainableAbilityTable;','STrainableEntry g_TrainableAbilityTable[21];')))
t('00572636','the stat for the categories 1 and 2, for 3 to 5 the ability when the pointer stands on one, nothing for the others and without a category','''
    static long ui[0x80]; int i, k; memset(ui, 0x55, sizeof ui);
    for (k = 0; k < 3; ++k) for (i = -1; i < 8; ++i) {
        ui[0x6e] = ui[0x70] = !k; ui[0x6f] = k == 2 ? 0x100 : k; g_category = (NInventory::CCategory*)0x2000; g_identifier = (NInventory::EInventoryCategoryIdentifier)i; FILL; ((CTCInventoryExperience*)ui)->ProcessExperienceAction();
        WAS 's', (long)ui); WAS 'i', 0x2000); if (i == 1 || i == 2 || i >= 3 && i <= 5 && !k) WAS 'S', (long)ui); else if (i >= 3 && i <= 5) WAS 'A', (long)ui); END;
    }
    g_category = 0; FILL; ((CTCInventoryExperience*)ui)->ProcessExperienceAction(); WAS 's', (long)ui); END;
''',dict(CAT,**{'CTCInventoryExperience::UpdateExperienceSpendStat':"{ Did('S', (long)this); }",'CTCInventoryExperience::UpdateExperienceSpendAbility':"{ Did('A', (long)this); }"}),bases=EXB,pre=CATP,sub=NOE)
t('00581cfd','the bank index of the graphic of the item in the slot, 0 for an empty slot','''
    static long ui[0x80]; long items[4] = { 0, 55, -3, 1 }; ui[0x54] = 0x10; ui[0x55] = (long)items; ui[0x56] = (long)(items + 4); CTCInventory* i = (CTCInventory*)ui;
    CHECK(i->GetContextSensitiveItemGraphicIndex(0) == 0); CHECK(i->GetContextSensitiveItemGraphicIndex(2) == 0); END;
    CHECK(i->GetContextSensitiveItemGraphicIndex(1) == 0x700 + 55); WAS 'g', 55); END; CHECK(i->GetContextSensitiveItemGraphicIndex(3) == 0x701); WAS 'g', 1); END;
''',{'CTCInventoryItem::GetEngineGraphic':"{ Did('g', a0); CEngineGraphic g; memset(&g, 0x33, sizeof g); *(long*)g.Bytes = 0x700 + a0; return g; }"},data={'CEngineGraphic':'char Bytes[14]; CEngineGraphic() { } CEngineGraphic(const CEngineGraphic& o) { memcpy(this, &o, sizeof o); }'})
t('00581d4e','the slot of the item, the first of two; -1 when it is not there or the list is empty','''
    static long ui[0x80]; long items[5] = { 7, 9, 7, 11, 13 }; ui[0x54] = 0x10; ui[0x55] = (long)items; ui[0x56] = (long)(items + 4); ui[0x57] = (long)(items + 5); CTCInventory* i = (CTCInventory*)ui;
    CHECK(i->GetContextSensitiveItemButtonIndex(7) == 0); CHECK(i->GetContextSensitiveItemButtonIndex(9) == 1); CHECK(i->GetContextSensitiveItemButtonIndex(11) == 3); CHECK(i->GetContextSensitiveItemButtonIndex(13) == -1);
    ui[0x56] = (long)items; CHECK(i->GetContextSensitiveItemButtonIndex(7) == -1);
''')
# --- templates of the inventory
PCC='std::pair<class CCharString, class CCharString>'
t('0059330e','a new node of 0x10 bytes carries the pair, built from the value','''
    typedef std::list<std::pair<CCharString, CCharString> > L; long value[2]; long list[1] = { 0x55 }; long* node = (long*)((L*)list)->_M_create_node(*(std::pair<CCharString, CCharString>*)value);
    CHECK(node != 0 && list[0] == 0x55); WAS 'p', (long)(node + 2), (long)value); WAS 'p', (long)(node + 3), (long)(value + 1)); END; free(node);
''',{'CCharString::CCharString':"{ Did('p', (long)this, (long)&a0); }"})
t('0059332f','a new node of 0x10 bytes carries both pointers','''
    typedef std::pair<NUISystem::CComponent*, NUISystem::CComponent*> P; long value[2] = { 0x44, 0x48 }; long list[1] = { 0x55 }; long* node = (long*)((std::list<P>*)list)->_M_create_node(*(P*)value);
    CHECK(node && node[2] == 0x44 && node[3] == 0x48 && list[0] == 0x55 && value[0] == 0x44); value[0] = 0x54; long* other = (long*)((std::list<P>*)list)->_M_create_node(*(P*)value); CHECK(other != node && other[2] == 0x54 && node[2] == 0x44); free(node); free(other);
''')
t('005949c3','the value of the key; an absent key is inserted with 0 at the place that the lower bound gave','''
    typedef std::map<long, NUISystem::CComponent*, std::less<long>, std::allocator<std::pair<long const, NUISystem::CComponent*> > > M; long head[8], node[8], made[8]; long map[3] = { (long)head, 1, 0 }; node[4] = 40; node[5] = 0x777; g_bound = node; g_made = made; long key = 40;
    CHECK((void*)&(*(M*)map)[key] == node + 5); WAS 'l', (long)map, 40); END; key = 39; CHECK((void*)&(*(M*)map)[key] == made + 5); WAS 'l', (long)map, 39); WAS 'i', (long)node, 39, 0); END;
    key = -7; CHECK((void*)&(*(M*)map)[key] == made + 5); g_read = 2; END; key = 41; CHECK((void*)&(*(M*)map)[key] == node + 5); g_read = 1; END;   // a key above the found node cannot come: only the lower side is asked
    g_bound = head; head[4] = -100; key = 40; CHECK((void*)&(*(M*)map)[key] == made + 5); WAS 'l', (long)map, 40); WAS 'i', (long)head, 40, 0); END; CHECK(node[5] == 0x777);
''',{'std::_Rb_tree::_M_lower_bound':"{ Did('l', (long)this, a0); return (std::_Rb_tree_node<std::pair<long const, NUISystem::CComponent *> >*)g_bound; }",
 'std::_Rb_tree::insert_unique':"{ Did('i', (long)a0.Node, ((const long*)&a1)[0], ((const long*)&a1)[1]); return std::_Rb_tree_iterator<std::pair<long const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<long const, NUISystem::CComponent *> > >(g_made); }"},
 {'std::_Rb_tree_iterator<struct std::pair<long const, class NUISystem::CComponent *>, struct std::_Nonconst_traits<struct std::pair<long const, class NUISystem::CComponent *>>>':'void* Node; _Rb_tree_iterator(void* node) : Node(node) { }'},pre='static long* g_bound; static long* g_made;\n')
def find(r,V):
    t(r,'the node of the key in a tree of three; a key beside it, below or above all gives the head','''
    typedef NUISystem::CComponent* K; typedef std::pair<K const, %s> P; typedef std::_Rb_tree<K, P, std::_Select1st<P>, std::less<K>, std::allocator<P> > T; long head[8], n[3][8]; memset(n, 0, sizeof n); long tree[3] = { (long)head, 3, 0 };
    head[1] = (long)n[1]; head[2] = (long)n[0]; head[3] = (long)n[2]; head[4] = 0; n[1][2] = (long)n[0]; n[1][3] = (long)n[2]; n[0][4] = 0x100; n[1][4] = 0x200; n[2][4] = 0x90000000; K key;
    for (int i = 0; i < 3; ++i) for (int d = -1; d < 2; ++d) { key = (K)(n[i][4] + d); CHECK((void*)((const T*)tree)->_M_find<K>(key) == (d ? head : n[i])); }
    key = 0; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head); key = (K)0xffffffff; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head); head[1] = 0; key = (K)0x200; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head); key = 0; CHECK((void*)((const T*)tree)->_M_find<K>(key) == head);
'''%V)
find('005b1a43','NUISystem::CList*'); find('005b1a8d','std::pair<CWideString, long> ')
def findif(r,E,pred,n):
    t(r,'the first element whose index fits, for every length up to 11; the end when there is none; nothing behind the end is read as a hit',f'''
    typedef {E} E; long v[12][{n}]; int i, len; for (i = 0; i < 12; ++i) for (int k = 0; k < {n}; ++k) v[i][k] = k ? 7 : 100 + i; const std::random_access_iterator_tag& tag = *(std::random_access_iterator_tag*)0; {pred} p;
    for (len = 0; len < 12; ++len) for (i = 0; i < 12; ++i) {{ p.v = 100 + i; CHECK((void*)std::__find_if<E*, {pred}>((E*)v, (E*)(v + len), p, tag) == v + (i < len ? i : len)); }}
    p.v = 7; CHECK((void*)std::__find_if<E*, {pred}>((E*)v, (E*)(v + 11), p, tag) == v + 11); v[9][0] = 104; p.v = 104; CHECK((void*)std::__find_if<E*, {pred}>((E*)v, (E*)(v + 11), p, tag) == v + 4);
''')
findif('005ba23a','NGraphicAppearance::CMeshInfo','CIsMeshInfoWithIndex',3); findif('005ba2a3','std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>','CIsMeshAndMorphInfoWithIndex',6)
t('005bbdcc','the store of every vector is freed, first to last; an empty range does nothing','''
    typedef std::vector<std::pair<long, long> > V; void* a = malloc(8); void* b = malloc(8); long v[4][3] = { { (long)a, (long)a + 8, (long)a + 8 }, { 0, 0, 0 }, { (long)b, (long)b + 8, (long)b + 8 }, { 0x10, 0x18, 0x18 } }; const std::__false_type& tag = *(std::__false_type*)0;
    FILL; std::__destroy_aux<V*>((V*)v, (V*)v, tag); END; FILL; std::__destroy_aux<V*>((V*)v, (V*)(v + 3), tag); WAS 'f', (long)a); WAS 'f', (long)b); END;
''',D,pre='extern "C" void __cdecl free(void* p) { Did(\'f\', (long)p); }\n') 
MP='std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>'
# the address of the row is read out of the code of a delete: only so it can be called without the flag too
FIND=lambda T:'static void Kill(%s* p) { delete p; }\ntypedef void* (__fastcall* TDelete)(void*, int, unsigned);\nstatic TDelete Address() { unsigned char* b = (unsigned char*)Kill; if (*b == 0xe9) b += 5 + *(long*)(b + 1); while (b[0] != 0x6a || b[1] != 1) ++b; while (*b != 0xe8) ++b; return (TDelete)(b + 5 + *(long*)(b + 1)); }\n'%T
t('005bc277','the morph set at +0x0c is destroyed first, the memory is freed for bit 0 of the flag only, the place comes back','''
    long p[8]; TDelete row = Address(); CHECK(row(p, 0, 0) == p); WAS 'v', (long)(p + 3)); END; CHECK(row(p, 0, 1) == p); WAS 'v', (long)(p + 3)); WAS 'd', (long)p); END; CHECK(row(p, 0, 2) == p); WAS 'v', (long)(p + 3)); END; CHECK(row(p, 0, 3) == p); WAS 'v', (long)(p + 3)); WAS 'd', (long)p); END;
''',dict(D,**{'std::vector::~vector':"{ Did('v', (long)this); }"}),post=FIND(MP))
IV='NInventory::'
t('005bc58b','nothing is touched','''
    long ui[16]; memset(ui, 0x55, sizeof ui); FILL; ((NInventory::CTCInventoryBase*)ui)->UpdateLayout(); for (int i = 0; i < 16; ++i) CHECK(ui[i] == 0x55555555); END;
''')
t('005bccf1','every category of 0x2c bytes loses its selected item and gets the highlight on the first slot','''
    long c[4][11], ui[16]; memset(c, 0x55, sizeof c); memset(ui, 0x55, sizeof ui); ui[8] = (long)c; ui[9] = (long)(c + 3); FILL; ((NInventory::CTCInventoryBase*)ui)->DeselectAll();
    for (int i = 0; i < 4; ++i) for (int k = 0; k < 11; ++k) CHECK(c[i][k] == (i < 3 && k == 8 ? -1 : i < 3 && k == 9 ? 0 : 0x55555555)); ui[8] = ui[9]; FILL; ((NInventory::CTCInventoryBase*)ui)->DeselectAll(); CHECK(c[3][8] == 0x55555555);
''')
CAC='''    long items[6][5], c[12]; static long def[0x20]; memset(items, 0x55, sizeof items); memset(c, 0x55, sizeof c); int i; for (i = 0; i < 6; ++i) items[i][1] = 0; c[2] = (long)items; c[3] = (long)(items + 5); c[4] = (long)(items + 6); c[5] = (long)def; def[0] = (long)g_counted; def[1] = 1;
    NInventory::CCategory& x = *(NInventory::CCategory*)c;
'''
t('005bcf61','the next slot with items behind the index; with the flag of the def the search goes round up to the index itself; the reference to the def is taken and given back',CAC+'''
    ((char*)def)[0x46] = 0; ((char*)def)[0x45] = ((char*)def)[0x47] = 1; items[1][1] = 1; items[3][1] = 2; items[5][1] = 9; CHECK(x.GetNextOccupiedSlot(0) == 1); CHECK(x.GetNextOccupiedSlot(-1) == 1); CHECK(x.GetNextOccupiedSlot(1) == 3); END; CHECK(x.GetNextOccupiedSlot(3) == 3); CHECK(x.GetNextOccupiedSlot(4) == 4); END;
    ((char*)def)[0x46] = 1; ((char*)def)[0x45] = ((char*)def)[0x47] = 0; CHECK(x.GetNextOccupiedSlot(3) == 1); CHECK(x.GetNextOccupiedSlot(4) == 1); items[1][1] = 0; CHECK(x.GetNextOccupiedSlot(4) == 3); CHECK(x.GetNextOccupiedSlot(3) == 3); items[3][1] = 0; CHECK(x.GetNextOccupiedSlot(4) == 4); items[4][1] = 1; CHECK(x.GetNextOccupiedSlot(4) == 4);
    for (i = 0; i < 4; ++i) { items[i][1] = 0; } CHECK(x.GetNextOccupiedSlot(0) == 4); CHECK(x.GetNextOccupiedSlot(2) == 4); items[4][1] = 0; items[5][1] = 1; CHECK(x.GetNextOccupiedSlot(0) == 0); items[0][1] = 5; CHECK(x.GetNextOccupiedSlot(4) == 0); CHECK(def[1] == 1); END; def[1] = 0; CHECK(x.GetNextOccupiedSlot(4) == 0); WAS 'r', (long)def); END; CHECK(def[1] == 0);
''')
t('005bdac5','the name of the thing when there is one, else the text of the def, else the empty name; a text number of 0 counts as none','''
    long c[12]; memset(c, 0x55, sizeof c); static long def[0x20]; c[5] = (long)def; def[0] = (long)g_counted; def[1] = 1; def[0x12] = 0x99; def[0x11] = def[0x13] = 0; static void* table[0x60]; table[0x4c] = (void*)Name; long inventory[2] = { (long)table, 0 }; c[6] = (long)inventory;
    NInventory::CCategory& x = *(NInventory::CCategory*)c; g_item = 0; x.GetCategoryName(); WAS 'g', (long)c); WAS 't', (long)inventory, 0x99); END; CHECK(def[1] == 1); def[1] = 0; FILL; x.GetCategoryName(); WAS 'g', (long)c); WAS 'r', (long)def); WAS 't', (long)inventory, 0x99); WAS 'r', (long)def); END;
    def[1] = 1; def[0x12] = 0; def[0x11] = def[0x13] = 5; FILL; x.GetCategoryName(); WAS 'g', (long)c); WAS 'c', (long)&CWideString::NullString); END; g_item = (CBaseObject*)0x44; FILL; x.GetCategoryName(); WAS 'g', (long)c); WAS 'g', (long)c); WAS 'n', (long)inventory, 0x44); END; CHECK(def[1] == 1);
''',{'CBaseIntelligentPointer::GetPItem':"{ Did('g', (long)this); return g_item; }",'CWideString::CWideString':"{ Did('c', (long)&a0); }",IV+'CTCInventoryBase::GetInventoryText':"{ Did('t', (long)this, a0); return CWideString(); }"},
 {'CWideString':'CWideString() { } ~CWideString() { }'},pre='class CBaseObject; static CBaseObject* g_item;\nstatic void* __fastcall Name(void* self, int, void* result, void* thing) { Did(\'n\', (long)self, (long)thing); return result; }\n')
t('005bdb68','the name of the category at the index goes to the given name, the temporary is destroyed','''
    long c[4][11], ui[16], name = 0; ui[8] = (long)c; ui[9] = (long)(c + 4); FILL; ((const NInventory::CTCInventoryBase*)ui)->GetCategoryNameWithIndex(2, *(CWideString*)&name); WAS 'n', (long)c[2]); WAS '=', (long)&name, 0x77); WAS '~', 0x77); END;
    FILL; ((const NInventory::CTCInventoryBase*)ui)->GetCategoryNameWithIndex(0, *(CWideString*)&name); WAS 'n', (long)c[0]); WAS '=', (long)&name, 0x77); WAS '~', 0x77); END;
''',{'CWideString::~CWideString':"{ Did('~', v); }",'CWideString::operator=':"{ Did('=', (long)this, a0.v); return *this; }",IV+'CCategory::GetCategoryName':"{ Did('n', (long)this); return CWideString(0x77); }"},{'CWideString':'long v; CWideString(int value) : v(value) { }'})
t('005bf24a','one item goes; an emptied slot clears the selection and the highlight; the highlight moves on only when its slot is empty and the def does not select empty slots',CAC+'''
    items[2][1] = 2; c[8] = 2; c[9] = 2; ((char*)def)[0x45] = 0; ((char*)def)[0x44] = ((char*)def)[0x46] = 1; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); END; CHECK(c[8] == 2 && c[9] == 2 && items[2][1] == 1 && def[1] == 1);
    FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); WAS 'N', (long)c, 0); END; CHECK(c[8] == -1 && c[9] == 33 && def[1] == 1);
    items[2][1] = 1; items[0][1] = 4; c[8] = 2; c[9] = 1; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); END; CHECK(c[8] == -1 && c[9] == 0);
    items[2][1] = 5; c[8] = 2; c[9] = 3; def[1] = 0; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); WAS 'r', (long)def); WAS 'N', (long)c, 3); END; CHECK(c[8] == 2 && c[9] == 33); c[9] = 3; def[1] = 1;
    ((char*)def)[0x45] = 1; ((char*)def)[0x44] = ((char*)def)[0x46] = 0; FILL; x.RemoveSelectedItem(); WAS 'R', (long)items[2], 1); END; CHECK(c[9] == 3);
''',{IV+'CCategory::GetNextOccupiedSlot':"{ Did('N', (long)this, a0); return 33; }",IV+'CItem::RemoveItem':"{ Did('R', (long)this, a0); ((long*)this)[1] -= a0; }"})
t('005cc6c0','context, text and a copy of the value are handed on','''
    long value = 0x1234; FILL; ((CPersistTraits<long>*)0x10)->TransferOut(*(CPersistContext*)0x20, *(CCharString*)0x30, value); WAS 't', 0x20, 0x30, 0x1234); END; CHECK(value == 0x1234); value = -5; FILL; ((CPersistTraits<long>*)0x10)->TransferOut(*(CPersistContext*)0x24, *(CCharString*)0x34, value); WAS 't', 0x24, 0x34, -5); END;
''',{'CPersistTraitsSLONG::TransferOut':"{ Did('t', (long)&a0, (long)&a1, a2); }"})
TXD={'CCharString':'long v; static int Live; CCharString(long value, int) : v(value) { ++Live; } CCharString(const CCharString& o) : v(o.v) { ++Live; }','CWideString':'long v; CWideString(int value, int) : v(value) { }'}
TXB={'CCharString::CCharString':"{ v = (long)a0; ++Live; if (a1 != -1) ++g_bad; }",'CCharString::~CCharString':"{ --Live; }",'operator+':"{ if (strcmp((char*)a0.v, \"TEXT_GUI_STATS_LABEL_\")) ++g_bad; return CCharString(a1.v, 0); }",
 'NGameText::CDataBank::GetTextBySymbol':"{ if ((long)this != 0x4400) ++g_bad; strcpy(g_text, (char*)a0.v); return CWideString(1, 0); }",'CWideString::CWideString':"{ v = 2; wcscpy(g_wide, a0); }"}
TXP='static char g_text[64]; static wchar_t g_wide[64];\n'
t('005cc862','the five bands with their edges on both sides, and the text for a value that is no number','''
    static long game[8]; game[5] = 0x4400; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; struct { double From; const char* Name; } bands[5] = { { -1000, "FATNESS1" }, { 0.2, "FATNESS2" }, { 0.4, "FATNESS3" }, { 0.6, "FATNESS4" }, { 0.8, "FATNESS5" } };
    for (int i = 0; i < 5; ++i) for (int k = 0; k < 3; ++k) {
        float f = (float)bands[i].From; if (f < bands[i].From) ++*(long*)&f; if (k == 1) { if (i == 4) f = 1000; else { f = (float)bands[i + 1].From; if (f >= bands[i + 1].From) --*(long*)&f; } } if (k == 2) f = (float)(bands[i].From + 0.1);
        g_text[0] = 0; CWideString s = ((CTCInventoryStats*)0x10)->GetFatnessAsString(f); CHECK(s.v == 1 && !strcmp(g_text, bands[i].Name)); CHECK(CCharString::Live == 0);
    }
    long nan = 0x7fc00000; CWideString s = ((CTCInventoryStats*)0x10)->GetFatnessAsString(*(float*)&nan); CHECK(s.v == 2 && !wcscmp(g_wide, L"Unbelievably Fat")); CHECK(CCharString::Live == 0);
''',TXB,TXD,pre=TXP,post='int CCharString::Live;\n')
GR='VILLAGERS GUARDS BANDITS BALVERINES WHITEBALVERINES HOBBES HOBBES SCREAMERS WASPS SCORPIONS UNDEAD UNDEAD RIVALHEROES NYMPHS MINIONS EARTHTROLLS ROCKTROLLS DRAGONS BEETLES SCORPIONKINGS KRAKEN OTHER WASPQUEENS FAMILYMEMBERS BIRDS ICETROLL SUMMONER OTHER OTHER OTHER OTHER OTHER'.split()
t('005cc9ad','every single bit has its text; of several bits the first in the order of the function; no bit gives the last text','''
    static long game[8]; game[5] = 0x4400; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; int i; static const char* const names[33] = { %s, "CROTHER" };
    for (i = 0; i < 33; ++i) { unsigned long groups = i < 32 ? 1ul << i : 0; g_text[0] = 0; CWideString s = ((CTCInventoryStats*)0x10)->GetCreatureGroupAsString(groups); CHECK(s.v == 1 && !strcmp(g_text, names[i])); CHECK(CCharString::Live == 0); if (strcmp(g_text, names[i])) printf("%%d %%s\\n", i, g_text); }
    for (i = 0; i < 27; ++i) { if (i == 21) continue; ((CTCInventoryStats*)0x10)->GetCreatureGroupAsString(0xffffffff << i); CHECK(!strcmp(g_text, names[i == 25 ? 26 : i])); }
'''%', '.join('"CR%s"'%x for x in GR),{k:v for k,v in TXB.items() if k!='CWideString::CWideString'},TXD,pre=TXP,post='int CCharString::Live;\n')
