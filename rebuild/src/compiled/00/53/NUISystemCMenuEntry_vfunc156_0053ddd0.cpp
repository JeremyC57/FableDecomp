// Leaf: ?GoBackwards@CMenuEntry@NUISystem@@MAEXXZ
//0053ddd0 NUISystem::CMenuEntry::GoBackwards (inferred method label).
// Layout: secondary CObserver at+4; retailobserver20 versus donor24 (STLset shrink).
// Name fix (agentNF6 2026-11-10): GFGetTime 0x009E1BC0 is ?GFGetTime@@YINXZ (Ego_r.pdb / FableWin.pdb: global __fastcall, double, no arguments).
#include "fable_compiler.h"
#include "engine/CObserver.h"
#include "fable_string.h"
struct RefCount {long Count;void DecRef(){--Count;}long GetRefCount()const{return Count;}};struct RefVirtual {virtual void Slot0()=0;virtual void Delete()=0;};struct Def:RefVirtual,RefCount {unsigned char BeforeFlag[0x20a-8];bool PartOfListTree;unsigned char BeforeClose[0x221-0x20b];bool PCStyle;void Release(){DecRef();if(GetRefCount()==0)Delete();}};
struct DefPointer {Def* Object;FABLE_FORCEINLINE ~DefPointer(){if(Object){Object->Release();Object=0;}}Def* operator->()const{return Object;}};

// Layout: CUIMiscThingsDef SoundBack debug1a4 ->retail19c; CUIDef flags have independent container drift.
struct MiscDef:RefVirtual,RefCount {unsigned char ToSound[0x19c-8];CCharString SoundBack;void Release(){DecRef();if(GetRefCount()==0)Delete();}};
struct MiscPointer {MiscDef* Object;FABLE_FORCEINLINE ~MiscPointer(){if(Object){Object->Release();Object=0;}}MiscDef* operator->()const{return Object;}};

