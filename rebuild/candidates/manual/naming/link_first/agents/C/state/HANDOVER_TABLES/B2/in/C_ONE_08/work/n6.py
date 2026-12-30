from hx import *
E('006c78f0',('const T* value) const;\n};','T& value);\n};'),('CCharString& out, const long* value) const\n{\n    long copy = *value;','CCharString& out, long& value)\n{\n    long copy = value;'),
 ('CCharString& out, COpinionDeed* const* value) const;','CCharString& out, COpinionDeed*& value);'),('CCharString& out, const std::pair<T1, T2>* value) const\n','CCharString& out, std::pair<T1, T2>& value)\n'),('&value->first','value.first'),('&value->second','value.second'))
t=text(W+src('006c7960'))
E('006c7960',('CPersistContext* context, CCharString* out, const long* value) const\n    {\n        long copy = *value;\n        CPersistTraitsSLONG::TransferOut(*context, *out, copy);','CPersistContext& context, CCharString& out, const long& value) const\n    {\n        long copy = value;\n        CPersistTraitsSLONG::TransferOut(context, out, copy);'),
 ('CPersistContext* context, CCharString* out, const bool* value) const\n    {\n        if (*value)\n            *out += "TRUE";\n        else\n            *out += "FALSE";','CPersistContext& context, CCharString& out, const bool& value) const\n    {\n        if (value)\n            out += "TRUE";\n        else\n            out += "FALSE";'),
 ('CPersistContext* context, CCharString* out, const C3DVector* value);','CPersistContext& context, CCharString& out, C3DVector& value);'),(re.compile(r'CPersistContext\* context, CCharString\* out, COpinionDeed\* const\* value\)'),'CPersistContext& context, CCharString& out, COpinionDeed*& value)'),
 (re.compile(r'\*out \+= '),'out += '),(re.compile(r'\(const long\*\)&\(\*value\)->DeedType'),'(const long&)value->DeedType'),('*context, *out, *(CIntelligentPointer<CThing>*)&(*value)->PTarget','context, out, (CIntelligentPointer<CThing>&)value->PTarget'),(re.compile(r'&\(\*value\)->'),'value->'),(re.compile(r'\(\*value\)->'),'value->'),('&frame)','frame)'),('&searching)','searching)'))
E('006cb9d0',('    unsigned char flag;','    unsigned char flag;\n    void SetAsAbleToMoveThroughSolidObjects(bool able);'),('void __fastcall CTCCreatureNavigation_SetAsAbleToMoveThroughSolidObjects(CTCCreatureNavigation* navigation, void* edx, unsigned char b)','void CTCCreatureNavigation::SetAsAbleToMoveThroughSolidObjects(bool able)'),
 ('{\n    if (b != navigation->flag) {\n        CObj* o = navigation->obj;','{\n    if (able != flag) {\n        CObj* o = obj;'),('navigation->flag = b;','flag = able;'),('    unsigned char flag;','    bool flag;'))
