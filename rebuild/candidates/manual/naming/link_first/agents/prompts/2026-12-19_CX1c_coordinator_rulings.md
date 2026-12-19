# Coordinator messages and rulings sent to CX1c, in order

Ruling (coordinator): your recommendation is approved, with one condition.
- (a) Respell every binder that is a template instance or a small row in the same kit, as you propose: DELDATA_1's 6 Resets, and CPTR_1's 009a4490 / 00b433c0 / 00732330 / 005c077f.
- (b) is allowed for the three real-function binders only: 008113c0 CTCEntityEvents::AddEvent, 009d58d0 CBankFileAsync::GetAsyncEntry and 00461acd CHitLocationDef::operator=. Keep the old binding and predict the split_unknown -> split_fixable move through MOVES_ADD.tsv.
- Condition: for those three, the old spelling stays in the binder and no row defines it, so the item is not cleared. It moves to the alias group. List each one in LEFT.tsv (owner, target, the reason, "binder respell left for a follow-up kit"). In the README, count them under "Link items renamed", not "cleared". The queue subject must not claim them as cleared. Pick them up again later in a follow-up kit (a callee respell in each binder) once the cheap items are done.
- CX1_CPTR_2: the --pk-debt route is fine to try. Book a PK_DEBT copy only if the differing ReleaseData copy is not the one the linker would pick for retail 0x0044F3B2, that is, if the landed emitter's copy stays the home. Otherwise hold it with the reason.

---

Ruling (coordinator) on 005bc6d6: (ii), the full fix. Not (i).
Why: under (i), 0061b3c0 would call ?RenderUIBackdropQuad@CTCInventoryBase@NInventory@@QAEXM@Z, which no row defines (the self 005bc6d6 still defines the stand-in). That adds an unresolved reference where today the call resolves. A link-first kit must not make the link worse. Ruling (b) was for binders that keep a spelling that still resolves; this is the opposite case.
So: merge INVDRAW_1 into INVDRAW_2. Respell the self 005bc6d6 to the PDB name, port 0061b3c0 and the 4 sibling Draw rows onto engine/NInventory_CTCInventoryBase.h (guarded header opt-ins for CTCInventoryExperience / Trade / CTCInventory / Map, as you describe), and port 0055d5d0. When it lands, every binder and the self say the PDB name. If one sibling cannot match on the header, hold the whole set (with the attempts in holds.tsv) rather than land a partial one that leaves an unresolved name.
Order: the PDB-proven singles kit first, as you planned, then INVDRAW_2, then the PKCTRList pilot. Carry on with q13.

---

Rulings (coordinator) on the PKCTRList pilot:
(1) vtgate2 BAD for no RTTI: VT_ACCEPT is allowed, with the vtnortti evidence in logs/ as the pass33 kits had, plus a hand check of every slot against the retail table. The RETAIL_LONGER note is fine to accept when the extra entry is the next table's _purecall and you say so in VT_ACCEPT.
(2) Land the 10-byte ctor 0x00C09DE0 in the same kit (a NEW_ROWS line, RELOCATION_MATCH with a test), so the ??_7 binding comes from a landed row. Do not bind from an unlanded row. If the ctor does not match, hold the instance.
(3) Not rule 3: the rows are explicit instantiations of the shared PKCTRList header (`template class PKCTRList<T>;`), as ruled for CCountedPointer. The 5 slot forwarders are in scope: their gap-scan stand-in names (?Run@T@@QAEXXZ etc.) are made up and shared across addresses, which is exactly the collision work. Respell them to their PDB / template member names (MorphToArray, MorphToTree, Find, Remove, Add) in the same kit. Use descriptive_names lines only where no PDB gives the instance.
Scale: build the CListItem instance first as a single kit (dtor, ??_G, ctor, 5 forwarders) and send it to me. If it gates clean, batch the other instances about 4 per kit, cheapest first, interleaved with the rest of the list (do not let PKCTRList crowd out the other items). Any instance that cannot match goes to holds.tsv.
Also noted: optimize("s") on the DEFDTOR_1 Def ctors is fine (established row pragma; cite the owner TU / retail form in the row comment).

---

