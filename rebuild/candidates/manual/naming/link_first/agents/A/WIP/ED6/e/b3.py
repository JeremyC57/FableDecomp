import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
# 009e7c00: CVectorMap::Add over the real element types
hd(S,'engine/CVectorMap.h',('''#ifdef FABLE_RETAIL_CVECTORMAP_VALFIND
''','''#ifdef FABLE_RETAIL_CVECTORMAP_ADD
    // Opt-in (row 0x009E7C00): ?Add@?$CVectorMap@..@@QAEXABK@V@Z (both PDBs name instances): append at the end, the map is no longer sorted.
    void Add(const K& key,const V& value) { this->push_back(value_type(key,value)); Dirty=true; }
#endif
#ifdef FABLE_RETAIL_CVECTORMAP_VALFIND
'''),base='head')
new(S,'009e7c00','''// CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Add(const CCharString& key, const CSymbolInfo& value) -- append the (key, value) pair to the unsorted record vector and mark the map dirty (sorted again before the next lookup)
// Leaf: ?Add@?$CVectorMap@VCCharString@@VCSymbolInfo@CSymbolMap@@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@@QAEXABVCCharString@@ABVCSymbolInfo@CSymbolMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7C00, length 104 bytes (padded to 112).
// Name: the map type of CSymbolMap::SLONGMap (Ego_r.pdb); its neighbours 0x009E7590 (insertion sort), 0x009E7E40 (introsort) and 0x009E7C70 (DeallocateUnusedMemory) are the same map's helpers.
// Callees: CCharString copy constructor 0x0099EC30 (x3), std::vector<std::pair<CCharString, CSymbolInfo> >::push_back 0x009E7AB0, ~CCharString 0x0099EAE0 (x3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CVECTORMAP_ADD
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> CSymbolPair;
namespace std { template<> void vector<CSymbolPair>::push_back(const CSymbolPair&); }   // 0x009E7AB0, out of line
template void CVectorMap<CCharString, CSymbolMap::CSymbolInfo, CCompareString<CSymbolMap::CSymbolInfo> >::Add(const CCharString&, const CSymbolMap::CSymbolInfo&);
''')
ed(S,'0066eab7',('#include "stlport/fable_containers.h"\n','#include "stlport/fable_containers.h"\n#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR\n#define FABLE_RETAIL_CFADEINFADEOUTBASE_NATURAL_PADDING\n#include "engine/CFadeInFadeOutBase.h"               // the constructor 0x00436560\n'),
('class CFadeInFadeOutBase {\npublic:\n    CFadeInFadeOutBase();                                // 0x00436560\n    long _data[10];\n};\n',''))
ed(S,'0066eda6',('template <class T> class vector {\npublic:\n','template <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector {\npublic:\n'),('    void _M_insert_overflow(','protected:\n    void _M_insert_overflow('),('    void push_back(const T& x)\n','public:\n    void push_back(const T& x)\n'),
('// Leaf: ?push_back@\n','// Leaf: ?push_back@?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@QAEXABQBVCBase@NHeroInformationScreens@@@Z\n'))
ed(S,'0066dbb0',('template<class T> struct CRetailVector {                // retail std::vector: three pointers\n','namespace std {\ntemplate<class T> class allocator { };\ntemplate<class T, class A = allocator<T> > class vector { public:                // retail std::vector: three pointers\n'),
('    void resize(unsigned long n, const T& value);       // 0x00468FA5 (vector<CRGBColour>)\n};\n','    void resize(unsigned int n, const T& value);        // 0x00468FA5 (vector<CRGBColour>)\n};\n}\n'),
('    CRetailVector<CRGBColour> RegionMinimapThemeColours;     // +0x9ac','    std::vector<CRGBColour>   RegionMinimapThemeColours;     // +0x9ac'),('    CRetailVector<RegionMinimapCellData> RegionMinimapCellList; ','    std::vector<RegionMinimapCellData>   RegionMinimapCellList; '),('    CRetailVector<CRGBColour>            RegionMinimapThemeColour; ','    std::vector<CRGBColour>              RegionMinimapThemeColour; '))
PTR='''struct CCountedElementPointer {                    // CCountedPointer<CQuestInfoElement>: object + count block
    CQuestInfoElement* m_pObject;
    void*              m_pBlock;
};
'''
LST='''struct CRetailElementList {                        // VC6 Dinkumware list<CCountedPointer<CQuestInfoElement>>: one sentinel pointer
    struct node { node* next; node* prev; CCountedElementPointer value; };
    struct iterator {
        node* m_pNode;
        explicit iterator(node* n) : m_pNode(n) { }
        iterator(const iterator& o) : m_pNode(o.m_pNode) { }
        CCountedElementPointer& operator*() const { return m_pNode->value; }
        iterator& operator++() { m_pNode = m_pNode->next; return *this; }
        bool operator!=(const iterator& o) const { return m_pNode != o.m_pNode; }
        bool operator==(const iterator& o) const { return m_pNode == o.m_pNode; }
    };
    node* head;
    iterator begin() { return iterator(head->next); }
    iterator end() { return iterator(head); }
    bool empty() const { return head->next == head; }
    iterator erase(iterator where);                // 0x00655EEA
};
'''
STD='''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace std {                                    // STLport 4.6 list: one sentinel pointer
template <class T> class allocator { };
template <class T> struct _List_node { _List_node* _M_next; _List_node* _M_prev; T _M_data; };
template <class T> struct _Nonconst_traits { };
template <class T, class Traits> struct _List_iterator {
    _List_node<T>* _M_node;
    explicit _List_iterator(_List_node<T>* n) : _M_node(n) { }
    _List_iterator(const _List_iterator& o) : _M_node(o._M_node) { }
    T& operator*() const { return _M_node->_M_data; }
    _List_iterator& operator++() { _M_node = _M_node->_M_next; return *this; }
    bool operator!=(const _List_iterator& o) const { return _M_node != o._M_node; }
    bool operator==(const _List_iterator& o) const { return _M_node == o._M_node; }
};
template <class T, class A = allocator<T> > class list { public:
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
    _List_node<T>* _M_node;
    iterator begin() { return iterator(_M_node->_M_next); }
    iterator end() { return iterator(_M_node); }
    bool empty() const { return _M_node->_M_next == _M_node; }
    iterator erase(iterator position);             // 0x00655EEA
};
}
'''
import re,glob,os
W=os.environ['W']
for a in ('00647357','00647403'):
    t=open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1').read()
    m=re.search(r'struct CQuestInfoElement \{.*?\n\};\n',t,re.S); el=m.group(0)
    b=el.split('\n',1); inner='class CQuestInfoElement { public:                 // PDB 32 bytes, retail 0x1c\n'+b[1]
    t=t.replace(el,'').replace(PTR,'').replace(LST,'')
    assert 'CRetailElementList {' not in t and 'struct CCounted' not in t,a
    t=t.replace('namespace NPlayerGui {\n',STD+'namespace NPlayerGui {\n',1)
    i=t.index('class CDrawQuestInfo { public:'); j=t.index('\n',i)+1
    t=t[:j]+''.join('    '+l+'\n' for l in inner.splitlines())+'    typedef std::list<CCountedPointer<CQuestInfoElement> > CElementList;\n'+t[j:]
    t=t.replace('    CRetailElementList  Elements;','    CElementList        Elements;').replace('CRetailElementList* list','CElementList* list').replace('CRetailElementList::iterator it','CElementList::iterator it').replace('(*it).m_pObject','(*it).Data')
    assert 'CRetailElementList' not in t,a
    new(S,a,t)
