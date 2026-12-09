# run buf (agent NFB33, 2026-12-09): the buffer / error unit of the CSalOpenAL platform class cut (17 rows, one run)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +95 lines v main b9e95269d1, 0 removed or changed; ten new default-off
macros, listed below), TABLE_CHANGES (11 deletes + 11 adds), HAND_TABLE_CHANGES (1 rewitness), relabel 11, DESCRIPTIVE_NAMES 11 (each
replaces the row's `style` line), self_symbols by the lander. CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main b9e95269d1 (the five nfb32 runs landed), no stack. Main moved by two def75 landings while this was built
(evidence/BASE_CHECK.txt: engine renderer rows and three table lines; nothing of this run).
**Size:** 17 rows in one run. The caller graph does not allow runs of 4: GetError 0x00C4D960 ties 0x00C4E1B0 / 0x00C57800 / 0x00C72C40
and CheckError 0x00C4DBE0 ties 0x00C4DC40 / 0x00C4E1B0 / 0x00C72930 / 0x00C72A40 / 0x00C72C40, and each caller pulls in every platform
member it binds (RELOC_IDENTITY: one address, one spelling per row). A member-only first stage would leave 11 addresses under two
spellings, so the unit is closed in one piece.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C4D960 | `?GetError@CAudioContext@@QAEJXZ` -> `?GetError@CSalOpenAL@@QAEHXZ` | member; SDK-identical bounded |
| 0x00C4DBE0 | `?CheckError@CAudioContext@@QAEJXZ` -> `?CheckError@CSalOpenAL@@QAEHXZ` | member; SDK-identical bounded |
| 0x00C4D870 | `?GenBuffers@CAudioContext@@QAEXJPAK@Z` -> `?GenBuffers@CSalOpenAL@@QAEXIPAI@Z` | member; SDK-identical bounded |
| 0x00C4D8C0 | `?DeleteBuffers@CAudioContext@@QAEXJPBK@Z` -> `?DeleteBuffers@CSalOpenAL@@QAEXIPAI@Z` | member; SDK-identical bounded |
| 0x00C4D910 | `?BufferData@CAudioContext@@QAEXKJPBXJJ@Z` -> `?BufferData@CSalOpenAL@@QAEXIHPAXII@Z` | member; SDK-identical bounded |
| 0x00C57550 | `?Sourcei@CAudioContext@@QAEXKJJ@Z` -> `?SourceI@CSalOpenAL@@QAEXIHH@Z` | member; SDK-identical bounded |
| 0x00C574B0 | `?GenSources@CAudioContext@@QAEXJPAK@Z` -> `?GenSources@CSalOpenAL@@QAEXIPAI@Z` | member; SDK-identical bounded |
| 0x00C57690 | `?SourceQueueBuffers@CAudioContext@@QAEXKJPBK@Z` -> `?SourceQueueBuffers@CSalOpenAL@@QAEXIIPAI@Z` | member; SDK-identical bounded |
| 0x00C4D790 | `?Suspend@CAudioContext@@QAEXXZ` -> `?Suspend@CSalOpenAL@@AAEXXZ` | private member; SDK body + 1 store (RN-NFB33-1) |
| 0x00C4D7D0 | `?Process@CAudioContext@@QAEXXZ` -> `?Resume@CSalOpenAL@@AAEXXZ` | private member; SDK body + 1 store (RN-NFB33-1) |
| 0x00C57730 | `?GetEnumValue@CAudioContext@@QAEJPBD@Z` -> `?GetEnumValue@CSalOpenAL@@QAEHPAE@Z` | member; NOT an SDK name (retail-only; RN-NFB33-2) |
| 0x00C4DC40 | `?Create@CAudioBuffer@@QAEJPBUSAudioBufferDesc@@@Z` (unchanged) | caller port; friend line + m_nRefCount +0x1B4 |
| 0x00C4E1B0 | `?SetData@CAudioSoundBuffer@@QAEJPBUSWaveData@@@Z` (unchanged) | caller port (platform model only; F-NFB28-4 is not done here) |
| 0x00C57800 | `?CreateAndPlay@CVtable_012b8ed4@@UAE_NKK@Z` (unchanged) | caller port |
| 0x00C72930 | `?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z` (unchanged) | caller port; friend line; ends D-NFB29-2 for this row |
| 0x00C72A40 | `?SetSourceProperty@CAudioSource@@QAEJPAUCItem@@@Z` (unchanged) | caller port |
| 0x00C72C40 | `?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z` (unchanged) | caller port (the CircularQueue binder stays) |

After the run each of the 11 member addresses has one name: the 11 stand-in table lines are deleted (evidence/CENSUS.txt: compiled
census of the 63 landed rows outside the run that mention CAudioContext: no binder left). The callers bind the members as in-TU COMDATs
of the header inlines (pk EQ against the retail out-of-line copies) or, for three of them, as declarations; the 11 `add` lines are the
new spellings the callers bind (three written by hand, eight derived by the witness stage on a first pass and then added).
`evidence/mkhdr_buf.py` rebuilds HEADERS from the base header if main's engine/CSalOpenAL.h moves before this lands.

## How the callers reach the members
Every member except GetEnumValue is an SDK header inline. The caller rows include the header with the inline bodies and VC7.1 makes
retail's choice at each site by itself (0x00C4DC40 expands Suspend / Resume at their first use and calls the out-of-line copies at the
second, as retail does); no caller forces a call or an expansion. The member rows take the declaration (`<MEMBER>_OUTOFLINE`) and
define the body.

