// CEngineResourceManagerNative::SetupVertexShaderResource -- open vertex bank with flags0x48, replace counted shader resource, bind bank/input. Retail00b3b6d0 complete225bytes. Donor shared resource-manager/bank headers differ: native banks+960 size128, resources+29c0 size8. Nativeview same reviewed00b3b0c0. Callees98b860CreateResource,A5D7C0OpenShaderBank,A5D8B0SetVertexShaderInput,BFE9BCoperator delete; global1436e14. Shared fable_string.h models CCharString; no shaderresource/shader-render-manager headers. Bank virtualslot1 OpenReadOnly009d06f0; callback98ba10 accepts resource in ecx.
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __forceinline inline
#define __cdecl
#endif
#ifdef _MSC_VER
#include "engine/CEngineResourceManager.h"
#include "engine/CShaderDataBank.h"
#include "fable_string.h"
#endif
void __cdecl operator delete(void*); //00bfe9bc
#ifndef _MSC_VER
class CCharString { public:CCharString();~CCharString();void* Storage;};
#endif
enum EShaderBankNo {SHADER_BANK_DEFAULT=0};
class CCharString;class CVertexShaderInput;struct CShaderDataBankNative;
// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A5D7C0 ?OpenShaderBank@CShaderResource@@QAEXPBVCShaderDataBank@@@Z (was ?OpenShaderBank@CShaderResource@@QAEXPBUCShaderDataBankNative@@@Z)
class CShaderResource { public:void OpenShaderBank(CShaderDataBank const*);void SetVertexShaderInput(const CVertexShaderInput&);}; //00a5d7c0,00a5d8b0
struct CCountedObject {void Destroy();};
struct CCPPointerInfoNative {unsigned long RefCount;void (CCountedObject::*DeleteFunc)();CCountedObject* Data;};
struct CShaderResourcePointer {
 CShaderResource* Data;CCPPointerInfoNative* Info;
 CShaderResourcePointer():Data(0),Info(0){}
 CShaderResourcePointer(const CShaderResourcePointer& p):Data(p.Data),Info(p.Info){if(Info)++Info->RefCount;}
 FABLE_FORCEINLINE ~CShaderResourcePointer(){Release();}
 FABLE_FORCEINLINE void Release(){if(Info){--Info->RefCount;if(Info->RefCount==0){(Info->Data->*Info->DeleteFunc)();operator delete(Info);}}}
 FABLE_FORCEINLINE CShaderResourcePointer& operator=(const CShaderResourcePointer& p){CCPPointerInfoNative* info=p.Info;CShaderResource* data=p.Data;if(Info!=info){Release();Data=data;Info=info;if(Info)++Info->RefCount;}return *this;}
};
struct CShaderDataBankNative {virtual ~CShaderDataBankNative();virtual bool OpenReadOnly(const CCharString&,unsigned long);unsigned char NativeMembers[0x124];};
class CShaderRenderManager { public:CShaderResourcePointer CreateResource();}; //0098b860
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; } //01436e14
struct CEngineResourceManagerNative {unsigned char EarlierMembers[0x960];CShaderDataBankNative VShaderBanks[27];unsigned char PixelShaderAndOtherData[0x128];CShaderResourcePointer VShaderResources[27];void SetupVertexShaderResource(EShaderBankNo bank,const CCharString&,const CVertexShaderInput&);};
void CEngineResourceManagerNative::SetupVertexShaderResource(EShaderBankNo bank,const CCharString& name,const CVertexShaderInput& input){
 CShaderDataBankNative* shaderBank=&VShaderBanks[bank];shaderBank->OpenReadOnly(name,0x48);
 VShaderResources[bank]=NEngineInternal::GPShaderRenderManager->CreateResource();
 VShaderResources[bank].Data->OpenShaderBank(reinterpret_cast<CShaderDataBank const*>(shaderBank));
 VShaderResources[bank].Data->SetVertexShaderInput(input);
}