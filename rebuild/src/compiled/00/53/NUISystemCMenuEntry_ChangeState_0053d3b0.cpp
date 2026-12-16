// CMenuEntry::ChangeState -- parent selected children, execute state actions, and clear PC hover on unselection.
// Leaf: ?ChangeState@CMenuEntry@NUISystem@@UAEXK@Z
// Native0053D3B0 length246. Actual donor CComponent retained; vector12 makes nativeChildrenB0 versus donorB8.
// CChangingStateComponent::ChangeState52CF40; nativeMenuVT124662C slots51 SetParent52F330,108 LoadAndReturnDef530EC0,
// 131 ExecuteActions5309B0,144 OnUnhovered53D970. PDB signatures donor5A8EF0,5AA830,5AAFF0,5B6CF0.
// Native CUIDef::PCStyle221 versus donor255; CHoverable::WasHovered160 versus donor190; action pointers1A8/1B4 vs1D8/1E4.
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include <stddef.h>
#include "engine/CIVCountedPointeeBase.h"
#define CComponent CComponentDonor
#include "engine/_quarantine/CComponent.h"
#undef CComponent
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0052CF40 ?ChangeState@CChangingStateComponent@NUISystem@@UAEXK@Z (was ?BaseChangeState@CMenuEntry@NUISystem@@QAEXK@Z)
namespace NUISystem { class CChangingStateComponent { public: virtual void ChangeState(unsigned long); }; }
namespace NUISystem {
class CUIDef:public CIVCountedPointeeBase { public:
 unsigned char DefinitionData[0x221-8];bool PCStyle;
 typedef void(CUIDef::*DeleteMethod)()const;
 FABLE_FORCEINLINE void ReleaseReference()const {CUIDef*p=const_cast<CUIDef*>(this);--p->IVRefCount;if(static_cast<long>(p->IVRefCount)==0)(this->*static_cast<DeleteMethod*>(__vftable)[1])();}
};
struct DefinitionPointer {
 const CUIDef*Object;
 DefinitionPointer(const CUIDef*p=0):Object(p){if(p)++const_cast<CUIDef*>(p)->IVRefCount;}
 DefinitionPointer(const DefinitionPointer&p):Object(p.Object){if(Object)++const_cast<CUIDef*>(Object)->IVRefCount;}
 ~DefinitionPointer(){if(Object){Object->ReleaseReference();Object=0;}}
 const CUIDef*operator->()const{return Object;}
};
class CComponent;
struct ChildPointer {CComponent*Data;void*CountInfo;};
struct ChildArray {ChildPointer*First,*Last,*Limit;unsigned long size()const{return Last-First;}};
struct ActionList;
class CComponent { public:
 virtual void v00();unsigned char ComponentData[0xb0-4];ChildArray Children;
 typedef void(CComponent::*ParentMethod)(CComponent*);
 FABLE_FORCEINLINE void SetParent(CComponent*p){(this->*(*reinterpret_cast<ParentMethod**>(this))[51])(p);}
};
class CMenuEntry:public CComponent { public:
 unsigned char StateComponentData[0x160-0xbc];bool WasHovered;unsigned char MenuData[0x1a8-0x161];
 ActionList*PActionsOnSelected;ActionList*PActionsOnBack;ActionList*PPreActions;ActionList*PActionsOnUnselected;
 typedef DefinitionPointer(CMenuEntry::*DefinitionMethod)()const;
 typedef void(CMenuEntry::*ActionsMethod)(ActionList*);
 typedef void(CMenuEntry::*UnhoverMethod)();
 virtual void ChangeState(unsigned long);
};
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(offsetof(CMenuEntry,Children)==0xb0);
FABLE_STATIC_ASSERT(offsetof(CMenuEntry,WasHovered)==0x160);
FABLE_STATIC_ASSERT(offsetof(CMenuEntry,PActionsOnSelected)==0x1a8);
FABLE_STATIC_ASSERT(offsetof(CMenuEntry,PActionsOnUnselected)==0x1b4);
FABLE_STATIC_ASSERT(offsetof(CUIDef,PCStyle)==0x221);
FABLE_STATIC_ASSERT(sizeof(CMenuEntry::DefinitionMethod)==4);
FABLE_STATIC_ASSERT(sizeof(CComponent::ParentMethod)==4);
FABLE_STATIC_ASSERT(sizeof(CUIDef::DeleteMethod)==4);
#endif
void CMenuEntry::ChangeState(unsigned long state){
 switch(state){
 default:reinterpret_cast<NUISystem::CChangingStateComponent*>(this)->NUISystem::CChangingStateComponent::ChangeState(state);break;
 case 4:
  (this->*(*reinterpret_cast<ActionsMethod**>(this))[131])(PActionsOnUnselected);
  reinterpret_cast<NUISystem::CChangingStateComponent*>(this)->NUISystem::CChangingStateComponent::ChangeState(4);
  if((this->*(*reinterpret_cast<DefinitionMethod**>(this))[108])()->PCStyle){
   (this->*(*reinterpret_cast<UnhoverMethod**>(this))[144])();WasHovered=false;
  }
  break;
 case 3:
  for(unsigned long i=0;i<Children.size();++i)Children.First[i].Data->SetParent(this);
  (this->*(*reinterpret_cast<ActionsMethod**>(this))[131])(PActionsOnSelected);
  reinterpret_cast<NUISystem::CChangingStateComponent*>(this)->NUISystem::CChangingStateComponent::ChangeState(3);break;
 }
}
}