// NCreatureMode::CModeGuildmasterPowerUpHeal::CModeGuildmasterPowerUpHeal(CThing& thing,float seconds) -- initialise the power-up filter, empty effect lists and duration.
// Leaf: ??0CModeGuildmasterPowerUpHeal@NCreatureMode@@QAE@AAVCThing@@M@Z
// Naming (NF524, 2026-11-30; T1 order 1866, R522-7 rename inside the row-local model): the local CCharString(const char*, int) takes
//   long, the Ego_r.pdb / FableWin.pdb spelling ??0CCharString@@QAE@PBDJ@Z (0x0099EBF0) that rebuild/include/fable_string.h declares
//   (same width; no member, vfptr or layout change). The model's debt stays.
// Naming wave 18: the global stand-in g_FramesPerSecond_01375550 (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Grade: RELOCATION_MATCH over the true extent 0x008DB030..0x008DB0D6 (166 bytes, ret 8; retry wave 2 sec4: the parked
//   source already matched once graded over the real length, no edit)
// Identity: proven; own RTTI 012685BC and exact PDB NCreatureMode ctor(CThing&,float); original GLOBAL CModeStandBase ctor00861E00 and nested CTCCreatureModeManager::CModeBase; CAnimFilterOfGroup vtable01267568/GroupCRC+112; POWER_UP literal, real CCRC::Calc004014A0; own FPS global01375550 descriptive existing name.
// Layout: generated mode header flattens original virtual base chain and uses donor vectors; local actual nested mode-base28/global stand-base104, Filter12/Timer4, vectors12 each. No CAnimFilterOfGroup/CAnimFilterBase headers; real virtual filter plus named Group/GroupCRC. Only CCharStringData first two fields accessed, remaining counted storage external.
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __fastcall
#define __forceinline inline
#endif
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CThing;class CThingAICreature;class CCharStringData{public:const char* PData;unsigned long StringLength;};class CCharString{public:CCharStringData* PStringData;CCharString();CCharString(const char*,long=-1);~CCharString();CCharString const& operator=(CCharString const&a0);long GetLength()const{return PStringData==0?0:(long)PStringData->StringLength;}const char* GetAsCharArray()const{return PStringData==0?"":PStringData->PData;}};class CCRC{public:static unsigned long __fastcall Calc(unsigned long,const void*,unsigned long);};
class CAnimFilterBase{public:virtual ~CAnimFilterBase(){} };class CAnimFilterOfGroup:public CAnimFilterBase{public:CCharString Group;unsigned long GroupCRC;FABLE_FORCEINLINE CAnimFilterOfGroup(const CCharString& name):Group(){Group=name;GroupCRC=CCRC::Calc(0,name.GetAsCharArray(),name.GetLength());}};
class CTCCreatureModeManager{public:class CModeBase{public:virtual ~CModeBase(){}CThing* ParentThing;unsigned char _unmodeled08[0x1c-8];};};class CModeStandBase:public CTCCreatureModeManager::CModeBase{public:unsigned char _unmodeled1C[0x68-0x1c];CModeStandBase(CThing&);};
namespace std{template<class T>class allocator{};template<class V,class T,class Al>class _STLP_alloc_proxy:public Al{public:V _M_data;};template<class T,class Al>class _Vector_base{public:T* _M_start;T* _M_finish;_STLP_alloc_proxy<T*,T,Al> _M_end_of_storage;_Vector_base():_M_start(0),_M_finish(0){_M_end_of_storage._M_data=0;}};template<class T,class Al=allocator<T> >class vector:public _Vector_base<T,Al>{public:vector(){}};}
template<class T>class CIntelligentPointer;
namespace NCreatureMode{class CModeGuildmasterPowerUpHeal:public CModeStandBase{public:CAnimFilterOfGroup Filter;long Timer;std::vector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters;std::vector<CIntelligentPointer<CThingAICreature> > Guards;CModeGuildmasterPowerUpHeal(CThing&,float);};CModeGuildmasterPowerUpHeal::CModeGuildmasterPowerUpHeal(CThing& thing,float seconds):CModeStandBase(thing),Filter("POWER_UP"){Timer=(long)(CMainGameComponent::GetConstantFPS()*seconds);}}