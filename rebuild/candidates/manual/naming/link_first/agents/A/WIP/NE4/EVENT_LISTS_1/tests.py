"""tests.py : (tree root, after edit.py's sources) tests that run the rows' own code; the shared parts come from ATMOS_1/tests.py"""
import os,re,glob
EE=os.path.dirname(os.path.abspath(__file__)); t=open(EE+'/../ATMOS_1/tests.py').read(); t=t[:t.index('listrows(); atmos()')].replace("AA=os.path.dirname(os.path.abspath(__file__));","AA=EE;"); exec(t); exec(open(EE+'/spec.py').read())
ALL=LF; LF={a:ALL[a] for a,s in BASE}; listrows(); LF=ALL
HU,HM='template <class T>','template <class T, class V, const V& (T::*Getter)() const>'
def fix(a):
    s=text(a); t=IFACE+TREE+fw(a).split('template <class T, class V')[0]
    for h,c in((HU,'PKCTRUnkeyedList<T>'),(HM,'PKCTRMultiKeyedList<T, V, Getter>')):
        for n in('IsEqual','IsLess','IsKeyEqual','IsKeyLess'):
            if '%s::%s('%(c,n) not in s: t+='%s int %s::%s(const void*, const void*) const { return 0; }\n'%(h,c,n)
        if '%s::TransferAllFrom('%c not in s: t+='%s void %s::TransferAllFrom(PKCTRList<T>*) { }\n'%(h,c)
    if 'Getter>::FindByKey(' not in s: t+=HM+' T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V&) { return 0; }\n'
    return t
