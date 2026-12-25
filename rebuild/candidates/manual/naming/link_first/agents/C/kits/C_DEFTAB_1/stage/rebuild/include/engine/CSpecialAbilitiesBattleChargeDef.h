#ifndef FABLE_ENGINE_CSPECIALABILITIESBATTLECHARGEDEF_H
#define FABLE_ENGINE_CSPECIALABILITIESBATTLECHARGEDEF_H
// CSpecialAbilitiesBattleChargeDef (new shared header, row 0x004570D3): members in the order, type and spelling of Ego_r.pdb and FableWin.pdb (Ego_r 0xB8 bytes with 16-byte
// vectors), 0xA4 bytes in Fable.exe (GetSizeofClass 0x00457110) on the 0x39-byte CParentDefClassBase. Class table 0x012340C4, 25 slots; its own functions:
// slot 0 0x00457116, slot 18 Transfer 0x0046A178, slot 19 Copy 0x0045F630, slot 20 GetSizeofClass 0x00457110; the rest is the base's. The destructor
// 0x00457132 is a call in slot 0, so it is declared here. Needs FABLE_RETAIL_DEF_CLASS_BASE before the first include.
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CSpecialAbilitiesBattleChargeDef : public CParentDefClassBase {
public:
    CSpecialAbilitiesBattleChargeDef();                                  // 0x004570D3 ??0CSpecialAbilitiesBattleChargeDef@@QAE@XZ (Ego_r.pdb 0x0045FA3E, FableWin.pdb 0x01940270)
    virtual ~CSpecialAbilitiesBattleChargeDef();                         // 0x00457132 ??1CSpecialAbilitiesBattleChargeDef@@UAE@XZ (0x0045FC55, 0x0194070F)
    virtual void Transfer(CPersistContext& context);                        // slot 18 0x0046A178
    virtual void Copy(const CDefClassBase* other);                          // slot 19 0x0045F630
    virtual unsigned long GetSizeofClass();                                 // slot 20 0x00457110
    float RunSpeed;                                                         // +0x3C
    std::vector<float,std::allocator<float> > DashDistance;                 // +0x40
    std::vector<float,std::allocator<float> > RadiusOfEffect;               // +0x4C
    std::vector<float,std::allocator<float> > BattleChargeDamage;           // +0x58
    float BattleChargeCombatMultiplierFactor;                               // +0x64
    float BattleChargeRadialStartSeconds;                                   // +0x68
    float BattleChargeRadialEndSeconds;                                     // +0x6C
    float BattleChargeRadialThreshold;                                      // +0x70
    float BattleChargeRadialLength;                                         // +0x74
    float BattleChargeRadialIntensity;                                      // +0x78
    float BattleChargeRadialFade;                                           // +0x7C
    float BattleChargeRadialRange;                                          // +0x80
    float BattleChargeRadialTwist;                                          // +0x84
    float PoseDelaySecs;                                                    // +0x88
    float ChargeDelay;                                                      // +0x8C
    std::vector<long,std::allocator<long> > NumPeopleHit;                   // +0x90
    float DragonExtraGumphRadiusMultiplier;                                 // +0x9C
    float DragonExtraGumphRadius;                                           // +0xA0
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CSpecialAbilitiesBattleChargeDef) == 0xa4);
#endif // FABLE_ENGINE_CSPECIALABILITIESBATTLECHARGEDEF_H
