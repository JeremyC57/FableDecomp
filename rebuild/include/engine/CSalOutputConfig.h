#ifndef FABLE_CSALOUTPUTCONFIG_H
#define FABLE_CSALOUTPUTCONFIG_H
// CSalOutputConfig: the GameCODA SAL output-configuration base (CSalPlatform::m_pOutputConfig, +0x188).
// Source: GameCODA SDK 2.10 CODAApiDbg.lib CodeView (/Z7 .debug$T, LF_CLASS CSalOutputConfig, sizeof 8): base CCodaObjectBase @+0,
//   virtuals in field-list order ~CSalOutputConfig, Create, Release, Update, Set; non-virtual Get; +4 m_outputConfig : COUTPUTCONFIG.
// Signatures and access letters: CODAApi.lib (Release) SalPlatform.obj symbols ??0CSalOutputConfig@@QAE@XZ, ??1CSalOutputConfig@@UAE@XZ,
//   ?Get@CSalOutputConfig@@QBE?AW4COUTPUTCONFIG@@XZ, ?Set@CSalOutputConfig@@UAE_NXZ; Create / Release / Update are __purecall in
//   ??_7CSalOutputConfig@@6B@ (slots 1-3), spelled from the overrides of the one derived class CSalOutputConfigDs
//   (?Create@CSalOutputConfigDs@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z, ?Release@CSalOutputConfigDs@@UAEXXZ, ?Update@CSalOutputConfigDs@@UAE_NXZ).
// Inline bodies: every out-of-line member above is a pick-any (selection 2) COMDAT in SalPlatform.obj, i.e. header-inline in the SDK:
//   ctor (16 bytes) stores the vftable and m_outputConfig = 0x80000000 (C_OUTPUT_UNKNOWN); ~ (7 bytes) is empty (base vftable store);
//   Get (4 bytes) returns m_outputConfig; Set (3 bytes) returns false.
#include "engine/CCodaObjectBase.h"
#include "engine/CodaProcessingTypes.h"
struct _GUID;
struct HWND__;
class CSalOutputConfig:public CCodaObjectBase {
public:
 CSalOutputConfig():m_outputConfig(C_OUTPUT_UNKNOWN){}
 virtual ~CSalOutputConfig(){}
 virtual bool Create(const _GUID*,HWND__*,bool)=0;
 virtual void Release()=0;
 virtual bool Update()=0;
 COUTPUTCONFIG Get()const{return m_outputConfig;}
#ifndef FABLE_RETAIL_CSALOUTPUTCONFIG_DS   // retail's vtables 0x012B5BA0 / 0x012B5BB0 have four slots: Set came with a later SDK
 virtual bool Set(){return false;}
#endif
protected:
 COUTPUTCONFIG m_outputConfig;
};
#ifdef FABLE_RETAIL_CSALOUTPUTCONFIG_DS
// Retail opt-in (rows 0x00C3E3C0 .. 0x00C3E510, 0x00C53260, 0x00C53310, 0x00C53340; default off): the DirectSound form, SDK 2.10 CSalOutputConfigDs
// (SalOutputConfigDs.obj), 12 bytes, vtable 0x012B5BB0: ??_G, Create, Release, Update.
struct IDirectSound;
class CSalOutputConfigDs:public CSalOutputConfig {
public:
 CSalOutputConfigDs():m_pDs(0){}
 virtual bool Create(const _GUID*,HWND__*,bool);
 virtual void Release();
 virtual bool Update();
private:
 IDirectSound* m_pDs;                              // +0x08
};
#endif
#endif
