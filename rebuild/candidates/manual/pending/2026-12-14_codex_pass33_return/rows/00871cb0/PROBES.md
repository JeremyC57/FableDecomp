# 00871CB0 · CCombatActionBase::GetTarget

FableWin 02838020. The retail pointer at +A8 calls 00A01B50. Include the same-name 00A01B20 and 00A01B50 shared header ports.

The packed action base explains the difference from the debug target at +C0. The retail field already appears in CCombatActionBase.h and the existing action-event guard declares the same const signature. The new opt-in avoids a second declaration. With it off 00871430 keeps 63 identical functions and 52 fields. Both pointer owner objects and both emitted helpers reproduce retail after resolving delete. MS LINK accepted both owner orders, with independent tests for each of the three members.
