"""n9.py: comments of the texts against their code (lines that name what is gone), one Leaf line per text, and three texts tidied. The last script on the texts."""
from newtext import *
import glob,shutil
from ed import ed
S0='w/C_ONE_02'
def rd1(a): return text(S0+'/'+src(a)).replace('\r','')
def wr(a,t): open(S0+'/'+src(a),'w',encoding='latin1',newline='').write(t)
def c(a,*subs,rx=False):
    t=rd1(a)
    for o,n in subs:
        if rx: t,k=re.subn(o,n,t); assert k,(a,o)
        else: assert o in t,(a,o); t=t.replace(o,n)
    wr(a,t)
def line(a,start,new):
    """the comment line that begins with start becomes new ('' = goes)"""
    L=rd1(a).split('\n'); I=[i for i,l in enumerate(L) if l.startswith(start)]; assert len(I)==1,(a,start,I); L[I[0]:I[0]+1]=[new] if new else []; wr(a,'\n'.join(L))
# 008ac180: the text that keeps HEAD's object (onename.py GRADE1), tidied
t=text('w/C_ONE_02.g1/'+src('008ac180')).replace('\r','')
i=t.index('class CScriptThing;\nnamespace std { struct __false_type; }'); j=t.index('{\n    CScriptThing* cur',i)
t=t[:i]+'''namespace std {
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&);
template <> CScriptThing* __fastcall __uninitialized_fill_n(CScriptThing* first, unsigned int n, const CScriptThing& x, const __false_type&)
'''+t[j:].rstrip('\n')+'\n}\n'
t=t.replace('struct __false_type { __false_type() { } };     // STLport empty tag; passed by const reference (one stack slot)','namespace std { struct __false_type { __false_type() { } }; }     // STLport empty tag; passed by const reference (one stack slot)')
wr('008ac180',t)
line('008ac180','// _global::UninitFillN_CScriptThing_008ac180(','// std::__uninitialized_fill_n(CScriptThing* first, unsigned int n, const CScriptThing& x, const __false_type&) -- copy-construct n script-thing handles (share the implementation, bump its count)')
R('006ca8b0','''CEngineTextureMorphSet::ClearAll() -- erase all morphs
Retail: Fable.exe (TLC, VC7.1) function @ 0x006CA8B0, length 13 bytes: mov eax,[ecx+4] ; mov edx,[ecx] ; push eax ; push edx ; call erase ; ret
Callees: std::vector<CEngineTextureMorph>::erase(first, last) @ 0x006CB2D0.''','''
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_CLEARALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureMorph.h"

void CEngineTextureMorphSet::ClearAll()
{
    Morphs.erase(Morphs.begin(), Morphs.end());
}
''')
c('009ae150',('''    protected:
    void LoadDef(''','''protected:
    void LoadDef('''),('''public:                 // 0x009AD6E0
    friend class CUnused_009ae150;
protected:
    CDefPointer<CDefClassBase> InstantiateSubDef(const CCharString& name, unsigned long parentIndex);
public:   // 0x009ADAE0
''','''    CDefPointer<CDefClassBase> InstantiateSubDef(const CCharString& name, unsigned long parentIndex);   // 0x009ADAE0
public:
'''))
c('0078ab20',('''void DestroyHeroLoadRangedWeapon_0078ab20(CCreatureAction_HeroLoadRangedWeapon* p)
{
    p->CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon();
}
''','''namespace {
void DestroyOne(CCreatureAction_HeroLoadRangedWeapon* action)
{
    action->CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon();
}
}
'''),('The function below is only here to make the compiler write the destructor out.','DestroyOne is scaffolding: it makes the compiler write the destructor out, is never called and has no external name.'))
c('005dbda0',('ReadC2DVector()','Read2DVector()'),('CMemoryDataInputStream::Read2DVector','CDataInputStream::Read2DVector'))
c('005dbda0',(r'\n +// 0x00995030\n','\n'),rx=True)
c('006be9d0',(' (catalog `_Push_heap`)',''),(', as labelled',''))
c('00769e20',(' (catalog `_Push_heap`)','')); c('0086a7f0',(' (catalog `_Push_heap`)',''))
c('006bf0e0',('// std::sort_heap(SMusicEntryPair* first, SMusicEntryPair* last, CKeyPairCompareLess comp)','// std::sort_heap(std::pair<long, CMusicManager::CRegisteredMusicEntry>* first, .. last, CKeyPairCompareLess<..> comp)'))
line('00777080','// std::random_shuffle(CUnproven','// std::random_shuffle(long* first, long* last) -- STLport random_shuffle with the default generator: for each i after first, swap *i with first[rand() % (i - first + 1)]')
line('00777080','// Identity (descriptive)','// Callers: CTCShop::GetSaleItemsToPlace 0x00773EE0 and CTCTavernGameSpotTheAddition::FrameUpdate 0x007D8E20.')
line('007ea2d0','// long __fastcall GetNumTargetPoints',''); c('007ea2d0',(r'\n +// external __fastcall method at 0x4bde90[^\n]*',''),rx=True)
c('0080a480',('// _global::_Push_heap(NPlayerTargeting::CTargetPoint*, long, long,','// std::__push_heap(NPlayerTargeting::CTargetPoint*, int, int,'))
c('0086f100',('// std::_Push_heap(','// std::__push_heap('),('landed _Adjust_heap','landed __adjust_heap'))
c('00828160',('// 00828160 std::_Push_heap','// std::__push_heap over std::pair<long, CCountedPointer<CRegionConnectionNode> >'))
c('0088c7c0',('// _global::_Push_heap(SKeyedPair*, long, long, SKeyedPair, SKeyGreater)','// std::__push_heap(std::pair<long, CAIStateGroupBase*>*, int, int, std::pair<long, CAIStateGroupBase*>, CKeyPairCompareGreater<..>)'),('landed _Adjust_heap','landed __adjust_heap'))
c('0082b750',('remove_if<CIsMarkerBoundToThing>','remove_if<CIsMarkerAutoMarker>'))
c('00870980',('CIsDriverEntry','CPred_EntryIsDriver'))
c('00dfde30',('// CRetailVector_CScriptThing_Retail_00dfde30::CRetailVector_CScriptThing_Retail_00dfde30(const CRetailVector_CScriptThing_Retail_00dfde30&) -- std::vector<CScriptThing_Retail> copy constructor','// std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&) -- STLport copy constructor'),(' Named by what it does.',''),('uninitialized_copy into `first`','the element copies into `_M_start`'),('stored as `last`','stored as `_M_finish`'))
c('008e7e10',('// CIconText::HasEnoughIcons()','// NCreatureMode::CModeBriarRoseConcentrate::IsAllowedToHitBriarRose() const'))
c('007770c0',(r'// _global::UninitCopy_KeyCameraRecord36_007770c0\([^)]*\)','// std::__uninitialized_copy(const CTCShop::GoodsPlace* first, const CTCShop::GoodsPlace* last, CTCShop::GoodsPlace* result, const __false_type&)'),(r'0x24-byte key-camera records','0x24-byte goods places'),rx=True)
c('0083b120',(r'// std::_Rb_tree<CUnproven[^\n]*?::find\(CUnprovenKey_0083b120 const &\)','// std::map<EDamageAttribute, CHeroStatIncreaseData>: _Rb_tree::find(const EDamageAttribute&) const'),(r'// Types: unproven[^\n]*\n[^\n]*\n[^\n]*\n',''),rx=True)
line('008aca50','// CRetailVector_poly0xc::','// std::vector<CScriptThing>::_M_clear() -- destroys the script things through their virtual destructor, frees the buffer')
c('008aca50',(r'// Destructor of a retail std::vector[^\n]*\n',''),(r"// element's virtual destructor \(vtable slot 0","// Each element's virtual destructor (vtable slot 0"),(r' The element type is only known by its size and virtual\n// destructor\. One of 19 bodies of this shape\.',''),rx=True)
c('009b1ff0',(' Instance CVectorMap<unsigned long, CRegisteredModeInfo, CKeyPairCompareLess<...> >\n// (manifest label propagated across byte-identical bodies; the instance is pinned only by the 8-byte entry stride).',''))
t=rd1('0086b070'); L=t.split('\n'); I=[i for i,l in enumerate(L) if l.startswith('// Leaf:')]; [L.pop(i) for i in reversed(I[1:])]; wr('0086b070','\n'.join(L))
c('0086b070',('0x0086A7F0 _Push_heap (manifest: _Push_heap<pair<long,CRandomAppearanceMorph::CSkeletalMorph>*,...>,','0x0086A7F0 std::__push_heap over the same pair ('),("the callee's own label; this row's propagated label",'the propagated label'),('in the _Push_heap slot','in the __push_heap slot'),('VC7.1 <algorithm> `_Adjust_heap`; the','the'))
c('007a16f0',('(landed ctor 0x007A0630): Target +0x14, Children +0x4C, MainBeam +0x51, RightHand +0x52. CThing m_type','(landed ctor 0x007A0630): m_tcpTarget +0x14, m_lChildren +0x4C, m_bMainBeam +0x51, m_bRightHand +0x52. CThing type'))
# the component of 0x42
line('00664c60','// CThingCreatureBase::IsAbleToRecover','// CThingCreatureBase::IsAbleToRecoverFromStunned() const -- false while the creature has a KILL_LOCKED event; true otherwise (also when it has no event component)')
line('00664c60',"// the component's bool query",'// CTCEntityEvents::HasEventOfType @ 0x00811340 with 13 = EVENT_KILL_LOCKED.')
c('00664c60',('mode->IsInMode(13)','events->HasEventOfType(..)'))
c('0091e700',("the creature's mode manager holds","the creature has a"),('// mode 0x18 (the child-needs-consoling stance).','// CHILD_HURT_GO_TO_MOTHER event.'),
 ("then the mode manager's HasMode(ulong) @ 0x00811340 (manifest \"CPlayer::HasMode\" is a\n// propagated label; the component at interface 0x42 is a mode holder) whose bool is tested.",'then CTCEntityEvents::HasEventOfType @ 0x00811340 whose bool is tested.'),
 ('`if (GetInterface(&p, 0x42)) { if (p->HasMode(0x18)) return true; } return false;`','nested ifs'))
c('00938960',('and its mode component (interface 0x42) is in neither mode 1 nor mode 6.','and has neither a HIT_BY nor a DIED event.'),("the component's HasMode(long) @ 0x00811340 (twice)",'CTCEntityEvents::HasEventOfType @ 0x00811340 (twice)'),('// No engine header for this class; members','// Members'))
c('00836260',('GetDef and','GetDef and')) if 'GetDef and' in rd1('00836260') else None
for p in glob.glob(S0+'/rebuild/src/compiled/*/*/*.cpp'):
    L=text(p).replace('\r','').split('\n'); I=[i for i,l in enumerate(L) if l.startswith('// Leaf:')]
    if len(I)>1:
        k=max(I,key=lambda i:len(L[i])); a=p[-12:-4]; assert D.get(a,{}).get('right',P[a+'#self']) in [L[i][9:].strip() for i in I],(a,)
        w=D.get(a,{}).get('right',P[a+'#self']); L[I[0]]='// Leaf: '+w; [L.pop(i) for i in reversed(I[1:])]; open(p,'w',encoding='latin1',newline='').write('\n'.join(L)); print('two Leaf lines',a)