ed(S,'00644424',('#define CPlayerGui CPlayerGuiLayout   // the header has no Draw2DText; the class below adds it under the Ego_r class name\n#include "engine/CPlayerGui.h"\n#undef CPlayerGui\n#include "engine/CPlayerManager.h"\n','#define FABLE_RETAIL_CPLAYERGUI_DRAW2DTEXT_DECL   // 0x00438010 (Ego_r)\nenum EEngine2DLayer { NativeLayer67 = 67 };\nclass C2DVector;\n#include "fable_string.h"\n#include "engine/CPlayerGui.h"\n#define FABLE_RETAIL_CPLAYERMANAGER_GETSPIRITSCORETEXT_DECL\n#include "engine/CPlayerManager.h"\n'),
('#include "engine/CFontBank.h"\n','#include "engine/CFontBank.h"\n#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES\n#include "engine/NPlayerGui_CDrawSpiritScores.h"\n'),
('struct PlayerManagerMethods:CPlayerManager {bool GetSpiritScoreText(long,CWideString&)const;};   // GetPlayer 0x004498C0 / GetMultiplayerColour 0x00449B60: the CPlayerManager.h members (NF289)\nclass CPlayerGui:public CPlayerGuiLayout {public:void Draw2DText(const C2DVector&,const CWideString&,const CFontBank&,const CRGBColour&,float,EEngine2DLayer,bool);};   // 0x00438010 (Ego_r)\n',''),
('enum EEngine2DLayer {NativeLayer67=67};\n',''),('struct DrawSpiritScoresNative {void*VTable;CPlayerGui*PlayerGui;PlayerManagerMethods*PlayerManager;void*World;MainComponentFontView*Component;void*Bank;bool Drawing;void Draw(const CEnginePrimitivePrepareInfo&);};\n',''),
('FABLE_STATIC_ASSERT(offsetof(DrawSpiritScoresNative,Drawing)==0x18);\n',''),('void DrawSpiritScoresNative::Draw(const CEnginePrimitivePrepareInfo&){\n','void NPlayerGui::CDrawSpiritScores::Draw(const CEnginePrimitivePrepareInfo&){\n'),
('PlayerManager->GetPlayer(i);','PlayerManager.GetPlayer(i);'),('PlayerManager->GetSpiritScoreText','PlayerManager.GetSpiritScoreText'),('PlayerManager->GetMultiplayerColour','PlayerManager.GetMultiplayerColour'),('PlayerGui->Draw2DText','PlayerGui.Draw2DText'),('Component->GetFont()','reinterpret_cast<const MainComponentFontView&>(Component).GetFont()'),
('// Leaf: Draw\n','// Leaf: ?Draw@CDrawSpiritScores@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z\n'))
new(S,'005eefb7','''// CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility, vector<CCharString>&, vector<CCharString>&) const -- adds the ability's inventory thing name to the first list when the hero has the ability (level >= 0), else to the second
// Leaf: ?AddAbilityToCorrectList@CTCInventoryAbilities@@ABEXW4EHeroAbility@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EEFB7, length 59 bytes; frame-pointer size TU.
// Name: Ego_r.pdb / FableWin.pdb (private, const). Caller: OpenInventory 0x005F05E5.
// Callees: GetAbilityInventoryThingName(EHeroAbility) const 0x005EDD04 (CCharString by value through the hidden pointer, homed in the dead `ability` slot [ebp+8]),
//          std::vector<CCharString>::push_back(const CCharString&) 0x0044BFF0, CCharString::~CCharString 0x0099EAE0.
// Shape: one GetAbilityInventoryThingName call per arm; the push_back and the temporary's destructor are merged after the join.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace std { template<> void vector<CCharString>::push_back(const CCharString&); }   // 0x0044BFF0, out of line
#include "engine/CTCInventoryAbilities.h"
void CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility ability, std::vector<CCharString>& owned, std::vector<CCharString>& notOwned) const
{
    if (Abilities[ability].first >= 0)
        owned.push_back(GetAbilityInventoryThingName(ability));
    else
        notOwned.push_back(GetAbilityInventoryThingName(ability));
}
''')
ed(S,'005ec7c0',('''struct CHandleVector {                          // STLport vector<CEnginePrimitiveHandle> (12 bytes)
    CEnginePrimitiveHandle* _M_start;
    CEnginePrimitiveHandle* _M_finish;
    CEnginePrimitiveHandle* _M_end_of_storage;
    CEnginePrimitiveHandle* end() { return _M_finish; }
    CEnginePrimitiveHandle& back() { return *(end() - 1); }
    void AddDefaultHandle_005ed940();           // 0x005ED940
};
''','#define FABLE_RETAIL_CARRAY_PUSHBACK_DEFAULT_DECL   // CArray<CEnginePrimitiveHandle>::push_back() 0x005ED940\n#include "engine/CArray.h"\n'),('    CHandleVector Handles; ','    CArray<CEnginePrimitiveHandle> Handles; '),('Handles.AddDefaultHandle_005ed940();','Handles.push_back();'))
