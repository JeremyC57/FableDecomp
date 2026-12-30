from hx import *
E('005bf414',('struct CTCInventoryBase_Retail {','namespace NInventory {\nclass CTCInventoryBase {'),('    void UpdateItemStatsForThing(const CThing& thing);\n};\n','protected:\n    void UpdateItemStatsForThing(const CThing& thing);\n};\n}\n'),('CTCInventoryBase_Retail::Upd','NInventory::CTCInventoryBase::Upd'))
T('005dc000',d('CDEFSTRINGTABLE CCHARSTRING ANIMCOMPONENT DEF_CLASS_BASE CIVCOUNTEDPOINTER CANIMATIONENTRY_GETROTATIONBETWEENTIMES_ONE')+i('CAnimationEntry')+'''
namespace {
void __fastcall GetRotationInAnimationBetweenTimes(long bankIndex, float& rotation, float startTime, float endTime);   // 0x005DB6B0, of the same file in retail
}

void CAnimationEntry::GetRotationInAnimationBetweenTimes(float startTime, float endTime, float& rotation) const
{
    ::GetRotationInAnimationBetweenTimes(BankIndex, rotation, startTime, endTime);
}
''','CAnimationEntry::GetRotationInAnimationBetweenTimes(float, float, float&) const -- hands the bank index to the file\'s own function')
E('005db6b0',('void __fastcall GetRotationInAnimationBetweenTimes(long bankIndex, float& rotation, float startTime, float endTime)\n{','namespace {\nvoid __fastcall GetRotationInAnimationBetweenTimes(long bankIndex, float& rotation, float startTime, float endTime)\n{'))
t=text(ST+src('005db6b0')); put('005db6b0',t.rstrip('\n')+'\n}\n')
CP='STLP_COPY_NOINLINE STLP_COPY_PTRS_FALSE_NOINLINE'
CB='STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_PASS22_COPY_BACKWARD_FASTCALL THEME_FILL_HELPERS_PASS30'
CA='STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_PASS22_COPY_BACKWARD_FASTCALL STLP_COPY_BACKWARD_FORCEINLINE'
def fw(a,kind,ty,inc,arg='T',title=None,df='',pre=''):
    n={'cp':'__copy_ptrs','cb':'__copy_backward_ptrs','ca':'__copy_backward_aux'}[kind]
    c=('#include "fable_compiler.h"\n' if kind=='ca' else '')+SZ+d(df+' '+(CP if kind=='cp' else CA if kind=='ca' else CB))+i(inc)+pre
    c+='typedef %s TElem;\n'%ty
    if kind=='ca': c+='''
namespace std {
template <class I, class O> O FABLE_FASTCALL __copy_backward_aux(I first, I last, O result, const __true_type&)
{
    return __copy_backward_ptrs(first, last, result, __false_type());
}
}
'''
    c+='template TElem* FABLE_FASTCALL std::%s(%s, %s, TElem*, const std::%s&);\n'%(n,arg,arg,'__true_type' if kind=='ca' else '__false_type')
    T(a,c,'std::%s over %s -- hands the range to the counted loop'%(n,ty),drop=('Forwarder','forward','Helper'))
HA='rebuild_abi.h EHeroAbility stlport/fable_containers.h'
fw('005f823b','cp','EHeroAbility',HA,'TElem*')
fw('005f8250','cp','std::pair<long, EHeroAbility>',HA,'TElem*')
fw('005f8310','cp','std::pair<long, EHeroAbility>',HA,'const TElem*')
fw('005f870c','cb','std::pair<long, EHeroAbility>',HA,'TElem*')
fw('005f8721','cb','std::pair<long, long>','rebuild_abi.h stlport/fable_containers.h','TElem*')
fw('005f8dfd','ca','std::pair<long, EHeroAbility>',HA,'TElem*')
fw('005f8e58','ca','std::pair<long, long>','rebuild_abi.h stlport/fable_containers.h','TElem*')
fw('00655705','cb','C2DCoordI','rebuild_abi.h C2DCoordI stlport/fable_containers.h','TElem*')
IPE='rebuild_abi.h CIntelligentPointer stlport/fable_containers.h'
PE='namespace NParticleEngine { class CParticleEmitter; }\n'
fw('00655df6','cp','CIntelligentPointer<NParticleEngine::CParticleEmitter>',IPE,'TElem*',df='CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN',pre=PE)
fw('00655e2b','cb','CIntelligentPointer<NParticleEngine::CParticleEmitter>',IPE,'TElem*',df='CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN',pre=PE)
fw('00655e0b','cp','std::pair<C3DVector, CCharString>','rebuild_abi.h fable_string.h C3DVector stlport/fable_containers.h','TElem*',df='CCHARSTRING')
T('0065571a',SZ+d('CHUNK_READER_PASS29 STLP_UNINIT_FALSE_FASTCALL_DECL')+i('C2DCoordI stlport/fable_containers.h')+'template C2DCoordI* __fastcall std::uninitialized_fill_n<C2DCoordI*, unsigned int, C2DCoordI>(C2DCoordI*, unsigned int, const C2DCoordI&);\n','std::uninitialized_fill_n over C2DCoordI')
def pb(a,ty,inc,df=''):
    T(a,SZ+d(df)+i(inc)+'template void std::list<%s >::push_back(const %s&);\n'%(ty,ty),'std::list<%s>::push_back -- inserts before the end'%ty)