#include <stdlib.h>
double __fastcall GFGetTime();   // 0x009E1BC0 ?GFGetTime@@YINXZ (global, not in NUISystem)
namespace NUISystem {
struct Component {virtual void Slot000()=0;
virtual void Slot001()=0;
virtual void Slot002()=0;
virtual void Slot003()=0;
virtual void Slot004()=0;
virtual void Slot005()=0;
virtual void Slot006()=0;
virtual void Slot007()=0;
virtual void Slot008()=0;
virtual void Slot009()=0;
virtual void Slot010()=0;
virtual void Slot011()=0;
virtual void Slot012()=0;
virtual void Slot013()=0;
virtual void Slot014()=0;
virtual void Slot015()=0;
virtual void Slot016()=0;
virtual void Slot017()=0;
virtual void Slot018()=0;
virtual void Slot019()=0;
virtual void Slot020()=0;
virtual void Slot021()=0;
virtual void Slot022()=0;
virtual void Slot023()=0;
virtual void Slot024()=0;
virtual void Slot025()=0;
virtual void Slot026()=0;
virtual void Slot027()=0;
virtual void Slot028()=0;
virtual void Slot029()=0;
virtual void Slot030()=0;
virtual void Slot031()=0;
virtual void Slot032()=0;
virtual void Slot033()=0;
virtual void Slot034()=0;
virtual void Slot035()=0;
virtual void Slot036()=0;
virtual void Slot037()=0;
virtual void Slot038()=0;
virtual void Slot039()=0;
virtual void Slot040()=0;
virtual void Slot041()=0;
virtual void Slot042()=0;
virtual void Slot043()=0;
virtual void Slot044()=0;
virtual void Slot045()=0;
virtual void Slot046()=0;
virtual void Slot047()=0;
virtual void ChangeState(unsigned long)=0;
virtual void Slot049()=0;
virtual void Slot050()=0;
virtual void Slot051()=0;
virtual void Slot052()=0;
virtual void Slot053()=0;
virtual void Slot054()=0;
virtual void Slot055()=0;
virtual void Slot056()=0;
virtual void Slot057()=0;
virtual void Slot058()=0;
virtual void Slot059()=0;
virtual void Slot060()=0;
virtual void Slot061()=0;
virtual void Slot062()=0;
virtual void Slot063()=0;
virtual void Slot064()=0;
virtual unsigned long GetType()const=0;
virtual void Slot066()=0;
virtual void Slot067()=0;
virtual void Slot068()=0;
virtual void Slot069()=0;
virtual void Slot070()=0;
virtual void Slot071()=0;
virtual void Slot072()=0;
virtual void Slot073()=0;
virtual void Slot074()=0;
virtual void Slot075()=0;
virtual void Slot076()=0;
virtual void Slot077()=0;
virtual void Slot078()=0;
virtual void Slot079()=0;
virtual void Slot080()=0;
virtual void Slot081()=0;
virtual void Slot082()=0;
virtual void Slot083()=0;
virtual void Slot084()=0;
virtual void Slot085()=0;
virtual void Slot086()=0;
virtual void Slot087()=0;
virtual void Slot088()=0;
virtual void Slot089()=0;
virtual void Slot090()=0;
virtual void Slot091()=0;
virtual void Slot092()=0;
virtual void Slot093()=0;
virtual void Slot094()=0;
virtual void Slot095()=0;
virtual void Slot096()=0;
virtual void Slot097()=0;
virtual void Slot098()=0;
virtual void Slot099()=0;
virtual void Slot100()=0;
virtual void Slot101()=0;
virtual void Slot102()=0;
virtual void Slot103()=0;
virtual void Slot104()=0;
virtual void Slot105()=0;
virtual void Slot106()=0;
virtual void Slot107()=0;
virtual DefPointer GetDef()const=0;
virtual void Slot109()=0;
virtual void Slot110()=0;
virtual void Slot111()=0;
virtual void Slot112()=0;
virtual void Slot113()=0;
virtual void Slot114()=0;
virtual void Slot115()=0;
virtual void Slot116()=0;
virtual void Slot117()=0;
virtual void Slot118()=0;
virtual void Slot119()=0;
virtual void Slot120()=0;
virtual void Slot121()=0;
virtual void Slot122()=0;
virtual void Slot123()=0;
virtual void Slot124()=0;
virtual void Slot125()=0;
virtual void Slot126()=0;
virtual void Slot127()=0;
virtual void Slot128()=0;
virtual void Slot129()=0;
virtual void Slot130()=0;
virtual void SetTargetState(unsigned long)=0;
};
struct Observer {virtual void Observer0()=0;unsigned char Data[0x10];};
struct Stack {struct Node {Node* Next;Node* Prev;Component* Object;};Node* Head;FABLE_FORCEINLINE unsigned long size()const{unsigned long n=0;for(Node*p=Head->Next;p!=Head;p=p->Next)++n;return n;}FABLE_FORCEINLINE void pop_front(){Node*p=Head->Next;Node*n=p->Next;Node*previous=p->Prev;previous->Next=n;n->Prev=previous;free(p);}Component* front()const{return Head->Next->Object;}};extern Stack MenuStack_013b8a98;
class CManager { public:
virtual void ManagerSlot00()=0;
virtual void ManagerSlot01()=0;
virtual void ManagerSlot02()=0;
virtual void ManagerSlot03()=0;
virtual void ManagerSlot04()=0;
virtual void RemoveObserver(Observer*)=0;
virtual void ManagerSlot06()=0;
virtual void ManagerSlot07()=0;
virtual void ManagerSlot08()=0;
virtual void ManagerSlot09()=0;
virtual void ManagerSlot10()=0;
virtual void ManagerSlot11()=0;
virtual void ManagerSlot12()=0;
virtual void ManagerSlot13()=0;
virtual void ManagerSlot14()=0;
virtual void ManagerSlot15()=0;
virtual void ManagerSlot16()=0;
virtual void ManagerSlot17()=0;
virtual void ManagerSlot18()=0;
virtual void ManagerSlot19()=0;
virtual void ManagerSlot20()=0;
virtual void ManagerSlot21()=0;
virtual void ManagerSlot22()=0;
virtual void ManagerSlot23()=0;
virtual void ManagerSlot24()=0;
virtual void Action25(unsigned long)=0;
virtual void ManagerSlot26()=0;
virtual void ManagerSlot27()=0;
virtual void Action28(unsigned long)=0;
virtual void ManagerSlot29()=0;
virtual void ManagerSlot30()=0;
virtual void ManagerSlot31()=0;
virtual void ManagerSlot32()=0;
virtual void ManagerSlot33()=0;
virtual void ManagerSlot34()=0;
virtual void ManagerSlot35()=0;
virtual void ManagerSlot36()=0;
virtual void ManagerSlot37()=0;
virtual void ManagerSlot38()=0;
virtual void ManagerSlot39()=0;
virtual void PlaySoundW(CCharString&,long)=0;
virtual void ManagerSlot41()=0;
virtual MiscPointer GetMiscThingsDef()=0;
static CManager* __fastcall GetInstance();};
struct ActionList {struct Node {Node* Next;Node* Prev;unsigned long Value;};Node* Head;};
class CMenuEntry:public Component,public Observer { public:unsigned char BeforeTime[0x30-0x18];unsigned long CurrentTime;unsigned char BeforeParent[0xc8-0x34];Component* Parent;unsigned char BeforeLast[0x194-0xcc];unsigned long LastTime;unsigned long Unknown198;ActionList* Actions28;ActionList* Actions25;unsigned char BeforeState[8];unsigned long TargetState;protected:
virtual void GoBackwards();
public:
};
class CRedefinerList { public:static void __fastcall Cancel();};extern double LastMenuTime_013b8aa0;
void CMenuEntry::GoBackwards(){if(Parent&&Parent->GetType()==8){CRedefinerList::Cancel();if(!Parent->GetDef()->PartOfListTree){SetTargetState(TargetState);LastTime=CurrentTime;return;}}
if(MenuStack_013b8a98.size()>1){CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundBack,1);bool immediate=GetDef()->PCStyle;if(immediate)MenuStack_013b8a98.front()->ChangeState(0);else MenuStack_013b8a98.front()->ChangeState(6);MenuStack_013b8a98.pop_front();MenuStack_013b8a98.front()->ChangeState(3);if(Actions28)for(ActionList::Node*p=Actions28->Head->Next;p!=Actions28->Head;p=p->Next)CManager::GetInstance()->Action28(p->Value);if(Actions25)for(ActionList::Node*p=Actions25->Head->Next;p!=Actions25->Head;p=p->Next)CManager::GetInstance()->Action25(p->Value);CManager::GetInstance()->RemoveObserver(this);}
SetTargetState(TargetState);LastTime=CurrentTime;LastMenuTime_013b8aa0=GFGetTime();}
}