// CGameScriptInterface::PlaySoundOnThing(const CScriptThing&,const CCharString&) -- play an attached sound with script defaults
// Leaf: ?PlaySoundOnThing@CGameScriptInterface@@UBEKABVCScriptThing@@ABVCCharString@@@Z
// NF560 (2026-11-30, virtual class move on NF558 B3's recipe; NF558-4): the self was ?PlaySoundOnThing@CGameScriptInterfaceMethods@@QBEKABUScriptMethods@@ABVCCharString@@@Z
//   (a non-virtual member of a stand-in derived class over a stand-in script-thing class); it is the CGameScriptInterface virtual of slot 690
//   (engine/CGameScriptInterface.h, vtable 0x01260F0C; Ego_r / FableWin ?PlaySoundOnThing@CGameScriptInterface@@UBEKABVCScriptThing@@ABVCCharString@@@Z;
//   retail `ret 8` = the label's two references, NF554-1). Defined on the engine class (FABLE_RETAIL_NSCRIPT) with the engine CScriptThing
//   (slots 11 GetPThing +0x2C and 75 IsAlive +0x12C, the only CScriptThing calls); the CThing view, its component map and LowerBound 0x0040F020
//   stay HEAD's row-local model (F557-6 (b) does not apply). Callees unchanged: GetSoundIndexFromSymbol / PlayAttachedSample (Ego_r / FableWin).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail008A0A20,225 bytes; sound symbol A01920; map0040F020; PlayAttachedSample0066B280. Native MainGameComponent PSampleBank+10, global013B86A0; no generated MainGameComponent/SoundInit headers.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#define CThing CThingDonor
#include "engine/_quarantine/CThing.h"
#undef CThing
// Native bitset has9words/map44/life91 versus donor10words/map48/lifeA1; retain named native view below.
#include "fable_string.h"
#include "engine/C3DVector.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //0040F020
class CThing { public: const C3DVector& GetPos() const; };
struct CThingNative : public CThing { public: void* VTable; unsigned char Base[0x1c]; unsigned int UsingComponents[9]; ComponentMap Components; unsigned char AfterComponents[0x45]; unsigned char Dead:1; unsigned char OtherLifeFlags:7; }; //004C73D0
// NF47 (round 7): 0x013B86A0 is ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static, read through the inline
//   CMainGameComponent::Get(), engine/CMainGameComponent.h), its sample bank PSampleBank +0x10 through the inline Ego_r.pdb
//   ?GetSampleBank@CMainGameComponent@@QBEAAVCASoundBank@@XZ (SAMPLEBANK_WORLDSEED); the local CASoundBank model is replaced by
//   engine/CASoundBank.h (SOUNDINDEX: GetSoundIndexFromSymbol 0x00A01920); was the stand-in MainGameSoundView* g_MainGameComponent.
#define FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "engine/CASoundBank.h"
#include "engine/CMainGameComponent.h"
extern unsigned long g_InvalidSoundHandle; //0129D25C
class CSoundPair{ public:long FirstSound,LastSound;CSoundPair(long n):FirstSound(n),LastSound(n){}};
class CSoundInit{ public:float Volume,Pitch,Pan;long NoPlays,PlaybackType;unsigned long GainFaderBits,PitchFaderBits;long OverrideID;CSoundInit():Volume(1.0f),Pitch(1.0f),Pan(0.0f),NoPlays(1),PlaybackType(1),GainFaderBits(0),PitchFaderBits(0),OverrideID(-1){}};
class CTCSoundPlayer{ public:public:
    unsigned long PlayAttachedSample(const CSoundPair&, const CSoundInit&, bool, bool, bool);   // 0x0066B280
}; //0066B280, donor PlayAttachedSample without explicit bank
unsigned long CGameScriptInterface::PlaySoundOnThing(const CScriptThing& thing,const CCharString& symbol)const{
 if(thing.IsAlive()){
 CASoundBank* bank=&CMainGameComponent::Get()->GetSampleBank();long sound=bank->GetSoundIndexFromSymbol(symbol);
 if(sound){CThingNative* owner=static_cast<CThingNative*>(thing.GetPThing());if(owner->UsingComponents[0]&0x10000){ComponentMap* map=&owner->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)16);ComponentEntry* end=map->Finish;CTCSoundPlayer* player=static_cast<CTCSoundPlayer*>(((void*)(it==end||it->first>16?end:it)->second));
 CSoundInit init;init.GainFaderBits=0x8010;return player->PlayAttachedSample(CSoundPair(sound),init,true,false,false);
 }}}return g_InvalidSoundHandle;}