T('006cd7f0','#include "../src/compiled/00/6c/CTCCreatureNavigation_CTCCreatureNavigation_006cc170.cpp"\n','CTCCreatureNavigation::`scalar deleting destructor\'(unsigned int) -- written out by the unit of the constructor 0x006CC170')
T('006d4730','#include "../src/compiled/00/6c/CTCWife_CTCWife_006cf040.cpp"\n','CTCWife::`scalar deleting destructor\'(unsigned int) -- written out by the unit of the constructor 0x006CF040')
E('006e61a0',(B('template<class T> struct CRetailVector {','class CScriptConversation { public:'),'''template<class T> class CIntelligentPointer;
namespace std {
template<class T> class allocator;
template<class T, class A = allocator<T> > class vector { public:
    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    vector() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
    vector(const vector& other);                             // 0x0062ED40, 0x006E6A30
};
}
class CScriptConversation { public:
    class CConversationLine;'''),('    CRetailVector<CIntelligentPointer_Thing> PeopleInConversation;','    std::vector<CIntelligentPointer<CThing> > PeopleInConversation;'),('    CRetailVector<CConversationLine>         Conversation;','    std::vector<CConversationLine>           Conversation;'),
 (B('struct SConversationNode;','class CScriptConversationManager { public:'),'''namespace std {
template<class T> struct less { };
template<class T> struct _Select1st;
template<class T> struct _Nonconst_traits;
template<class T> struct _Rb_tree_node;
template<class T, class Tr> struct _Rb_tree_iterator { _Rb_tree_node<T>* _M_node; };
template<class K, class V, class S, class C, class A> class _Rb_tree { public:
    _Rb_tree_node<V>* _M_header;
    unsigned long     _M_node_count;
    C                 _M_key_compare;
    pair<_Rb_tree_iterator<V, _Nonconst_traits<V> >, bool> insert_unique(const V& value);      // 0x006E6F70
};
}
typedef std::pair<const long, CScriptConversation> CConversationEntry;
typedef std::_Rb_tree<long, CConversationEntry, std::_Select1st<CConversationEntry>, std::less<long>, std::allocator<CConversationEntry> > CConversationMap;
class CScriptConversationManager { public:'''),('Conversations.insert(','Conversations.insert_unique('))
E('007152f0',(B('struct SCreatureActionNode {','class CThingCreatureBase {'),'''namespace std {
template <class T> class allocator;
template <class T> struct _Nonconst_traits;
template <class T> struct _List_node {
    _List_node* _M_next;
    _List_node* _M_prev;
    T           _M_data;
};
template <class T, class Tr> struct _List_iterator {
    _List_node<T>* _M_node;
    _List_iterator(_List_node<T>* node) : _M_node(node) { }
    _List_iterator(const _List_iterator& it) : _M_node(it._M_node) { }
};
template <class T, class A = allocator<T> > class list { public:
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
    _List_node<T>* _M_node;
    bool empty() const { return _M_node->_M_next == _M_node; }
    iterator begin() { return iterator(_M_node->_M_next); }
    T& front() { return _M_node->_M_next->_M_data; }
    iterator erase(iterator position);                       // 0x00669AF0
    void pop_front() { erase(begin()); }
};
}
typedef std::list<CCountedPointer<CCreatureActionBase> > CCreatureActionList;
class CThingCreatureBase {'''))
T('0078be50',d('C3DVECTOR CTCBASE DEF_CLASS_BASE CINTELLIGENTPOINTER CTCBERSERK_HIT_EFFECT CTCBERSERK_DAMAGE_DECAPITATE_ONE')+i('C3DVector CTCBerserk')+'''
float CTCBerserk::GetBerserkDamageToEnemyMultiplier() const
{
    return BerserkDamageToEnemy;
}
''','CTCBerserk::GetBerserkDamageToEnemyMultiplier() const')
T('0078bfc0',d('CTCBASE DEF_CLASS_BASE CINTELLIGENTPOINTER CWORLD CTCBERSERK_HIT_EFFECT CTCBERSERK_DAMAGE_DECAPITATE_ONE')+i('CWorld CTCBerserk')+'''
float __fastcall GFFloatRandom(float range, unsigned long* seed);          // 0x0099E820
class CSpecialAbilitiesBerserkDef : public CDefPointeeBase { public:       // the members that this row reads
    unsigned char _pad00[0x138 - sizeof(CDefPointeeBase)];
    float*        DecapitateChances;                                       // +0x138
};

bool CTCBerserk::ShouldAttackDecapitate() const
{
    const float& chance = PDef->DecapitateChances[SpellLevel];
    return GFFloatRandom(1.0f, PeekWorld().GetWorldSeed()) <= chance;
}
''')
E('007e5f00',(re.compile(r'CTCBase\(CThing\* thing\);'),'CTCBase(CThing& thing);'),(': CTCBase(&thing)',': CTCBase(thing)'))
CB='#define FABLE_RETAIL_CTHINGCREATUREBASE_SETCURRENTACTION_DECL\n#include "engine/CThingCreatureBase.h"\n'
E('007ed0a0',('class CThingAICreature : public CThing { public:\n    bool SetCurrentAction(CCreatureActionBase* action);\n};\n',CB),('CThingAICreature* user = (CThingAICreature*)&thing;','CThing* user = &thing;'),('user->SetCurrentAction(&CCreatureAction_DropWeapon(','((CThingCreatureBase*)user)->SetCurrentAction(CCreatureAction_DropWeapon('))
E('007ed170',('class CThingAICreature : public CThing { public:\n    bool SetCurrentAction(CCreatureActionBase* action);\n};\n',CB),('CThingAICreature* user = (CThingAICreature*)&thing;','CThing* user = &thing;'),('user->SetCurrentAction(&CCreatureAction_Give','((CThingCreatureBase*)user)->SetCurrentAction(CCreatureAction_Give'))
E('007ed560',('class CThingAICreature : public CThing { public:\n    bool SetCurrentAction(CCreatureActionBase* action);\n};\n',CB),('CThingAICreature* user = (CThingAICreature*)&thing;','CThing* user = &thing;'),('user->SetCurrentAction(&CCreatureAction_Give','((CThingCreatureBase*)user)->SetCurrentAction(CCreatureAction_Give'),
 (B('struct CTCInterface1A {','};\n'),'#define FABLE_RETAIL_CTCINVENTORYITEM_FLAT_RETURNTOINVENTORY_ONE\n#include "engine/CTCInventoryItem.h"\n'),('GetTC<CTCInterface1A>(0x1a)->OnUseFailed()','GetTC<CTCInventoryItem>(0x1a)->ReturnToInventory()'),(re.compile(r'long GetDefaultGoldGift\(\);[^\n]*\n'),''),(B('struct CTCGoldReceiver {','};\n'),'#include "engine/CTCMoneyReceiver.h"\n'),
 ('= GetDefaultGoldGift();','= CTCMoneyReceiver::GetDefaultAmountOfMoneyWanted();'),('<CTCGoldReceiver>(0x80)->GetGoldGiftAmount()','<CTCMoneyReceiver>(0x80)->GetAmountOfMoneyWanted()'))
