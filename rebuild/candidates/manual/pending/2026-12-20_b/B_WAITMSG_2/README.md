# B_WAITMSG_2: row 0x0091A670 becomes the PDB member template instance CAIStateGroupBase::AIAction_WaitForMessageCallback<CFilter_Bind3<IsOfType, IsOriginatedByThing, IsTargettedAtThing> > on one shared header body, and its three defining callers emit identical pick-any copies

Account B link-first kit (B3, group 2: wrong binding, split_fixable). Replaces the dropped B_WAITMSG_1 (gate STOP 6b). Built with
`respell_batch.py prep / build --headers` (hand row edits; `logs/B_WAITMSG_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96.
Gated at ad98352e96: `KIT_B_WAITMSG_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x0091A670 defined the stand-in `?WaitForMessageEvent@CAIStateGroupBase@@QAEJJABUCFilter_Bind3@@PAPAVCMessageEvent@@@Z` on a local
model. Its callers bind three other things: GetSellersReply 0x00919A70 (declaration only) and the TavernKeeper rows 0x00968460 / 0x00968510
call the PDB spelling
`??$AIAction_WaitForMessageCallback@V?$CFilter_Bind3@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_IsOriginatedByThing@@VCMessageEventFilter_IsTargettedAtThing@@@@@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABV?$CFilter_Bind3@...@@PAPBVCMessageEvent@@@Z`
but each defined its own noinline body (with FindMostRecentMessage inlined, so its copy is not retail's), and GetPaymentRequestReplyMessage
0x00947E20 (a local model) called a same-TU stand-in `?AIAction_WaitForMessage@CAIStateGroupBase@@QAEJJABV?$CFilter_Bind3@...@@PAPAVCMessageEvent@@@Z`.

**Why B_WAITMSG_1 failed, and the fix (finding).** The TavernKeeper leaves match retail only while the callback's callee FindMostRecentMessage
has a body in the TU: with it declared only (as the row needs, retail 0x0091A670 calls 0x0091A5B0 out of line) VC7.1 swaps edi/ebx in the
leaf. With the body visible and inline, the callback copy inlines it (not retail). The retail TU had the template body visible but not
inlined: a template member defined after the class without `inline` under /O2 (= /Ob1). With that form (new opt-in FINDRECENT_OUTOFLINE)
and the three filters' operator() declared only (existing opt-ins FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29 /
FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29, which only switch those operator() to declarations), each binder's leaf stays
RELOCATION_MATCH and pk_all reads 0 NEQ: its copies of 0x0091A670 and 0x0091A5B0 are the retail bytes, comdat_cmp IDENTICAL to the rows'.

**Rows (4).**
- Self 0x0091A670: respelt to the PDB name on the shared headers (no local model); the body is the header's (WAITMESSAGE_BODY), explicitly
  instantiated (pick-any, like retail's template instance). FindMostRecentMessage declared only (FINDRECENT_DECL). RELOCATION_MATCH, 0 NEQ.
  HAND pair: its callee `?FindMostRecentMessage@CMessageEventManager@@QAEPAVCMessageEvent@@ABUCFilter_Bind3@@@Z` (local model) -> the PDB
  `??$FindMostRecentMessage@V?$CFilter_Bind3@...@@@CMessageEventManager@@QBEPBVCMessageEvent@@ABV...@@@Z`, the self of 0x0091A5B0.
- Binders 0x00968460 / 0x00968510 (in band, not on B_LIST): their local callback bodies give way to the header body (WAITMESSAGE_BODY);
  FINDRECENT -> FINDRECENT_DECL + FINDRECENT_OUTOFLINE; the two PASS29 filter opt-ins. Leaves RELOCATION_MATCH before and after, 0 NEQ
  (was 5 NEQ copies). HAND identity lines (leaf spelling unchanged).
- Binder 0x00947E20 (in band, not on B_LIST): ported from its local model (CAIStateGroupBase / CWorld / filter / Bind3 models and the
  TmplSink stand-in) onto engine/CAIStateGroup_GoToPub.h etc. with the TavernKeeper rows' opt-ins; the body is theirs without the alive
  test (retail shows the same instruction stream). Its IsOriginatedByThing constructor is declared only (new opt-in
  ORIGINATED_CTOR_DECL): the home 0x006AF2B0 is strong (NODUPLICATES), so a new pick-any copy would be an LNK2005 (6b, first run);
  the call was already out of line, the leaf is unchanged. RELOCATION_MATCH (was RELOCATION_MATCH), 0 NEQ. HAND pair: the stand-in
  `?AIAction_WaitForMessage@...` -> the PDB callback spelling (A rule 2657 item 2: same function, carried in the kit).

**Names.** grep -F in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv: the callback spelling in Ego_r and
FableWin; ?GetPaymentRequestReplyMessage@CAIStateGroup_GoToPub@@IAE_NXZ in Ego_r and FableWin. No DESCRIPTIVE line.

**Old spellings (A rule 2657).** The row's stand-in self spelling had no binder at HEAD. The two stand-in callee spellings lose their only
binders here (TABLE_CHANGES deletes both lines). The twin 0x00969760 defines a different stand-in (`...ABUCFilter_Bind2@@...`), untouched.

**Headers (4, default-off, add-only).**
- engine/CAIStateGroupBase.h: FABLE_RETAIL_CAISTATEGROUPBASE_WAITMESSAGE_BODY (needs ..._WAITMESSAGE): the member template body after the
  class, not inline. Includers need CWorld / CAIBrain / CMessageEventManager complete before the first call (MSVC binds at instantiation).
- engine/CMessageEventManager.h: FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_OUTOFLINE (needs FINDRECENT_DECL, not FINDRECENT): the
  FINDRECENT walk defined after the class, not inline.
- engine/CAIStateGroup_GoToPub.h: FABLE_RETAIL_CAISTATEGROUP_GOTOPUB_PAYMENTREPLY: the PDB declaration of GetPaymentRequestReplyMessage.
- engine/CMessageEventFilters.h: FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL: the IsOriginatedByThing constructor declared only
  (instead of the noinline inline body). (The TavernKeeper rows keep their HEAD pick-any copies of it: HEAD debt, unchanged.)
No includer defines them except the rows of this kit (gate 4b).

**Tests.** Unchanged. 0x00947E20's test is a self-contained copy of its old source (it still builds and passes; its "verbatim" copy now
describes the HEAD model, behaviour unchanged).

**Link items cleared (group 2 wrong binding).** 0x0091A670 (split_fixable -> agree_pdb), 0x0091A5B0 (split_fixable -> agree_pdb: its only
stand-in binding was this row's).

**Home changes.** 0x0091A670: strong stand-in -> pick-any template instance (the row). Binders 0x00968460 / 0x00968510: their differing
pick-any copies of 0x0091A670 -> identical copies; they newly emit identical pick-any copies of 0x0091A5B0. 0x00947E20: its strong stand-in
definition leaves; it emits identical copies of 0x0091A670 / 0x0091A5B0.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00968460, 0x00968510, 0x00947E20 (binders, above), 0x0091A5B0 (table
line only); all in no pause file. Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv (2): 0x0091A670 and 0x0091A5B0 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CAIStateGroupBase::AIAction_WaitForMessageCallback<Bind3> takes its PDB name on row 0x0091A670 with one shared header body; its callers 0x00968460 / 0x00968510 / 0x00947E20 emit identical copies, 4 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B3): row 0x0091A670 was a stand-in on a local model; the TavernKeeper rows defined their own differing copies and 0x00947E20 a stand-in. One default-off header body (CAIStateGroupBase.h) plus FindMostRecentMessage visible but out of line (new FINDRECENT_OUTOFLINE, as retail's /Ob1 TU) gives every caller the retail copies with leaves unchanged; 0x00947E20 is ported onto the shared headers. Built at ad98352e96.`
