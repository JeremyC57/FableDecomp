#ifndef FABLE_ENGINE_NPLAYERGUI_CAUTOPICKUPBAR_H
#define FABLE_ENGINE_NPLAYERGUI_CAUTOPICKUPBAR_H
// NF523 (2026-11-30), landed by the coordinator with nf523_a1 (R523-2). Retail proves Pickups at +0x68 (DeleteData 0x00444E50); the
//   later members follow Ego_r.pdb's order on retail's 4-byte STLport list, so their offsets and the 0x7c size are unproven (DEBT).
#include "engine/NPlayerGui_CStatBar.h"
namespace NPlayerGui {
// Layout: Ego_r.pdb CAutoPickupBar 148 (CStatBar 120 there, Dinkumware list 12 B): Pickups +120, CurrentDefIndex +132, CurrentCount
//   +136, CurrentTimeLeft +140, WaitingTimeLeft +144. Retail (CStatBar 0x68, STLport list 4 B): Pickups +0x68 (DeleteData 0x00444E50
//   `lea ecx,[esi+68h] ; call 0x0043FD80`), CurrentDefIndex +0x6c, CurrentCount +0x70, CurrentTimeLeft +0x74, WaitingTimeLeft +0x78 = 0x7c.
// CAutoPickup: Ego_r.pdb DefIndex +0, Count +4, TimeRemaining +8 (12 B); ctor ??0CAutoPickup@CAutoPickupBar@NPlayerGui@@QAE@JM@Z.
// No destructor is declared: the PDBs' ??1CAutoPickupBar@NPlayerGui@@QAE@XZ is the implicit one (retail inlines it into DeleteData).
class CAutoPickupBar:public CStatBar {
public:
 CAutoPickupBar(const CPlayerGuiDef&);
 virtual void DrawStatBarOnLeft(const CEnginePrimitivePrepareInfo&,const CGraphicDataBank&,const C2DVector&,const C2DVector&,const CRGBColour&,unsigned char,bool);
 void AddObject(long);
 long GetCurrentObject()const;
 long GetCurrentCount()const;
 unsigned char GetFadeAlpha()const;
 class CAutoPickup {public:
  CAutoPickup(long,float);
  long DefIndex;
  long Count;
  float TimeRemaining;
 };
 std::list<CAutoPickup> Pickups;
 long CurrentDefIndex;
 long CurrentCount;
 float CurrentTimeLeft;
 float WaitingTimeLeft;
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CAutoPickupBar)==0x7c);
#endif
