# CX1_BLIST_1: CBaseList::RemoveHeadI and RemoveI take their protected vendor spellings: RemoveHeadI leaves the made-up CPersistTraits destructor name and CMsgThread::GetThreadMsg binds it through CGenericList<CMsg>::RemoveHead

CX1 link-first hand kit (group 1 (0x00CB1900, collision: the made-up ?dtor_CPersistTraits_CReactionFrequencyTraitsArray_ stand-in, 2 definers with 0x00C2D9A0); the RemoveI respell follows (its landed public QAE spelling was in no vendor or PDB set)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_BLIST_1.tsv`, `logs/edits.patch`). Built at 5c187df471. Gated at 5c187df471: `KIT_CX1_BLIST_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00CB1900 `?RemoveHeadI@CBaseList@@IAEPAXXZ` (was `?PersistTraitsHelper_00cb13f0@@YGXPAX@Z`), 0x00CB13F0 `?RemoveI@CBaseList@@IAEPAXPAU__POSITION@@@Z` (was `?RemoveI@CBaseList@@QAEPAXPAU__POSITION@@@Z`).

**Headers.** Rows on the shared rebuild/include/engine/CBaseList.h (committed alone by the coordinator, ef067316bb): the vendor DirectShow wxlist.h model (strmbase-dxsdk-sum2004 BaseClasses/wxlist.obj vendor-proof spellings: CBaseList with the nested CNode / CNodeCache, __POSITION / POSITION, the protected I-suffixed internals such as ?RemoveI@CBaseList@@IAEPAXPAU__POSITION@@@Z 0x00CB13F0 and ?RemoveHeadI@CBaseList@@IAEPAXXZ 0x00CB1900, and the CGenericList<OBJECT> template). No header edit in this kit; the three kit rows and the new 0x00CB1900 test are its first includers (step 4b: kit rows only). 38 other landed rows still model CBaseList locally and 29 CGenericList (coordinator follow-up list); this kit does not port them.

**Binder.** CMsgThread::GetThreadMsg 0x00CB1030 (vendor-proof wxutil.cpp) now models its +0x0c queue as wxutil.h's CGenericList<CMsg> (0x18-byte CBaseList base) and calls `m_ThreadQueue.RemoveHead()`, the inline that expands to the protected RemoveHeadI; it bound a made-up ?Pop@CReactionQueue_00cb1030. Its object also emits the inline as a pick-any COMDAT ?RemoveHead@?$CGenericList@VCMsg@@@@QAEPAVCMsg@@XZ (5 bytes, `jmp RemoveHeadI`), unreached by the leaf; retail has that body out of line at 0x00CB0CC0 (no landed row), which is the retail evidence for the template.
**Left (1, ruled shape (b)).** 0x00CAFF70 (CCmdQueue::Remove, landed on a placeholder self) binds RemoveI as its own ?RemoveAt@CNodeList_00caff70, which no row defined at HEAD; it needs its own port. Renamed, not cleared.
**Collision.** 0x00C2D9A0 keeps the made-up ?dtor_CPersistTraits_CReactionFrequencyTraitsArray_ spelling as its only definer (not in this kit).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00CB1900 (`CPersistTraits<CReactionFrequencyTraitsArray>::~CPersistTraits<CReactionFrequencyTraitsArray>` -> `CBaseList::RemoveHeadI`), 0x00CB1030 (`CReactionManager::CReactionManager::PopReactionQueue` -> `CMsgThread::GetThreadMsg`).

**Link items cleared (1).** cleared: 0x00CB1900 (collision); 0x00CB13F0's self and its 0x00CB1900 binding now agree; 0x00CAFF70's made-up binding left (b).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00cb1900 split_unknown -> agree_std.

**Left.** 1 line (LEFT.tsv): owner 0x00CAFF70, target 0x00CB13F0 (binder respell left (ruled shape (b), CX1_BLIST_1): 0x00CAFF70 (vendor-proof ?Remove@CCmdQueue@@UAEJPAVCDeferredCommand@@@Z, landed on the placeholder self ?Rem).

## Landing
- Queue subject: `land: CBaseList::RemoveHeadI and RemoveI take their protected vendor spellings: RemoveHeadI leaves the made-up CPersistTraits destructor name and CMsgThread::GetThreadMsg binds it through CGenericList<CMsg>::RemoveHead, 3 rows, 1 tracker moves (CX1 kit CX1_BLIST_1)`
- Body: `CBaseList::RemoveHeadI 0x00CB1900 defined a made-up CPersistTraits destructor name it shared with 0x00C2D9A0; it now defines its vendor spelling ?RemoveHeadI@CBaseList@@IAEPAXXZ, CBaseList::RemoveI 0x00CB13F0 takes its protected vendor spelling, and CMsgThread::GetThreadMsg binds RemoveHeadI through wxutil.h's CGenericList<CMsg>::RemoveHead. Built at 5c187df471: 1 moves expected (split_unknown -> agree_std).`
