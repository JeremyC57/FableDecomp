// NAnimationEvents::CManager::GetEmbeddedEventTime(ulong,const CCharString&)const -- normalized embedded event time, zero for tiny duration.
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail006F9130 length169. A242C0 animation lookup; A269C0 owning stats; A4EAE0 event-time; scalar deleteBFE9BC.
// Leaf: ?GetEmbeddedEventTime@CManager@NAnimationEvents@@ABEMKABVCCharString@@@Z
#define CManager CManagerDonor
#include "engine/CManager.h"
#undef CManager
#define CMeshDataBank CMeshDataBankDonor
#include "engine/CMeshDataBank.h"
#undef CMeshDataBank
#define C3DAnimationInfo C3DAnimationInfoDonor
#include "engine/C3DAnimationInfo.h"
#undef C3DAnimationInfo
#include "fable_string.h"
void operator delete(void*) throw(); //00BFE9BC
class CCPPointerInfo { public:unsigned long RefCount;void(FABLE_FASTCALL* DeleteFunc)(void*);void* Data;};
template<class T>class CCountedPointer { public:
 T* Data;CCPPointerInfo* Info;
 CCountedPointer():Data(0),Info(0){}
 CCountedPointer(const CCountedPointer& o):Data(o.Data),Info(o.Info){if(Info)++Info->RefCount;}
 ~CCountedPointer(){if(Info){--Info->RefCount;if(Info->RefCount==0){Info->DeleteFunc(Info->Data);delete Info;}}}
};
class C3DAnimationStats { public:
 // No header exists. PDB stats Duration+0C; native6F914E independently reads+0C.
 unsigned char NativeStatsPrefix[12];float Duration;
 float GetEventTime(const CCharString&)const; //00A4EAE0
};
class C3DAnimationInfo { public:
 CCountedPointer<const C3DAnimationStats> GetAnimationStats()const; //00A269C0
};
class CMeshDataBank { public:
 // NativeA242C0 returns an indexed pointer from table+380; original inline getter spelling and full bank layout remain unestablished.
public:
    const C3DAnimationInfo* PeekAnimation(unsigned long) const;   // 0x00A242C0
};
extern const float DELTA_NOTIONAL_ZERO;                 //0129BA3C exactfloat0.0001
namespace NAnimationEvents {class CManager { public:
 unsigned long NativeManagerPrefix;CMeshDataBank* MeshDataBank;
private:
 float GetEmbeddedEventTime(unsigned long,const CCharString&)const; // private in Ego_r.pdb 0x0071E7B0 and FableWin.pdb
};}
float NAnimationEvents::CManager::GetEmbeddedEventTime(unsigned long animation,const CCharString& event)const{
 CCountedPointer<const C3DAnimationStats> stats=MeshDataBank->PeekAnimation(animation)->GetAnimationStats();
 if(stats.Data->Duration>DELTA_NOTIONAL_ZERO){
  float duration=stats.Data->Duration;
  return stats.Data->GetEventTime(event)/duration;
 }
 return 0.0f;
}
