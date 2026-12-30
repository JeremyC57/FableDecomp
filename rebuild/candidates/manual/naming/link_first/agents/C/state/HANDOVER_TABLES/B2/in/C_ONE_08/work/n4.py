from hx import *
RA='CDEFSTRINGTABLE CCHARSTRING '
RI=i('stlport/fable_containers.h CRandomAppearanceMorph')
TM='typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> TElem;\n'
T('00674a80','#include <new>\n'+d(RA+'STLP_CONSTRUCT_FASTCALL STLP_VECTOR STLP_VECTOR_COPY_DECL_ONLY')+RI+TM+'template void __fastcall std::_Construct(TElem*, const TElem&);\n','std::_Construct over the map of texture morphs -- copy-constructs it in place',drop=('CCharString',))
E('006590a0',('struct ListNode {','class CVillageTaskSecuritySweep;\ntemplate <class T> class CCountedPointer;\nnamespace std {\ntemplate <class T> class allocator;\ntemplate <class T, class A> class _List_base { public: void clear(); };   // 0x0065FEFC\n}\ntypedef CCountedPointer<CVillageTaskSecuritySweep> CTaskPointer;\nstruct ListNode {'),
 ('struct List {\n    ListNode* head;','struct List : std::_List_base<CTaskPointer, std::allocator<CTaskPointer> > {\n    ListNode* head;'),('extern "C" void __fastcall List_Clear(List* self);',''),('List_Clear(lst);','lst->clear();'))
T('0065bfbc',SZ+d('CCHARSTRING DEF_CLASS_BASE CINTELLIGENTPOINTER CTCBASE CTCVILLAGE CTCVILLAGE_SETENEMYTOHEROSTATUS CTCVILLAGE_SETSTANCETOHERO_ONE')+i('CTCVillage')+'''
void CTCVillage::SetStanceToHero(EVillageStanceToHero stance)
{
    StanceToHero = stance;
    SetEnemyToHeroStatus();
}
''','CTCVillage::SetStanceToHero(EVillageStanceToHero) -- keeps the stance and lets the enemy status follow')
E('0065c781',('bool __fastcall IS_THING_ALIVE(CThingSoundEmitter* const& thing);','template <> bool __fastcall IS_THING_ALIVE<CThingSoundEmitter*>(CThingSoundEmitter* const& thing);'))
E('0065f8b2',('template <class _Tp> struct _List_iterator {','template <class _Tp> struct _Nonconst_traits;\ntemplate <class _Tp, class _Traits> struct _List_iterator {'),('_List_iterator<CIntelligentPointer<CThingBuilding> >&, int','_List_iterator<CIntelligentPointer<CThingBuilding>, _Nonconst_traits<CIntelligentPointer<CThingBuilding> > >&, long'))
E('006600ec',('template <class T> struct _List_iterator {','template <class T> struct _Const_traits;\ntemplate <class T, class Traits> struct _List_iterator {'),('    T& operator*()','    const T& operator*()'),(re.compile(r'std::_List_iterator<CIntelligentPointer<CThingAICreature> >'),'std::_List_iterator<CIntelligentPointer<CThingAICreature>, std::_Const_traits<CIntelligentPointer<CThingAICreature> > >'))
T('00662190',d('CTHINGCREATUREDEF_MEMBERS CTHINGCREATUREBASE CTHINGPHYSICAL CINTELLIGENTPOINTER CTHINGCREATUREBASE_GETDAMAGEMELEEUNARMED_ONE')+i('CThingCreatureBase CThingCreatureDef')+'''
float CThingCreatureBase::GetDamageMeleeUnarmed() const
{
    return PDef->Damage;
}
''','CThingCreatureBase::GetDamageMeleeUnarmed() const -- the damage of the creature definition')
E('00668ab0',('struct CThingFindHeightZBelowAt {','namespace {\nclass CThingFindHeightZBelowAt { public:'),('    float      Height;','    mutable float Height;'),('    bool operator()(CThing* thing);\n};\n','    bool operator()(const CThing& thing) const;\n};\n}\n'),('operator()(CThing* thing)\n{','operator()(const CThing& thing) const\n{'),('thing->GetPhysicsTC()','const_cast<CThing&>(thing).GetPhysicsTC()'))
E('0066dc50',('struct RegionMinimapCellData {\n    long  eTheme;\n    float light;\n};\n',''),(B('struct CCellVector {','    void resize(unsigned int n);'),'''namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:
    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    void resize(unsigned int n);                       // 0x0066E6D0'''),('        RegionMinimapCellData* first = m_pFirst;','        T* first = m_pFirst;'),('            free(first);\n    }\n};\n','            free(first);\n    }\n};\n}\n'),
 ('    long          RegionMinimapSize;','    struct RegionMinimapCellData {\n        long  eTheme;\n        float light;\n    };\n    long          RegionMinimapSize;'),('    CCellVector   RegionMinimapCellList;','    std::vector<RegionMinimapCellData> RegionMinimapCellList;'))
