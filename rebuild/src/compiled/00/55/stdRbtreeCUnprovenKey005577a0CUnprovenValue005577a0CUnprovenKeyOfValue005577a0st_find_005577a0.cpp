// public: struct std::_Rb_tree_iterator<struct std::pair<unsigned long const, class CCharString>, struct std::_Const_traits<struct std::pair<unsigned long const, class CCharString>>> __thiscall std::_Rb
// Leaf: ??$find@K@?$_Rb_tree@KU?$pair@$$CBKVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBKVCCharString@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCCharString@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCCharString@@@std@@U?$_Const_traits@U?$pair@$$CBKVCCharString@@@std@@@2@@1@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005577A0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00556A40 (NUISystem::CRedefinerList::GenerateListItems) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?find@?$_Rb_tree@UCUnprovenKey_005577a0@@UCUnprovenValue_005577a0@@UCUnprovenKeyOfValue_005577a0@@U?$less@UCUn....
// Model: the caller 0x00556A40's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CMANAGER
#include "engine/CActionInputControl.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/NUISystem_CManager.h"
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CCountedPointer<NUISystem::CComponent>::CCountedPointer(NUISystem::CComponent* data): Data(data)
{
    if (data) Info=new CCPPointerInfo(1,DeleteData,Data);
    else Info=0;
}
template<> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData()
{
    if(Info) {
        --Info->RefCount;
        if(Info->RefCount==0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data=0;
    Info=0;
}
template<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); }
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
namespace std {
template<> inline void list<NUISystem::CKeyRedefiner*>::remove(NUISystem::CKeyRedefiner* const& value)
{
    iterator first=begin(),last=end();
    while(first!=last) {
        iterator next=first;
        ++next;
        if(value==*first) erase(first);
        first=next;
    }
}
}
namespace NUISystem {
inline CKeyRedefiner* CRedefinerList::FindRedefinerForAlias(EGameAction action, std::list<CKeyRedefiner*>& rList, CKeyRedefiner::EGameActionSubType subType) const
{
    for(std::list<CKeyRedefiner*>::iterator it=rList.begin(); it!=rList.end(); ++it)
        if((*it)->GetAction()==action && (*it)->GetSubType()==subType)
            return *it;
    return 0;
}
inline bool CRedefinerList::IsRedefinableControl(const CActionInputControl& inputControl) const
{
    switch (inputControl.ControllerType) {
    case CONTROLLER_KEYBOARD: switch(inputControl.KeyboardKey) { case KB_ESC: return false; } break;
    case CONTROLLER_XBOX_PAD: return false;
    case CONTROLLER_MOUSE: switch(inputControl.MouseButton) { case MOUSE_BUTTON_NULL_CONTROL: case MOUSE_MOVEMENT: case MOUSE_WHEEL_MOVEMENT: return false; } break;
    case CONTROLLER_NONE: return false;
    }
    return true;
}
inline void CRedefinerList::AddAlias(const std::map<unsigned long,unsigned long>::const_iterator& alias,std::list<CKeyRedefiner*>& rList,CKeyRedefiner::EGameActionSubType subType)
{
    CKeyRedefiner* pKeyRedefiner=FindRedefinerForAlias((EGameAction)alias->second,rList,subType);
    if(pKeyRedefiner) pKeyRedefiner->AddAlias((EGameAction)alias->first);
}
}
template std::_Rb_tree_iterator<std::pair<unsigned long const, CCharString>, std::_Const_traits<std::pair<unsigned long const, CCharString> > > std::_Rb_tree<unsigned long, std::pair<unsigned long const, CCharString>, std::_Select1st<std::pair<unsigned long const, CCharString> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CCharString> > >::find<unsigned long>(unsigned long const &) const;