pb('005f8f50','EHeroAbility','EHeroAbility stlport/fable_containers.h')
SB='DEF_CLASS_BASE CENGINEPERSISTENTPRIMITIVEBASE CPLAYERGUI CPLAYERGUI_GUIMODE NPLAYERGUI_CMULTISTATBAR_PASS23 NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23'
pb('00655f36','NPlayerGui::CMultiStatBar::CStatUpdate','fable_string.h CRGBColour NPlayerGui_CMultiStatBar',SB)
pb('00655f62','NPlayerGui::CAutoPickupBar::CAutoPickup','fable_string.h CRGBColour NPlayerGui_CAutoPickupBar',SB)
T('005f9ea5',SZ+d('STLP_MAP STLP_TREE_BOUNDS_OUTOFLINE')+i('EHeroAbility stlport/fable_map.h')+'''namespace NUISystem { class CComponent; }
template NUISystem::CComponent*& std::map<EHeroAbility, NUISystem::CComponent*>::operator[](const EHeroAbility&);
''')
T('00617d30',d('CTHING CTHING_PEEKTCDRIVER_PLAIN_INLINE CTCDRIVERBASE')+i('CThing CTCDRegionExit')+'template bool CThing::PeekTCDriver<const CTCDRegionExit>(const CTCDRegionExit** result) const;\n','CThing::PeekTCDriver<const CTCDRegionExit>(const CTCDRegionExit**) const -- the region exit driver of a thing that has one')
T('00618ca0','#include <new>\n'+d('CCHARSTRING CWIDESTRING DEF_CLASS_BASE CTCBASE STLP_VECTOR_OVERFLOW_DECL_ONLY')+i('CTCInventoryMap')+'template void std::vector<CTCInventoryMap::CUIMiniMapMarker>::push_back(const CTCInventoryMap::CUIMiniMapMarker&);\n')
CE='typedef CCountedPointer<CCombatActionBase::CStrikeEvent> TElem;\n'
T('0062e820',d('BASE_OBJECT CINTELLIGENTPOINTER CCOMBATACTIONBASE_STRIKEEVENT CCREATUREACTIONBASE STLP_LIST STLP_LIST_CLEAR_OUTOFLINE')+i('CCombatActionBase stlport/fable_containers.h')+CE+'template std::_List_base<TElem, std::allocator<TElem> >::~_List_base();\n','the base destructor of the list of strike events -- clear(), then the end node goes',drop=('CActiveFile',))
T('0062e8e0',d('BASE_OBJECT CINTELLIGENTPOINTER CCOMBATACTIONBASE_STRIKEEVENT CCREATUREACTIONBASE STLP_LIST STLP_LIST_CLEAR_OUTOFLINE')+i('CCombatActionBase stlport/fable_containers.h')+CE+'template std::list<TElem>::~list();\n','the destructor of the list of strike events -- the base destructor, expanded',drop=('CActiveFile',))
T('006327a0','#include "fable_compiler.h"\n'+d('CPERSISTCONTEXT CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY')+i('CPersistContext')+'''namespace NUISystem { enum ETableSprites; }
template void CPersistContext::TransferMap<long, NUISystem::ETableSprites>(std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites>, std::allocator<std::pair<const NUISystem::ETableSprites, long> > >&);
''')
T('00632af0','#include "fable_compiler.h"\n'+d('CPERSISTCONTEXT CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY')+i('CPersistContext')+'''template void CPersistContext::TransferMap<CCharString, unsigned long>(std::map<unsigned long, CCharString, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, CCharString> > >&);
''')
T('00640040',d('CDISPLAYVIEWMANAGER_CTOR_ONE')+i('CDisplayViewManager')+'''
CDisplayViewManager::CDisplayViewManager()
    : PCurrentView_Data(0), PCurrentView_Info(0)
{
}
''','CDisplayViewManager::CDisplayViewManager() -- no current view')