def B(a,what,chk,pre=''): O[a]=T(a,what,(fixture(a) if a=='00c2cfc0' else fix(a))+pre+'static int Check()\n{\n'+chk+'    return 0;\n}\n')
ERR='''static char g_text[512]; static char g_nil[1]; char* _afxPchNil = g_nil; static int g_nBreaks = 0, g_nDead = 0, g_nHook = 0; static char* g_hook = 0;
CString& __fastcall CString::operator<<(const char* text) { std::strcat(g_text, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char number[16]; std::sprintf(number, "%ld", value); std::strcat(g_text, number); return *this; }
CString::~CString() { ++g_nDead; if (g_nBreaks) g_nBreaks += 100; }      // the text is gone before the debugger stops
CDebugBreak::CDebugBreak() { ++g_nBreaks; }
static void __fastcall Hook(const char* text) { ++g_nHook; g_hook = const_cast<char*>(text); if (g_nDead) g_nHook += 100; }
PFNASSERTHOOK g_pfnAssertHook = 0;
'''
for C,M,mg,item,t,tm,cmp_,tr,fk,con,md,mx in LISTS:
    un='Unkeyed' in M; b=M.split('<')[0]; mk='new %s(0)'%C; L0='    typedef %s TBase; static %s& list = *%s;\n'%(M,C,mk)
    if un:
        two='    static unsigned long raw[2] = { 5, 5 }; const void* low = &raw[0]; const void* high = &raw[1];\n'
        B(cmp_[0],'two entries are equal only when they are one object.',L0+two+'    if (list.TBase::IsEqual(low, low) != 1 || list.TBase::IsEqual(low, high) != 0 || list.TBase::IsEqual(high, low) != 0) return 1;\n')
        B(cmp_[1],'the order is that of the addresses, as unsigned numbers.',L0+two+'    if (list.TBase::IsLess(low, high) != 1 || list.TBase::IsLess(high, low) != 0 || list.TBase::IsLess(low, low) != 0) return 1;\n    if (list.TBase::IsLess(reinterpret_cast<void*>(1), reinterpret_cast<void*>(0x80000000UL)) != 1) return 2;\n')
        for i,n in((2,39),(3,44)):
            B(cmp_[i],'asking an unkeyed list for a key gives 0 after the message with file and line %d and one debugger break; the message goes to the hook when there is one.'%n,L0+'''    if (list.TBase::%s(&list, &list) != 0 || g_nBreaks != 1 || g_nDead != 1 || g_nHook != 0) return 1;
    if (std::strcmp(g_text, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCTRList.h(%d) : Error: Cannot resolve access to a key object in a list!\\n")) return 2;
    g_text[0] = 0; g_nBreaks = 0; g_nDead = 0; g_pfnAssertHook = Hook;
    if (list.TBase::%s(0, 0) != 0 || g_nBreaks != 1 || g_nDead != 1 || g_nHook != 1 || g_hook != g_nil) return 3;
'''%(('IsKeyEqual','IsKeyLess')[i-2],n,('IsKeyEqual','IsKeyLess')[i-2]),ERR)
    else:
        CH='''    static unsigned long banks[4] = { 7, 7, 9, 0x80000001UL };      // the first word of a group is its bank: channels 0 and 1 share one
    static unsigned long groups[4][8]; static CSoundAtmosChannel* c[4]; static char room[4][sizeof(CSoundAtmosChannel)];
    for (int i = 0; i < 4; ++i) { groups[i][0] = banks[i]; c[i] = reinterpret_cast<CSoundAtmosChannel*>(room[i]); c[i]->m_pGroup = reinterpret_cast<CDriverGroup*>(groups[i]); }
    LHA::CBank* seven = reinterpret_cast<LHA::CBank*>(7); LHA::CBank* nine = reinterpret_cast<LHA::CBank*>(9); LHA::CBank* high = reinterpret_cast<LHA::CBank*>(0x80000001UL);
'''
        q=lambda n,x: 'list.TBase::%s(%s)'%(n,x)
        B(cmp_[0],'two channels are equal only when they are one object, also when they play one bank.',L0+CH+'    if (%s != 1 || %s != 0 || %s != 0) return 1;\n'%(q('IsEqual','c[0], c[0]'),q('IsEqual','c[0], c[1]'),q('IsEqual','c[1], c[2]')))
        B(cmp_[1],'channels are in the order of their banks, unsigned, and those of one bank in the order of their addresses.',L0+CH+'    if (%s != 1 || %s != 0 || %s != 0) return 1;\n    c[3]->m_pGroup = reinterpret_cast<CDriverGroup*>(groups[2]); c[2]->m_pGroup = reinterpret_cast<CDriverGroup*>(groups[3]);\n    if (%s != 1 || %s != 0 || %s != 1) return 2;\n'%(q('IsLess','c[0], c[1]'),q('IsLess','c[1], c[0]'),q('IsLess','c[0], c[0]'),q('IsLess','c[3], c[2]'),q('IsLess','c[2], c[3]'),q('IsLess','c[1], c[3]')))
        B(cmp_[2],'the key is a pointer to a bank; it matches the channels of that bank.',L0+CH+'    if (%s != 1 || %s != 1 || %s != 0 || %s != 1) return 1;\n'%(q('IsKeyEqual','&seven, c[0]'),q('IsKeyEqual','&seven, c[1]'),q('IsKeyEqual','&seven, c[2]'),q('IsKeyEqual','&high, c[3]')))
        B(cmp_[3],'the key is below a channel when its bank is, as unsigned numbers.',L0+CH+'    if (%s != 0 || %s != 1 || %s != 0 || %s != 1 || %s != 0) return 1;\n'%(q('IsKeyLess','&seven, c[0]'),q('IsKeyLess','&seven, c[2]'),q('IsKeyLess','&nine, c[0]'),q('IsKeyLess','&nine, c[3]'),q('IsKeyLess','&high, c[2]')))
        B(fk,'the container is asked with the list and the address of the key, and its answer comes back.','''    static SAsked asked; typedef %s TBase; static %s& list = *%s; reinterpret_cast<void**>(&list)[1] = static_cast<PKCContainer_00c17b70*>(&asked); LHA::CBank* key = reinterpret_cast<LHA::CBank*>(9);
    if (list.TBase::FindByKey(key) != reinterpret_cast<CSoundAtmosChannel*>(0x4444) || asked.list != &list || asked.key != &key || asked.calls != 1) return 1;
'''%(M,C,mk),'struct SAsked : public PKCTRRedblackTree { void* list; const void* key; int calls; SAsked() : PKCTRRedblackTree(0), list(0), key(0), calls(0) { }  virtual void* FindByKey(void* a, const void* b) { list = a; key = b; ++calls; return reinterpret_cast<void*>(0x4444); } };\n')
    if tr: B(tr,'TransferAllFrom reserves room for both counts, moves every item over in order and leaves the source empty.','''    typedef %s TBase; static long items[3]; %s* to = %s; %s* from = %s; %s* one = reinterpret_cast<%s*>(&items[0]); %s* two = reinterpret_cast<%s*>(&items[1]); %s* three = reinterpret_cast<%s*>(&items[2]);
    to->Add(one); from->Add(two); from->Add(three); g_nRoom = -1;
    to->TBase::TransferAllFrom(from); if (g_nRoom != 3 || from->GetCount() != 0 || to->GetCount() != 3 || to->GetItemByIndex(0) != one || to->GetItemByIndex(1) != two || to->GetItemByIndex(2) != three) return 1;
'''%((M,C,mk,C,mk)+(item,)*6))
    if con:
        p,d,x=con
        B(p,'the base gets the container at +8, which is built with the allocator.','''    static unsigned long raw[13]; raw[12] = 0x7777UL; %s* list = new (raw) %s(reinterpret_cast<PKCTRAllocator*>(0x1234));
    if (raw[1] != reinterpret_cast<unsigned long>(&raw[2]) || &list->m_tree != reinterpret_cast<PKCTRRedblackTree*>(&raw[2]) || g_allocator != reinterpret_cast<void*>(0x1234) || g_nTrees != 1 || raw[12] != 0x7777UL || raw[0] == 0) return 1;
'''%(C,C))
        B(d,'the destructor destroys the tree at +8 and frees nothing.','''    static unsigned long raw[12]; %s* list = new (raw) %s(0); unsigned long own = raw[0]; g_nFreed = 0;
    list->%s::~%s(); if (g_nTrees != 0 || g_treeDead != &raw[2] || raw[0] == own || g_nFreed) return 1;
'''%(C,C,C,C))
        B(x,'through slot 4 the list is destroyed, and it is freed only when it is deleted.','''    static unsigned long raw[12]; CTypedListBase* list = new (raw) %s(0); g_nFreed = 0;
    list->~CTypedListBase(); if (g_nTrees != 0 || g_treeDead != &raw[2] || g_nFreed) return 1;
    list = new (raw) %s(0); g_nFreed = 0; delete list; if (g_nTrees != 0 || g_nFreed != 1 || g_freed != raw) return 2;
'''%(C,C))
    if md: B(md,'the destructor leaves another class table behind and touches nothing else.','''    static unsigned long raw[5]; for (int i = 0; i < 5; ++i) raw[i] = 0x1111UL * i; typedef %s TBase; SFull* list = new (raw) SFull; unsigned long own = raw[0], impl = raw[1]; g_nFreed = 0;
    list->TBase::~%s(); if (raw[0] == own || raw[0] == 0 || raw[1] != impl || raw[2] != 0x2222UL || raw[3] != 0x3333UL || raw[4] != 0x4444UL || g_nFreed) return 1;
'''%(M,b),'struct SFull : public %s { SFull() : %s(0) { } };\n'%(M,M))
    B(mx,'through slot 4 the destructor runs, and the object is freed only when it is deleted.','''    static unsigned long raw[4]; CTypedListBase* list = new (raw) SBare; unsigned long own = raw[0]; raw[2] = 0x2222UL; g_nFreed = 0;
    list->~CTypedListBase(); if (raw[0] == own || raw[2] != 0x2222UL || g_nFreed) return 1;
    list = new (raw) SBare; g_nFreed = 0; delete list; if (g_nFreed != 1 || g_freed != raw) return 2;
''','struct __declspec(novtable) SBare : public %s { SBare() : %s(0) { } };      // keeps the table its base stored\n'%(M,M))
for a,t in O.items(): open(t_(a),'w',newline='').write(t)
FN=[l.split() for l in open(EE+'/funclets.tsv')]
for f,p in FN: open(t_(f),'w',newline='').write(O[p].replace('// Behaviour test for 0x%s:'%p.upper(),'// Behaviour test for the unwind funclet 0x%s, through its parent 0x%s:'%(f.upper(),p.upper())).replace('printf("%s FAIL'%p,'printf("%s FAIL'%f).replace('printf("%s\\n")'%pat(p),'printf("%s\\n")'%pat(f)))
print(len(O),'tests,',len(FN),'of funclets; none for',sorted(set(ALL)-set(O)))
