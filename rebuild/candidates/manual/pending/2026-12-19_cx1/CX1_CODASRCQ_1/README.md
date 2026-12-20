# CX1_CODASRCQ_1: the GameCODA source queue members FlushQueue, ReleaseQueue, CreateQueue and QueueBuffer take their CCodaSource SDK names on the shared header, and their six binders call those names, so the four stand-in spellings no row defined resolve

CX1 link-first hand kit (link-first, CircularQueue / CCodaBufferQueue family part 1 of 2 (main ruling 2026-12-20, option A); unresolved a_split bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CODASRCQ_1.tsv`, `logs/edits.patch`). Built at 3ace766490. Gated at 3ace766490: `KIT_CX1_CODASRCQ_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00C437C0 `?FlushQueue@CCodaSource@@QAEXXZ` (was `?FlushQueue@CAudioObject@@QAEXXZ`), 0x00C43810 `?ReleaseQueue@CCodaSource@@QAEXXZ` (was `?ReleaseQueue@CAudioObject@@QAEXXZ`), 0x00C43EC0 `?CreateQueue@CCodaSource@@QAE_NIP6GXPAXPBU_CQUEUEDESC@@I@ZI@Z` (was `?AllocateMarks@CMarkedBufferOwner@@QAE_NJP6GXPAU1@PAX1@Z1@Z`), 0x00C43F80 `?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z` (was `?PlaySource@CAudioObject@@QAE_NPAUCSoundBuffer@@_K@Z`).

**Headers.** One guarded add-only opt-in: engine/CCodaSource.h FABLE_RETAIL_CCODASOURCE_QUEUE_API declares the four public SDK members (FlushQueue, ReleaseQueue, CreateQueue(unsigned int, void (__stdcall*)(void*, const _CQUEUEDESC*, unsigned int), unsigned int), QueueBuffer(CSalBuffer*, CREFTIME)) after `int Play(bool)`. The default branch is unchanged; CCodaSource.h has no size assert.

**Form.** Each self becomes a CCodaSource member on engine/CCodaSource.h (m_pVoice +0x50, m_Queue +0x54, m_pBuffer +0x78, m_pfnQueueCallback +0xD4, m_QueueData +0xD8: the layout the old local models spelt). Every row keeps its grade (RELOCATION_MATCH, unchanged bytes); each object's symbol diff is only the self (selves) or only the one respelt callee (binders).
**Callees kept.** The queue calls (CircularQueue::Clear / GetInfo / Release / Allocate / Enqueue), SetNotPlaying 0x00C436C0 (?Reset@CAudioObject / ?Cleanup@CMarkedBufferOwner), CanPlayBuffer 0x00C43D30 and the buffer / voice / context callees keep each row's landed spelling through stand-in casts, as CCodaSource::QueueCallback 0x00C432F0 does today. CX1_CODAQ_1 (next) respells the queue to CCodaBufferQueue with `friend class CCodaSource;` and the SDK access; the other callees are their own kits. No binding gets worse.
**Binders (6).** 0x00C43A10 (FlushQueue), 0x00C35D50, 0x00C43E20, 0x00C44170 (ReleaseQueue), 0x00C359E0 (CreateQueue), 0x00C35A10 (QueueBuffer) call the new names through `reinterpret_cast<CCodaSource*>` on their landed parameter types (their self spellings name those types). 0x00C35A10's C API takes the SDK's CREFTIME for its last two words (decoration @16 unchanged). No other row binds the four addresses.
**Names.** GameCODA SDK names, one source: descriptive_names lines (0x00C437C0 replaces its libpk light-name line). 0x00C43EC0 is marked `structure matches SDK, bytes differ (native fork)`.
**Tests.** The ten behaviour tests are standalone models (none links the row object), unchanged.
**Not in this kit.** 0x00C3D8B0 / 0x00C3D910 (slot-0 ??_E rows of the 2D / 3D vftables) stay under the slot-??_G hold. 0x00C436C0 SetNotPlaying, 0x00C43D30 CanPlayBuffer and 0x00C43E20's self (SetBuffer; bound as ?SetTarget@CMarkedBufferOwner_00c43810 by 0x00C35D50) are left for later kits.

**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C437C0 (`CAudioObject::FlushQueue` -> `CCodaSource::FlushQueue`), 0x00C43810 (`CAudioObject::ReleaseQueue` -> `CCodaSource::ReleaseQueue`), 0x00C43EC0 (`CExclusiveAssert::CExclusiveAssert::OnQuestItemUsed` -> `CCodaSource::CreateQueue`), 0x00C43F80 (`CAudioObject::PlaySource` -> `CCodaSource::QueueBuffer`).

**Link items renamed (4).** 0x00C437C0 FlushQueue 0x00C43810 ReleaseQueue 0x00C43EC0 CreateQueue 0x00C43F80 QueueBuffer

**Link items cleared (4).** 4 unresolved a_split spellings cleared (link_probe2 unresolved.tsv): ?Shutdown@CMarkedBufferOwner@@QAEXXZ (0x00C43EC0, 0x00C44170 -> 0x00C43810), ?Shutdown@CMarkedBufferOwner_00c43810@@QAEXXZ (0x00C35D50 -> 0x00C43810), ?Play@CAudioObject@@QAE_NJJJ@Z (0x00C359E0 -> 0x00C43EC0), ?PlaySource@CAudioObject@@QAE_NPAUCAudioSource@@JJ@Z (0x00C35A10 -> 0x00C43F80); 0x00C43810's three binder spellings become one.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 00c43810 split_unknown -> agree_descriptive; 00c43ec0 split_unknown -> agree_descriptive; 00c43f80 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: the GameCODA source queue members FlushQueue, ReleaseQueue, CreateQueue and QueueBuffer take their CCodaSource SDK names on the shared header, and their six binders call those names, so the four stand-in spellings no row defined resolve, 10 rows, 3 tracker moves (CX1 kit CX1_CODASRCQ_1)`
- Body: `Four GameCODA source queue members (0x00C437C0 FlushQueue, 0x00C43810 ReleaseQueue, 0x00C43F80 QueueBuffer: byte-identical to the SDK's CodaSource.obj; 0x00C43EC0 CreateQueue: native fork) take their CCodaSource SDK names on the shared CCodaSource header (guarded opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API), and their six binders call those names, so four unresolved stand-in spellings (?Shutdown@CMarkedBufferOwner, ?Shutdown@CMarkedBufferOwner_00c43810, ?Play@CAudioObject, ?PlaySource@CAudioObject(CAudioSource*)) resolve; descriptive_names lines carry the SDK basis. Built at 3ace766490: 3 moves expected (split_unknown -> agree_descriptive).`
