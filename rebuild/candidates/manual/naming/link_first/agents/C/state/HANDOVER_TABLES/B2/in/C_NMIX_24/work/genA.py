IPD='CIntelligentPointer<class CThingObject>'
IP={'CBaseIntelligentPointer::CBaseIntelligentPointer':"{ Did('b', (long)this); g_base = *(long*)this; }",'CBaseIntelligentPointer::GetPItem':"{ Did('g', (long)this); return (CBaseObject*)((long*)this)[1]; }",'CBaseIntelligentPointer::SetPItem':"{ Did('s', (long)this, (long)a0); ((long*)this)[1] = (long)a0; }",'CBaseIntelligentPointer::~CBaseIntelligentPointer':"{ Did('~', (long)this); }",'operator delete':"{ Did('d', (long)a0); }"}
IPQ={'CBaseIntelligentPointer::GetPItem':"{ return (CBaseObject*)((long*)this)[1]; }"}
PB='static long g_base;\n'
def EXT(*n): return 'class CCharString; '+' '.join('extern const CCharString %s;'%x for x in n)+'\n'
CS={'CCharString':'long v; CCharString() : v(0) { }'}
VT='static int g_slot;\ntemplate <int N> struct Slots { static void Fill(void** t) { t[N] = 0; } };\n'
# a definition as the callee hands it over: counted at +4, Delete is slot 1
DEFP='''static void __fastcall DeleteDef(void* self, int) { Did('D', (long)self); }
static void* g_deftable[2] = { 0, (void*)DeleteDef };
'''
DP={'CDefPointer<class CSimBuildingDef const>':'const CSimBuildingDef* Object; CDefPointer(void* p) : Object((const CSimBuildingDef*)p) { } CDefPointer(const CDefPointer& other) : Object(other.Object) { }'}
PK={'CThingBuilding::PeekPSimDefinition':"{ long* def = (long*)((long*)this)[1]; Did('p', (long)this); if (def) ++def[1]; return CDefPointer<const CSimBuildingDef>(def); }"}
t('0043e060','n words get the value, the end comes back, nothing behind it is touched','''
    float v[4] = { 1, 2, 3, 4 }, x = 7.5f; CHECK(std::fill_n<float*, unsigned int, float>(v, 3u, x) == v + 3); CHECK(v[0] == 7.5f && v[1] == 7.5f && v[2] == 7.5f && v[3] == 4); x = 1; CHECK(std::fill_n<float*, unsigned int, float>(v, 0u, x) == v && v[0] == 7.5f);
''')
t('004773f1','the base, the class table, then the two vectors at +0x3C and +0x48 are copied','''
    long to[0x54 / 4], from[0x54 / 4]; memset(to, 0x55, sizeof to); memset(from, 0, sizeof from);
    CHECK((void*)new (to) CEngineLocalDetailLayerDef(*(CEngineLocalDetailLayerDef*)from) == to); WAS 'b', (long)to, (long)from); WAS 'f', (long)to + 0x3c, (long)from + 0x3c); WAS 'o', (long)to + 0x48, (long)from + 0x48); END;
    CHECK(to[0] != 0x55555555 && to[0] != g_base && to[1] == 0x55555555 && to[0xe] == 0x55555555);
''',{'CParentDefClassBase::CParentDefClassBase':"{ Did('b', (long)this, (long)&a0); g_base = *(long*)this; }",'public: __thiscall std::vector<float, class std::allocator<float>>::vector<float, class std::allocator<float>>(class std::vector<float, class std::allocator<float>> const &)':'','std::vector<float, class std::allocator<float>>::vector<float, class std::allocator<float>>':"{ Did('f', (long)this, (long)&a0); }",'std::vector<class CEngineLocalDetailObjectDef, class std::allocator<class CEngineLocalDetailObjectDef>>::vector<class CEngineLocalDetailObjectDef, class std::allocator<class CEngineLocalDetailObjectDef>>':"{ Did('o', (long)this, (long)&a0); }"},pre=PB,first=('CDefClassBase','CParentDefClassBase'))
t('00477428','room for as many elements, then the elements are copied and the end is kept','''
    float data[4]; long from[3] = { (long)data, (long)(data + 3), (long)(data + 4) }, to[3] = { 0, 0, 0 };
    CHECK((void*)new (to) std::vector<float>(*(std::vector<float>*)from) == to); WAS 'b', (long)to, 3); WAS 'c', (long)data, (long)(data + 3), 0x5000); END; CHECK(to[0] == 0x5000 && to[1] == 0x500c && to[2] == 0);
''',{'std::_Vector_base::_Vector_base':"{ Did('b', (long)this, a0); ((long*)this)[0] = 0x5000; }",'std::__uninitialized_copy':"{ Did('c', (long)a0, (long)a1, (long)a2); return (float*)0x500c; }"})
t('00512410','more living spaces first; a building without a definition is never larger; every handle is given back',DEFP and '''
    static long def[2][0x12]; long a[2] = { 0, (long)def[0] }, b[2] = { 0, (long)def[1] }; CIsHouseLargerThan f; const CThingBuilding* x = (const CThingBuilding*)a; const CThingBuilding* y = (const CThingBuilding*)b;
    def[0][0] = def[1][0] = (long)g_deftable; def[0][1] = def[1][1] = 1; def[0][0x11] = 5; def[1][0x11] = 4; CHECK(f(x, y)); CHECK(!f(y, x)); static long far_[0x80]; long* z = (long*)((long)far_ + 0xff & ~0xffL); z[1] = a[1]; x = (const CThingBuilding*)z; CHECK(f(x, y)); x = (const CThingBuilding*)a;   // a building at an address that ends in 00: the place of the argument is used again
    def[1][0x11] = 5; CHECK(!f(x, y)); CHECK(def[0][1] == 1 && def[1][1] == 1); g_did = 0;
    f(x, y); WAS 'p', (long)a); WAS 'p', (long)b); WAS 'p', (long)a); WAS 'p', (long)b); END;
    a[1] = 0; CHECK(!f(x, y)); WAS 'p', (long)a); END; CHECK(!f(y, x)); WAS 'p', (long)b); WAS 'p', (long)a); END; CHECK(def[1][1] == 1);
    a[1] = (long)def[0]; def[0][1] = 0; def[0][0x11] = -9; CHECK(f(y, x)); int n = 0; for (int i = 0; i < g_did; ++i) n += g_calls[i].What == 'D' && g_calls[i].A[0] == (long)def[0]; CHECK(n == 2 && def[0][1] == 0); g_did = 0; CHECK(!f(x, y)); n = 0; for (int k = 0; k < g_did; ++k) n += g_calls[k].What == 'D' && g_calls[k].A[0] == (long)def[0]; CHECK(n == 2 && def[0][1] == 0);
''',PK,DP,pre=DEFP)
CT='''
    long m[3] = { 1, 2, 0x55 }; long from[2] = { 0, 0x1234 }; (void)from; g_base = 0;
    CHECK((void*)new (m) CIntelligentPointer<CThingObject>%s == m); WAS 'b', (long)m); %s END; CHECK(m[0] != 1 && m[0] != g_base && m[1] == %s && m[2] == 0x55);
    // the table is that of the class: its slot 0 destroys and, asked for it, gives the memory back
    ((void (__thiscall*)(void*, unsigned))0, 0); (*(CBaseIntelligentPointer*)m).~CBaseIntelligentPointer(); WAS '~', (long)m); END;
'''
CT=CT.replace("    ((void (__thiscall*)(void*, unsigned))0, 0); (*(CBaseIntelligentPointer*)m).~CBaseIntelligentPointer(); WAS '~', (long)m); END;\n","    delete (CBaseIntelligentPointer*)m; WAS '~', (long)m); WAS 'd', (long)m); END;\n")
t('0065d795','the base, the table of the class, then the item of the other pointer',CT%('(*(CIntelligentPointer<CThingObject>*)from)',"WAS 'g', (long)from); WAS 's', (long)m, 0x1234);",'0x1234'),IP,pre=PB)
t('0065e133','the base, the table of the class, then the item',CT%('((CThingObject*)0x4321)',"WAS 's', (long)m, 0x4321);",'0x4321'),IP,pre=PB)
t('00717f90','the base and the table of the class',CT%('',"",'2'),IP,pre=PB)
LT='std::list<CIntelligentPointer<CThingBuilding>, std::allocator<CIntelligentPointer<CThingBuilding> > >'
CP={'CIntelligentPointer::CIntelligentPointer':"{ Did('c', (long)this, (long)&a0); ((long*)this)[0] = 7; }"}
t('0065f317','a new node with a copy of the value behind its two links',f'''
    long self = 0; long* node = (long*)(({LT}*)&self)->_M_create_node(*(CIntelligentPointer<CThingBuilding>*)0x20); CHECK(node != 0); WAS 'c', (long)(node + 2), 0x20); END; CHECK(node[2] == 7); free(node);
''',CP)
IT='std::_List_iterator<class CIntelligentPointer<class CThingBuilding>, struct std::_Nonconst_traits<class CIntelligentPointer<class CThingBuilding>>>'
t('0065fcca','the new node stands before the given one and comes back',f'''
    long head[4], self = (long)head; head[0] = head[1] = (long)head; typedef {IT.replace('class ','').replace('struct ','').replace('>>','> >').replace('>>','> >')} I;
    long* first = ((({LT}*)&self)->insert(I(head), *(CIntelligentPointer<CThingBuilding>*)0x20)).Node; WAS 'c', (long)(first + 2), 0x20); END; CHECK(head[0] == (long)first && head[1] == (long)first && first[0] == (long)head && first[1] == (long)head);
    long* second = ((({LT}*)&self)->insert(I(first), *(CIntelligentPointer<CThingBuilding>*)0x24)).Node; WAS 'c', (long)(second + 2), 0x24); END; CHECK(second != first && head[0] == (long)second && second[0] == (long)first && first[1] == (long)second && second[1] == (long)head && first[0] == (long)head); long* third = ((({LT}*)&self)->insert(I(first), *(CIntelligentPointer<CThingBuilding>*)0x28)).Node;  WAS 'c', (long)(third + 2), 0x28); END; CHECK(third[0] == (long)first && third[1] == (long)second && second[0] == (long)third && first[1] == (long)third && head[0] == (long)second && head[1] == (long)first); free(third); free(first); free(second);
''',CP,{IT:'long* Node; _List_iterator(long* node) : Node(node) { }'})
t('006604d1','every value goes in at the end, as a copy',f'''
    long head[4], self = (long)head; head[0] = head[1] = (long)head; long a[2] = {{ 0, 0x111 }}, b[2] = {{ 0, 0x222 }};
    (({LT}*)&self)->push_back(*(CIntelligentPointer<CThingBuilding>*)a); long* first = (long*)head[0]; WAS 'c', (long)(first + 2), (long)a); END; CHECK(first != head && head[1] == (long)first && first[0] == (long)head && first[1] == (long)head && first[2] == 7);
    (({LT}*)&self)->push_back(*(CIntelligentPointer<CThingBuilding>*)b); long* last = (long*)head[1]; WAS 'c', (long)(last + 2), (long)b); END; CHECK(last != first && first[0] == (long)last && last[1] == (long)first && last[0] == (long)head && head[0] == (long)first && last[2] == 7); free(first); free(last);
''',CP)
ACT='''static long g_index; static float g_speed; static void* g_table[80];
static long __fastcall Index(void* self, int) { Did('7', (long)self); return g_index; }
static float __fastcall Speed(void* self, int) { Did('S', (long)self); return g_speed; }
'''
EV={'NAnimationEvents::GetGameEventManager':"{ Did('m'); return *(NAnimationEvents::CManager*)0x90; }",'NAnimationEvents::CManager::AnimHasEvent':"{ Did('h', (long)this, a0, (long)&a1); return g_has; }",'NAnimationEvents::CManager::GetEventTimeInSeconds':"{ Did('t', (long)this, a0, (long)&a1); return g_time; }"}
PE='static bool g_has; static float g_time;\n'
t('00692380','an action with an animation asks the manager for the event, one without asks nothing','''
    long action[2] = { (long)g_table, 0 }; g_table[7] = (void*)Index; g_index = 0; ((CCreatureActionBase*)action)->InitialiseActionPause(); WAS '7', (long)action); END;
    g_index = 5; ((CCreatureActionBase*)action)->InitialiseActionPause(); WAS '7', (long)action); WAS 'm'); WAS 'h', 0x90, 5, (long)&ACTION_PAUSE_ON_THIS_FRAME); END;
''',EV,CS,pre=ACT+PE+EXT('ACTION_PAUSE_ON_THIS_FRAME'))