The usage limit has reset; continue from where you stopped (you were about to write the PKCTRList<CListItem> forwarder rows and the ctor row). My rulings on the pilot (VT_ACCEPT with vtnortti evidence, land the ctor 0x00C09DE0 in the kit, the 5 forwarders respelt in the same kit, not rule 3, CListItem first as one kit) should already be in your context; if not, say so. No build chain is running now (I checked: no run_kits / land_check / gd_gate processes), so q15 (GFSER_1, CPTR_1, INVDRAW_2) and q16 (DEFDTOR_1, PDBSELF_5) need to be re-run; none of those five kits has a land_check.log with GATES_PASS. Check $S/wt_cx1 is clean before you start. Report each kit that passes as before.

---

Rulings (coordinator):
- PKCContainer_00c17b70 in the ctor's mangled parameter type: accepted. It is the header's existing class spelling, used by 156 landed files, so the new ctor must use the same one (one name per address everywhere). Renaming it is cosmetic and out of link-first scope. It is not a new placeholder this kit introduces. Add one line to the kit's README saying the placeholder gate's note on it is accepted for that reason, and accept the note in the kit's gate (RESIDUAL_OK or the matching accept file) rather than editing the gate. I am logging the name as naming debt for later.
- CPTR_1, the automatic LEFT line for 005c1e91: harmless as you read it. Keep 005c1e91 in the kit for the IDENTICAL DeleteData copy. If the gate stops on that LEFT line, tell me; do not drop the row.
The rest is as you planned.

---

INVDRAW_2 is committed and queued (15278ad3e7). Rulings (coordinator):
1. RETAIL_LONGER where the extra dword is slot 0 of the next table (the list's stack-visitor table, referenced in code by that instance's ForEach, e.g. 0x012B28C8 at 0x00C153BF): acceptable under ruling (1). The principle is the same as with _purecall: the retail table ends where a separately referenced table begins. Cite the referencing instruction in VT_ACCEPT and the hand slot log, as you do.
2. The CSegment instance: your table-chain reading is sound, and one address = one name requires the fix, but CSegmentList is in neither PDB name set, so it is a descriptive name. Do it as its own kit, CX1_PKLIST_SEG, after PKLIST_2 / PKLIST_3:
   - respell 00c2dde0 / 00c2dfc0 to CSegmentList's ??1 / ??_G, each with a descriptive_names line (basis: the 0x012B4788 table chain, slot 16 TransferAllFrom, the CSegmentNameComparator slots), and check that the 00c2dde0 body stores 0x012B4788 before the base part, as a derived destructor should. If the body does not support "CSegmentList", stop and tell me;
   - land or respell 0x00C2DCC0 as ??1?$PKCTRList@UCSegment@@@@UAE@XZ and 0x00C2DDC0 as its ??_G (slot 4 of 0x012B4740, ctor 0x00C2DCD0), from libpk/PKCTRList.h like the pilot;
   - respell every binder of the old spelling in the same kit, so no binder is left on a name that no row defines.
   Keep the CSegment instance on hold until that kit passes.
Order: wait for PKLIST_1's gate, queue PKLIST_2 and PKLIST_3, then PKLIST_SEG, interleaved with the rest of the list.

---

Ruling (coordinator): yes, the caller/table chain is enough. Build CX1_PKLIST_SEG after PKLIST_2/3.
Reason: retail kept the two identical 7-byte bodies as separate functions (no identical-code folding), so each address is identified by who calls it. 00c2dfc0 (slot 4 of 0x012B4788, the concrete table with CSegmentNameComparator slots 0-3 and TransferAllFrom@CSegmentList slot 16) calls 00c2dde0. 00c2ddc0 (slot 4 of the abstract table 0x012B4740, stored by ctor 0x00C2DCD0) calls 0x00C2DCC0. That is retail evidence, not inference from the body. My earlier "check the body stores 0x012B4788" condition is withdrawn: you showed that no destructor in this family can carry its own store.
In the kit: put the chain (the two calls, the two table slots, the table references 0x00C2DE9B / 0x00C2DE0F) in each descriptive_names line and in the README; use CSegmentList consistently with the landed TransferAllFrom@CSegmentList spelling; respell every binder of the old spelling in the same kit.
CHUNKSAVE_1 noted; send it when it gates.

---

