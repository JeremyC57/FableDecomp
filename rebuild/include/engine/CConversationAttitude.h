#ifndef FABLE_ENGINE_CCONVERSATIONATTITUDE_H
#define FABLE_ENGINE_CCONVERSATIONATTITUDE_H
#include "rebuild_abi.h"
// Original static member from Ego_r and FableWin, native 004CD670.
#ifdef FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME
class CCharString;
enum EConversationAttitude;                                   // MS forward enum (int-sized)
#endif
class CConversationAttitude {
public:
    static void FABLE_FASTCALL Init();
#ifdef FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME
    // Opt-in (PLAN3 S2_08, rows 0x008D9220 / 0x008D92C0 / 0x008D9350): Ego_r.pdb + FableWin.pdb
    // ?GetAnimGroupName@CConversationAttitude@@SIABVCCharString@@W4EConversationAttitude@@@Z, the static __fastcall lookup at 0x004CD9C0.
    static const CCharString& FABLE_FASTCALL GetAnimGroupName(EConversationAttitude attitude);
#endif
};
#endif
