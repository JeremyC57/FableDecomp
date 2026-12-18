# Codex naming package 02 · PLAN6
FullDecomp was rechecked at a512bf659fcda98fc4913fa5b7a75aec02cf34bc. All 62 file hashes, three reservation checks and 60 decisions against 80 ledger lines passed.
Previously landed are PKCTRList_1, PKCTRComparators_1, PKCOneShotQueue_1 and InstanceMailboxes_1. None is included again.
The following three kits passed the full stock gate locally. Each README identifies the exact build base. Please land in this order.
1. CX_D8_PKCTRList_2 has 30 descriptive agreements in 30 owners.
2. CX_D8_PKCTRIndexes_1 has 22 descriptive and two standard agreements in 24 owners. The four unresolved adapter vftables were already unresolved at HEAD.
3. CX_D9_CASyncDecoder_1 has eight descriptive and 13 standard agreements in 29 owners. Shared 00c47f10 was rechecked after InstanceMailboxes landed. One existing header warning and the unequal copy at 01215920 are unchanged.
There are 75 distinct Codex moves. No headers changed and all three LEFT lists are empty. If all three land unchanged, 4,673 of the 4,748 open Codex records will remain.
GameCODAMath_1 is still held. Its revised inline definitions are awaiting the full compiler census and gate. AmbientCallbacks, PKCTRVisitors and DirectShowBase are under verification.
Next are PKCTRListTransfers, the event and registry group, SalPlatform and the 43 CThing queries. Seven DirectShow definitions conflict with landed copies and two need shared headers. They remain outside this package.
