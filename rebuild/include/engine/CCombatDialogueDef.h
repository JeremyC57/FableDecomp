#ifndef FABLE_ENGINE_CCOMBATDIALOGUEDEF_H
#define FABLE_ENGINE_CCOMBATDIALOGUEDEF_H
#include "engine/CParentDefClassBase.h"
// Complete original Ego1b46a/FW1bf74; retail140bytes.
class CCombatDialogueDef:public CParentDefClassBase{
public:
 virtual void Copy(const CDefClassBase * p0);
 virtual unsigned long GetSizeofClass();
 static CDefClassBase * FABLE_FASTCALL Alloc();
 static CCharString FABLE_FASTCALL StatGetTypeName();
 float MinTimeBetweenSpeech;
 float MinTimeBetweenSpeechRepeat;
 float MinDelayAfterBattleCry;
 long EnemySighted;
 long RunForCover;
 long Hiding;
 long Ambushing;
 long WillSeenUsed;
 long Threat;
 long Encourage;
 long FoeKnockedDownByColleague;
 long MenLosing;
 long EnemyKnockedDown;
 long RangedCombatAiming;
 long RangedCombatAimingBlocked;
 long Injured;
 long ReactionToDecapitation;
 long ColleagueInjured;
 long Scared;
 long Flee;
 virtual void Transfer(CPersistContext & p0);
#ifdef FABLE_RETAIL_CCOMBATDIALOGUEDEF_IMPLICIT_MEMBERS
    // Opt-in (agent DEF5, 2026-12-06, row 0x0045E5F9 CCombatDialogueDef::Alloc): R1 (owner 2026-12-06), retail's special members. Ego_r.pdb and FableWin.pdb
    // type records mark all of CCombatDialogueDef's special members compiler-generated (default ctor, copy ctor, virtual dtor, operator=), so retail's
    // class declares none: the implicit default ctor is what retail's Alloc inlines (base ctor call + vftable store) and what VC7.1 emits as
    // ??0CCombatDialogueDef@@QAE@XZ (the retail out-of-line copy 0x00456DE3, a landed row). The #else lines are the header's earlier declarations.
#else
 CCombatDialogueDef(const CCombatDialogueDef & p0);
 CCombatDialogueDef();
 virtual ~CCombatDialogueDef();
 CCombatDialogueDef & operator=(const CCombatDialogueDef & p0);
#endif
};
FABLE_STATIC_ASSERT_AT(37, sizeof(CCombatDialogueDef)==140);
#endif