E('00838bc0',(B('struct CTCCharge {','};\n'),''),(re.compile(r'class CTCBerserk \{ [^\n]*PlayHitEffectAtPos[^\n]*\n'),''),('class CTCWeapon { public:','class C3DVector;\nclass CTCBerserk { public:\n    float GetBerserkDamageToEnemyMultiplier() const;             // 0x0078BE50\n    bool ShouldAttackDecapitate() const;                         // 0x0078BFC0\n    void PlayHitEffectAtPos(const C3DVector& position) const;\n};\nclass CTCWeapon { public:'),
 ('    const CTCCharge* charge;','    const CTCBerserk* berserk;'),('GetConstInterface(&charge, 0x84)','GetConstInterface(&berserk, 0x84)'),('charge->GetDamageMultiplier()','berserk->GetBerserkDamageToEnemyMultiplier()'),('reinterpret_cast<const CTCBerserk*>(charge)->','berserk->'),('charge->IsDecapitating()','berserk->ShouldAttackDecapitate()'),
 ('SetHitLocation(NHitLocations::CHitLocation* location)','SetHitLocation(NHitLocations::CHitLocation& location)'),('params.SetHitLocation(location)','params.SetHitLocation(*location)'),(re.compile(r'    float GetBaseMeleeDamage\(\);[^\n]*\n'),''),('hitter.GetBaseMeleeDamage()','((const CThingCreatureBase&)hitter).GetDamageMeleeUnarmed()'),
 ('class CThingGameObject : public CThing { public:','#define FABLE_RETAIL_CTHINGCREATUREBASE_FLAT_GETDAMAGEMELEEUNARMED_ONE\n#include "engine/CThingCreatureBase.h"\nclass CThingGameObject : public CThing { public:'))

E('00842b60',('    CWorld& GetWorld();                     \n','    CWorld& GetWorld();\n') if 0 else ('public:\n};\nclass CCreatureAction_OpenChest','public:\n    bool HasPerformedAction() const;        // 0x006925A0\n};\nclass CCreatureAction_OpenChest'),('    bool IsChestOpen();\n',''),('!IsChestOpen()','!HasPerformedAction()'))
E('00857cb0',(B('struct CTCBerserk_Calls {','};\n'),'#define FABLE_RETAIL_CTCBERSERK_FLAT_SHOULDATTACKDECAPITATE_ONE\n#include "engine/CTCBerserk.h"\n'),(re.compile('CTCBerserk_Calls'),'CTCBerserk'))
T('00868590',d('DEF_CLASS_BASE CTHINGGAMEOBJECT_ONHIT')+i('CThing CHitParameters')+'''
void CHitParameters::SetHitLocation(NHitLocations::CHitLocation& location)
{
    PHitLocation = &location;
}
''','CHitParameters::SetHitLocation(NHitLocations::CHitLocation&)')
RA='CDEFSTRINGTABLE CCHARSTRING '
T('0086d5e0',d('STLP_VECTOR STLP_VECTOR_ASSIGN STLP_VECTOR_COPY_DECL_ONLY STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_COPY_BACKWARD_NOINLINE '+RA)+i('stlport/fable_containers.h CRandomAppearanceMorph')+'''typedef CRandomAppearanceMorph::CBodyPartMesh TElem;
template TElem* __fastcall std::__copy_backward(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);
''','std::__copy_backward over the body part meshes')
E('0086dc50',('template <class _Tp> class vector\n{','template <class _Tp> class allocator;\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector\n{'),(re.compile('vector<_Tp>'),'vector'))
E('0086eb70',(B('template <class T> class CArray {','};\n'),'template <class T> class CArray : public std::vector<T> { };                         // retail CArray<T>: an STLport vector; its copy constructor is the vector\'s, 0x00675230\n'))
P1='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/C/state/PREPARED_2026-12-30/C_ONE_01/src/'
def F(a,*subs):
    if a in LEFT: return
    """the text of C_ONE_01 (lands first), then the edits"""
    t=text(P1+a+'.cpp').replace('\r\n','\n')
    for o,n in subs: assert o in t,(a,o); t=t.replace(o,n)
    put(a,t)