E('00675b60',('template<class T> class CArray { public:\n    T* m_first; T* m_last; T* m_end;\n    CArray& operator=(const CArray& other);\n};\nstruct CKeyPairCompareLess {};\ntemplate<class K, class V> class CVectorMap { public:\n    CArray<V>           m_vector;\n    CKeyPairCompareLess m_compare;','''namespace std {
template<class T> class allocator;
template<class T1, class T2> struct pair;
template<class T, class A = allocator<T> > class vector { public:
    T* m_first; T* m_last; T* m_end;
    vector& operator=(const vector& other);
};
}
template<class T> class CArray : public std::vector<T> { };                 // its assignment is the vector's
template<class K, class V> class CKeyPairCompareLess {};
template<class K, class V, class C = CKeyPairCompareLess<K, V> > class CVectorMap : public CArray<std::pair<K, V> > { public:
    C                   m_compare;'''),('struct CBodyPartMesh;\nstruct CTextureMorph;\nstruct CSkeletalMorph;\nclass CRandomAppearanceMorph { public:','class CRandomAppearanceMorph { public:\n    class CBodyPartMesh;\n    class CTextureMorph;\n    class CSkeletalMorph;'))
E('006821e0',('template <class _Value> struct _Rb_tree_iterator : public _Rb_tree_base_iterator {','template <class _Value> struct _Const_traits;\ntemplate <class _Value, class _Traits> struct _Rb_tree_iterator : public _Rb_tree_base_iterator {'),
 ('template <class _Value>\n__declspec(noinline) _Rb_tree_iterator<_Value>& _Rb_tree_iterator<_Value>::operator++()','template <class _Value, class _Traits>\n__declspec(noinline) _Rb_tree_iterator<_Value, _Traits>& _Rb_tree_iterator<_Value, _Traits>::operator++()'),
 ('typedef _Rb_tree_iterator<pair<const _Key, _Tp> > const_iterator;','typedef _Rb_tree_iterator<pair<const _Key, _Tp>, _Const_traits<pair<const _Key, _Tp> > > const_iterator;'))