Rulings (coordinator):
1) (A). Name the 0x012B4788 class CSegmentListBase (descriptive): 00c2dde0 = ??1CSegmentListBase@@UAE@XZ, 00c2dfc0 = its ??_G, and its ctor 0x00C2DE90 (if you land it) = ??0CSegmentListBase@@QAE@XZ. Model it in libpk/CSegmentFile.h (or the header that already holds the libpk list classes) as an add-only class between PKCTRList<CSegment> and CSegmentList, only if the landed CSegmentList rows keep their bytes; otherwise keep it declaration-only. Leave TransferAllFrom@CSegmentList (00c2deb0) and the landed CSegmentList spellings as they are: renaming them is cosmetic. In each descriptive_names line, give the basis: the table chain, 0x012B4788 referenced only by its ctor 0x00C2DE90, the 18 slots shared with 0x012B47D0 except slot 4, and "intermediate class, name descriptive". Then build PKLIST_SEG as ordered.
2) The OWNERS_ADD hook (staging the ctor owner rows as FILES replace + OWNERS, proven by 7d LEAFEQ with their own leaf unchanged): approved. Put the hook's description in TOOLS_CX1b.txt / your tools notes so it goes into the hand-back.
3) CPTR_1 005c1e91 through OWNERS_ADD instead of the LEFT line: approved, and better than my earlier "keep the LEFT line".

---

Rulings (coordinator):
2) Not approved: hold PKLIST_SEG and the CSegment instance. The problem is not the vtnortti verdict, it is the link. A standalone ??_7CSegmentListBase would reference ?IsEqual@CSegmentListBase / IsLess / IsKeyEqual / IsKeyLess / TransferAllFrom / FindByKey, and no row defines those spellings. That adds six unresolved externals, which a link-first kit must never do (same reason as INVDRAW_1 (i)). VT_ACCEPT cannot cover an unresolved reference.
The right fix probably needs the real hierarchy: the comparator functions inherited from a base (so slots 0-3 resolve to the landed ?Equal@CSegmentNameComparator etc.), and 00c2deb0 / 00c2df20 respelt to the class that defines them, with CSegmentList re-parented. That is too expensive for one instance of ~27. Record it in holds.tsv with this analysis (the chain, the constructor signature with the container pointer and `ret 4`, the +4-before-vptr order, the slot table comparison, and the existing HEAD debt on 00c2e080's table). Leave it for the final holds pass, then carry on with PKLIST_2/3 and the rest of the list.
1) Moot while it is held, but your ctor reading (container pointer, derived ctor with the base inline) is right. Note it in the hold.
3) DEFDTOR_1 at 10 rows, with 00457ed6 + its owner 00457e90 held for the 16-vs-1 alignment: approved. The other two owners through OWNERS_ADD with ALIGN_ACCEPT, and CPTR_1's 005c1e91: fine.

---

Owner order: wind down now. Do not start any new kit or build chain.
1. If a gate run is in progress and will finish within about 10 minutes, let it finish and report it if it passes. Otherwise stop your own chain processes cleanly (only your own run_kits / land_check / gd_gate / mk_cx1 processes, by PID). Do not leave orphaned chains running. List the PIDs you stopped.
2. Leave $S/wt_cx1 clean. If it has uncommitted work you need to keep, stash it with a clear message ("CX1c wind-down <time>: <what>") and say so.
3. Bring the state up to date so the next agent can resume exactly where you stopped:
   - $S/p9_cx1/STATE_CX1.md: a new CX1c section with every kit and its status (passed and reported, queued in qNN, built but not gated, held with reason), the queue files run_q*.out / q-lists, and the next steps in order;
   - ACCOUNT.tsv and holds.tsv: current;
   - TOOLS_CX1b.txt (or a new TOOLS_CX1c.txt): every tool you added or changed (OWNERS_ADD hook in mk_cx1.sh, the PKLIST test/kit helpers, the PassPattern checks, anything else), with where each one lives.
4. Do NOT commit or push. Tell me the exact paths to collect: the state dir, every tool file you changed or added (full paths), the kit work dirs that are built but not landed ($S/p9_cx1/kits/<KIT>), and any prompt text worth keeping. I will copy them into the repo hand-back and push.
Then hand back your final report.
