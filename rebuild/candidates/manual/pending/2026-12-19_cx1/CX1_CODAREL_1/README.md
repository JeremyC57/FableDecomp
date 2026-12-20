# CX1_CODAREL_1: the GameCODA source's Release takes its SDK name on the shared CCodaSource header and closes the vtable slot CODASRC left

CX1 link-first hand kit (link-first, CODAREL (EXTRA_RULES 'CCodaSource::Release slice', 'DATA_ADDEND rows in the build step'; the kit after CX1_CODAUSE_1): CCodaSource 0x00C44170). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CODAREL_1.tsv`, `logs/edits.patch`). Built at d6f3f5714d. Gated at d6f3f5714d: `KIT_CX1_CODAREL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00C44170 `?Release@CCodaSource@@UAEXXZ` (was `?Close@CMarkedBufferOwner@@UAEXXZ`).

**Headers.** No header change of its own. The guarded, default-off opt-in it uses, engine/CCodaEAX.h FABLE_RETAIL_CCODAEAX_SOURCE_FRIEND, landed with the header-only prerequisite CX1_CODASNPHDR_1, as did CCodaSource.h FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING; the row also uses the landed PASS22_CCODA3D_CREATE, PASS22_CSALSW_CALCPARAMS, CSALVOICE_RETAIL_SLOT_ORDER / PURE_SLOTS, CSALCONTEXT_VOICES, CCODASOURCE_QUEUE_API, CCODABUFFERQUEUE_SDK, CODA_OPENAL_BUFFER_PASS26, CSALSW_UPDATE_PASS30, CCODAREFCOUNTER_OBJECT, CEAXLISTENER_REMOVESOURCE and CSALSW3D_CALCPARAMS opt-ins.

**Form.** One self respell onto engine/CCodaSource.h, staged as a replace owner (HANDOWN) because two data relocations change spelling and addend together. The body is the SDK's call sequence: ReleaseQueue when the queue exists, SetNotPlaying, DecRefCount on the buffer, ReleaseVoice on CODA.GetSal(), the caps reset, and for EAX sources RemoveSource on CODA.GetEAX()'s listener and CodaFree of the EAX source. The leaf is relocation-only against retail.

**Callees.** SetNotPlaying 0x00C436C0 (was ?Cleanup@CMarkedBufferOwner@@QAEXXZ) and CSalContext::ReleaseVoice 0x00C4D070 (was ?Release@CResourceManager@@QAEXPAUCResourceLink@@@Z): both old spellings lose their last binder and their table lines go (TABLE_ADD.tsv); the callee pairs are LEAFEQ map lines.

**Data (DATA_ADDEND.tsv).** CODA.GetSal() reads CODA + 4 (0x0143BB5C) where HEAD read the alias ?gResourceManager@@3PAUCResourceManager@@A, and CODA.GetEAX() reads CODA + 0x18 (0x0143BB70) where HEAD read ?gRegistrationContext@@3PAUCRegistrationContext@@A. Evidence: the SDK symbol's own relocations name ?CODA@@3VCCodaContext@@A for both loads (SDK 2.10 offsets +0xC / +0x20; the native fork's CCodaContext, the landed engine/CCodaContext.h model, has them at +4 / +0x18), and ?CODA@@3VCCodaContext@@A is bound at 0x0143BB58. Both alias spellings lose their last binder and their table lines go.

**Closes.** CX1_CODASRC_1's LEFT slot 4 (the vtable binder's ?Release@CCodaSource@@UAEXXZ at 0x00C44170) and CX1_CODASNP_1's LEFT line on 0x00C44170.

**Exact-spelling binders (curbind current-sha + exe xrefs, at the build HEAD bab796b469, after the FINAL_OK census at d1bddab846).** The HEAD self ?Close@CMarkedBufferOwner@@UAEXXZ has no binder; the CCodaSource ??_7 binder 0x00C3CF40 binds ?Release@CCodaSource@@UAEXXZ (the new self). hpcheck: 0x00C44170 and 0x00C3CF40 have a current-sha census entry with a self line. No LEFT lines; no vftable rows. Residual text hits (RESIDUAL_OK): the test of 0x00C43EC0 (stub definitions) and a header comment of 0x00C43EC0.


**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C44170 (`CExclusiveAssert::CExclusiveAssert::Destructor_Extended` -> `CCodaSource::Release`).

**Link items cleared (3).** Net unresolved: -3 code spellings (?Release@CCodaSource@@UAEXXZ, which the ??_7 binder 0x00C3CF40 binds, resolves at 0x00C44170, closing CX1_CODASRC_1's LEFT slot 4; ?Cleanup@CMarkedBufferOwner@@QAEXXZ at 0x00C436C0 and ?Release@CResourceManager@@QAEXPAUCResourceLink@@@Z at 0x00C4D070 lose their last binder), -2 missing data spellings (the aliases ?gResourceManager at 0x0143BB5C and ?gRegistrationContext at 0x0143BB70), +0.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 00c436c0 split_unknown -> agree_descriptive; 00c44170 split_unknown -> agree_descriptive; 0143bb70 split_unknown -> agree_unverified.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: the GameCODA source's Release takes its SDK name on the shared CCodaSource header and closes the vtable slot CODASRC left, 1 rows, 3 tracker moves (CX1 kit CX1_CODAREL_1)`
- Body: `The GameCODA source's Release (0x00C44170, CCodaSource vtable slot 4) takes its SDK 2.10 name on engine/CCodaSource.h. It calls SetNotPlaying and CSalContext::ReleaseVoice by their names and reads CODA's SAL and EAX members in place of the two alias spellings, so the vtable binder's spelling resolves. Built at d6f3f5714d: 3 moves expected (split_unknown -> agree_descriptive, split_unknown -> agree_unverified).`