IP='INPUTPROCESS CAINPUTPROCESS_ADDTOINTERFACE CAINPUTPROCESS_INIT INPUTPROCESS_VTABLE COMBAT_INPUT_PASS26 '
T('00688a20',d(IP)+i('CInputEvent CInputProcessTargetLockCycleTargets')+'''
void CInputProcessTargetLockCycleTargets::Update(CProcessedInput& processed_input)
{
    CInputEvent event;
    if (!IsGameActionEventInQueue(GAME_ACTION_LOCK_TARGET, INPUT_BUTTON_TYPE_HELD)) {
        LastButtonPressure = 0.0f;
        ClickAcceptancePulseTimer = -1;
    }
}
''')
T('00688c40',d(IP+'CINTELLIGENTPOINTER DEF_CLASS_BASE CGAMEPLAYERINTERFACE_TOGGLE_ZTARGET CINPUTPROCESSZTARGET_DEACTIVATEZTARGET_ONE PLAYER')+i('CPlayer CGamePlayerInterface CInputProcessZTarget')+'''
void CInputProcessZTarget::Update(CProcessedInput& processed_input)
{
    MyPlayer->GetPControlledCreature();
    if (DeactivateHoldTimer >= 0)
        --DeactivateHoldTimer;
    if (!PGamePlayerInterface->IsToggleZTarget() && !IsGameActionEventInQueue(GAME_ACTION_LOCK_TARGET, INPUT_BUTTON_TYPE_HELD))
        DeactivateZTarget(processed_input);
}
''')
T('006a40b0',SZ+d(IP)+i('CInputProcessJumpingAndRolling')+'''
void CInputProcessJumpingAndRolling::Update(CProcessedInput& processed_input)
{
    if (!IsGameActionEventInQueue(GAME_ACTION_MOVEMENT, INPUT_BUTTON_TYPE_HELD))
        StickPulled = false;
}
''')
T('006925a0',d('CCREATUREACTIONBASE EXPRESSION_FRAME BASE_OBJECT CCREATUREACTIONBASE_FULL_MEMBERS')+i('CCreatureActionBase')+'''
bool CCreatureActionBase::HasPerformedAction() const
{
    return PerformedAction;
}
''','CCreatureActionBase::HasPerformedAction() const')
E('00698840',(B('struct SModeMapNode {','struct CModeMap {'),'''class CCameraEntry_;
namespace NCameraModes { enum EMode; }
namespace std {
template <class T> class allocator;
template <class T> struct less;
template <class T> struct _Select1st;
template <class T> struct _Nonconst_traits;
template <class A, class B> struct pair { A first; B second; };
template <class T> struct _Rb_tree_node {
    _Rb_tree_node* m_links[3];
    unsigned char m_color[4];
    T             _M_value_field;
};
template <class T, class Tr> struct _Rb_tree_iterator {
    _Rb_tree_node<T>* m_node;
    _Rb_tree_iterator() { }
    T* operator->() const { return &m_node->_M_value_field; }
};
template <class K, class V, class S, class C, class A> class _Rb_tree { public:
    unsigned char _body[0x0c];
    template <class KT> _Rb_tree_iterator<V, _Nonconst_traits<V> > find(const KT& key);     // 0x0069CF90
};
}
typedef std::pair<const NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > CModeMapEntry;
typedef std::_Rb_tree<NCameraModes::EMode, CModeMapEntry, std::_Select1st<CModeMapEntry>, std::less<NCameraModes::EMode>, std::allocator<CModeMapEntry> > CModeMap;
typedef std::_Rb_tree_iterator<CModeMapEntry, std::_Nonconst_traits<CModeMapEntry> > CModeMapIterator;
struct CModeMap_ {'''),(B('struct CModeMap_ {','};\n'),''),('class CCameraEntry_;\n',''),('    long mode = def->Mode;','    NCameraModes::EMode mode = def->Mode;'),('    long          Mode;','    NCameraModes::EMode Mode;'),('class CCameraModeDef : public','namespace NCameraModes { enum EMode; }\nclass CCameraModeDef : public'))
E('00698c30',('void __fastcall PlayCameraSoundThroughObservedThing(CThing*,CCameraManagerDef*,const CCharString&);','namespace {\nvoid __fastcall PlayCameraSoundThroughObservedThing(const CThing*,const CCameraManagerDef&,const CCharString&);   // 0x00698A30, of the same file in retail\n}'),('PDef,sound);','*PDef,sound);'))
T('0069d300',d('CINTELLIGENTPOINTER CCLASS CCHARSTRING CTCBASE CTHING BASE_OBJECT CWORLD CAIGAMECAMERABASE CGAMECAMERAMANAGER_FULL C3DVECTOR DEF_CLASS_BASE STLP_CONSTRUCT_FASTCALL FABLE_STLP_OUTOFLINE_UNINIT_COPY FABLE_STLP_OUTOFLINE_UNINIT_FILL_N STLP_VECTOR STLP_VECTOR_OVERFLOW_OUTOFLINE')+i('C3DVector stlport/fable_containers.h CGameCameraManager')+'''typedef CGameCameraManager::CQuake TElem;
template void std::vector<TElem>::_M_insert_overflow(TElem*, const TElem&, const std::__false_type&, unsigned int, bool);
''')
SI='typedef std::pair<long, CIntelligentPointer<CThing> > TElem;\ntypedef CKeyPairCompareLess<long, CIntelligentPointer<CThing> > TLess;\n'
SH=i('fable_compiler.h')+'class CThing;\nclass CBaseObject;\n'
T('006a3830',SH+d('CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY CINTELLIGENTPOINTER_ASSIGN STLP_SORT_INTERNALS')+i('CIntelligentPointer stlport/fable_containers.h CVectorMap')+SI+'template void __fastcall std::__linear_insert(TElem*, TElem*, TElem, TLess);\n')
T('006a3b90',SH+d('CINTELLIGENTPOINTER CINTELLIGENTPOINTER_COPY CINTELLIGENTPOINTER_ASSIGN STLP_INSERTION_SORT_BODY')+i('CIntelligentPointer stlport/fable_containers.h CVectorMap')+SI+'template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);\n')
T('00672530','#include "fable_compiler.h"\n'+d('CDATAINPUTSTREAM CMEMORYDATAINPUTSTREAM CDATAOUTPUTSTREAM STLP_VECTOR_RESIZE_ONE_DECL GFSERIALISEVECTORBINARYIN')+i('CMemoryDataInputStream CDataOutputStream stlport/fable_containers.h CPersistTraits')+'''enum ENavigatorType;
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<ENavigatorType>(CMemoryDataInputStream& is, std::vector<ENavigatorType>& vec);
''')