## Names (inferred, not proven: one source, the SDK; no PDB set has them)
- Eight members: `one-source:gamecoda-sdk`, same instruction sequence as the SDK 2.10 Release COMDAT over the row length
  (evidence/SDKCMP.txt: 0 structural, 1 layout-only each); the SDK Debug library's CodeView lists each as a member of CSalOpenAL
  (stage/evidence/SDK_CSALOPENAL_METHODS.tsv).
- Suspend / Resume: basis `one-source:gamecoda-sdk (SDK 2.10 fork; body differs)`: the SDK-private members, 16 of retail's 17
  instructions; retail also writes the suspended flag +0x1B0. Not identical bodies. RN-NFB33-1.
- GetEnumValue: basis `style`. Neither CODAApi library has the member or its slot; name and signature are my best guess in the SDK's
  style (`int GetEnumValue(unsigned char*)`, after the AL prototype). RN-NFB33-2.
- Member names: m_pGenSources and m_pSourceQueueBuffers are the SDK's (CodeView, stage/evidence/SDK_SLOT_MEMBERS.tsv);
  m_pGetEnumValue and m_nRefCount are descriptive.

## Header (B's engine/CSalOpenAL.h; add-only, default off). Ten macros in one run: stated against RN-NFB31-2
- Eight `FABLE_RETAIL_CSALOPENAL_<MEMBER>_OUTOFLINE` switches (GETERROR, CHECKERROR, GENBUFFERS, DELETEBUFFERS, BUFFERDATA, SOURCEI,
  SUSPEND, RESUME), the RN-NFB31-1 form: each wraps an inline B wrote, B's lines byte-unchanged in the `#else` branch.
- `FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API`: declares GenSources and GetEnumValue; names the slots m_pGenSources +0x44 (in the
  SOURCE_PARAMS layout branch, splitting NFB31's `Opaque03c[0x0c]`), m_pSourceQueueBuffers +0x8C (in the SOURCE_INLINES branch,
  splitting NFB30's `Opaque088[8]`) and m_pGetEnumValue +0xEC (wraps B's `Opaque0ec[4]`); adds m_nRefCount +0x1B4 after B's
  m_bSuspended (the class grows to 0x1B8 under the macro only); adds two friend lines, `friend class CSalOpenALVoice;` and
  `friend class CAudioBuffer;` (RN-NFB32-5, the friend-line form: 0x00C72930 and 0x00C4DC40 expand the private Suspend / Resume /
  IsSuspended).
- `FABLE_RETAIL_CSALOPENAL_GENSOURCES_INLINE`: the SDK header inline body of GenSources for the TU that expands it (0x00C72930).
Proof: logs/ppid.txt and evidence/B_ROWS_REGRADE.txt (figures in evidence/GATES.txt). Macro path: PASS26 + CALCPARAMS_PASS31 on,
QUEUE_API_PASS31 / DIMENSION_PARAMS_PASS31 off (F-NFB31-5); 0x00C72C40 keeps B's PLAYQUEUE_PASS31 and needs none of the new macros.

## Not clean / inferred
- 0x00C4DC40 / 0x00C4E1B0 / 0x00C72A40 / 0x00C57800 keep their stand-in classes (CAudioBuffer, CAudioSoundBuffer, CAudioSource,
  CVtable_012b8ed4) and their landed callee spellings outside the platform; `friend class CAudioBuffer` names a stand-in class in
  B's header (under the macro) until 0x00C4DC40's class is cut.
- 0x00C4D740 keeps the stand-in table line ?GetProcAddress@CAudioContext (D-NFB32-1), rewitnessed 0x00C4D960 -> 0x00C55980
  (evidence/REWITNESS_CHECK.txt, RN-NFB31-4 form).
- B's unmatched 0x00C72D00 calls 0x00C57550 and 0x00C72A40 (no landed row; not touched).
- Tests are the HEAD standalone tests, unchanged; they still spell their local model `CAudioContext` (D-NFB31-2).
- The ownership check prints ACCTB for 0x00C72C40 and 0x00C72A40: both are mentions in B's NOTES_00c724f0.md ("The landed callers
  ..."), not rows B landed (evidence/OWNERSHIP.txt has the text).

## Gates
evidence/GATES.txt.
