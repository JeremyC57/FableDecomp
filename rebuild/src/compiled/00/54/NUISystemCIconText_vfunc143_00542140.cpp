// NUISystem::CIconText::SetValue(unsigned long id) -- show the text entry with this number
// Leaf: ?SetValue@CIconText@NUISystem@@UAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00542140. Identity: slot 143 of the NUISystem::CIconText vtable 0x012470CC; Ego_r.pdb / FableWin.pdb spell the function as above.
#include "fable_compiler.h"
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x013BCA24 is CWideString::NullString (?NullString@CWideString@@2V1@A, public static;
//   Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CWideString::NullString'', initializer 0x01223DA0 landed by agentFAM09); was Empty_013bca24.
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING   // fable_string.h: public static CWideString::NullString
#include "fable_string.h"
struct RefCount {mutable long References;void DecRef()const{--References;}long GetRefCount()const{return References;}};struct IVPointeeVirtual {virtual void Slot0()=0;virtual void Delete()const=0;};namespace NGameText { class CTextEntry:public IVPointeeVirtual,public RefCount { public:CWideString GetText()const;void Release()const{DecRef();if(GetRefCount()==0)Delete();}}; }
template <class T> class CIVCountedPointer { public:T* Object;FABLE_FORCEINLINE ~CIVCountedPointer(){if(Object){Object->Release();Object=0;}}operator bool()const{return Object!=0;}T* operator->()const{return Object;}};
namespace NGameText {
class CDataBankTextEntry;
class CDataBank { public:const CDataBankTextEntry* GetTextInfo(unsigned long)const;CIVCountedPointer<const CTextEntry> GetPTextEntry(unsigned long,bool)const;};
}
using NGameText::CDataBank;
// GetTextDataBank is an inferred inline accessor name; offsets14/60 are retail evidence.
struct Game {unsigned char Pad[0x14];CDataBank* Manager;FABLE_FORCEINLINE CDataBank* GetTextDataBank()const{return Manager;}};extern Game* Game_013b86a0;
// NF230 (2026-11-22, q12621): 0x013B871C is ?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A (private static; Ego_d.pdb LF_STMEMBER
//   private; the header's spelling) read through the header's inline CNewFrontendGameComponent::Get() (FableWin.pdb ?Get@CNewFrontendGameComponent@@SIPAV1@XZ),
//   the bank (m_pTextBank +0x60) through GetTextBank() (FableWin.pdb ?GetTextBank@CNewFrontendGameComponent@@QBEABVCDataBank@NGameText@@XZ),
//   as 0x0041CFB2 / 0x00446720 do; was the row-local `struct System` stand-in and ?System_013b871c@@3PAUSystem@@A.
#include "engine/CNewFrontendGameComponent.h"
namespace NUISystem {class CIconText { public:
virtual void Slot000()=0;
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
virtual void Slot048()=0;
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
virtual void Slot065()=0;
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
virtual void Slot108()=0;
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
virtual void Slot131()=0;
virtual void Slot132()=0;
virtual void Slot133()=0;
virtual void Slot134()=0;
virtual void Slot135()=0;
virtual void Slot136()=0;
virtual void Slot137()=0;
virtual void Slot138()=0;
virtual void Slot139()=0;
virtual void Slot140()=0;
virtual void Slot141()=0;
virtual void Slot142()=0;
virtual void SetValue(unsigned long);
virtual void Slot144()=0;
virtual void Slot145()=0;
virtual void Slot146()=0;
virtual void Slot147()=0;
virtual void Slot148()=0;
virtual void Slot149()=0;
virtual void UpdateText()=0;
unsigned char BeforeText[0x15c-4];CWideString Text;
};
void CIconText::SetValue(unsigned long id){
 if(id>0 && Game_013b86a0){if(Game_013b86a0->GetTextDataBank()->GetTextInfo(id)&&Game_013b86a0->GetTextDataBank()->GetPTextEntry(id,true))Text=Game_013b86a0->GetTextDataBank()->GetPTextEntry(id,true)->GetText();else Text=CWideString::NullString;}
 else if(id>0 && CNewFrontendGameComponent::Get()){if(CNewFrontendGameComponent::Get()->GetTextBank().GetTextInfo(id)&&CNewFrontendGameComponent::Get()->GetTextBank().GetPTextEntry(id,true))Text=CNewFrontendGameComponent::Get()->GetTextBank().GetPTextEntry(id,true)->GetText();else Text=CWideString::NullString;}
 else Text=CWideString::NullString;
 UpdateText();
}
}