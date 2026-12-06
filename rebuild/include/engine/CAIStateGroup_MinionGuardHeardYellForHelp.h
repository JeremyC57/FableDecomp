#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_H
// Complete original owner from both original PDBs.
#include "engine/CAIStateGroupBase.h"
class CMessageEvent;
class CAIStateGroup_MinionGuardHeardYellForHelp:public CAIStateGroupBase{
public:
 virtual void Update();
 virtual bool IsRunnable();
 static CAIStateGroupBase * FABLE_FASTCALL Alloc();
 static CCharString FABLE_FASTCALL GetName();
private:
 const CMessageEvent * FindYellForHelpEvent();
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_R1_IMPLICIT_CTOR   // agent BEH8 (row 0x008FF3D8 Alloc), R1: the copy ctor is compiler-generated in Ego_r + FableWin too; declared, it hides the implicit default ctor
 CAIStateGroup_MinionGuardHeardYellForHelp(const CAIStateGroup_MinionGuardHeardYellForHelp & p0);
#endif
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_R1_IMPLICIT_CTOR   // agent BEH8 (row 0x008FF3D8 Alloc), R1: Ego_r + FableWin mark this ctor compiler-generated; the macro drops it
 CAIStateGroup_MinionGuardHeardYellForHelp();
#endif
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDHEARDYELLFORHELP_R1_IMPLICIT_DTOR   // agent BEH8 (row 0x008FF3D8 Alloc), R1: Ego_r + FableWin mark this dtor compiler-generated (public virtual); the macro drops it
 virtual ~CAIStateGroup_MinionGuardHeardYellForHelp();
#endif
 CAIStateGroup_MinionGuardHeardYellForHelp & operator=(const CAIStateGroup_MinionGuardHeardYellForHelp & p0);
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CAIStateGroup_MinionGuardHeardYellForHelp)==20);
#endif
