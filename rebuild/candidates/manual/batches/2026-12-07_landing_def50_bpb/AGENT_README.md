# runs/bpb (DEF50): R48-3 category B, the 11 frame-pointer CTCInventory / CTCInventoryTrade / CTCInventoryStats rows that carried NF364's YOFF_TU

Rows: 0x00582ACE 0x0058315B 0x0058A0C7 0x0058E208 0x0059CB90 0x0059D270 0x0059ED42 0x0059F51E 0x0059FEE3 0x005D6748 0x005D7081.
No row's own code changes (leaf disassembly identical, `gen/bprobe.py`); no self, table or relabel change; 0 tracker moves.

## What changes
- The file-wide `#pragma optimize("y", off)` (above the includes) is scoped to the row function: `y off` before it, `y on` after.
  With it file-wide, VC7.1 built this TU's pick-any copies with a frame pointer (the CActionParam `??_G`, `list<CActionParam*>` insert /
  _M_create_node, `operator new(size_t, void*)`, CCountedPointer ctors / DeleteData, ...); retail's are frame-pointer omitted.
- `FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_YOFF_TU` (NF364) becomes the new add-only twin
  `FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_SON_TU` (HEADERS/engine/CCountedPointer.h). NF364's block restores `y off`
  after itself by contract; these TUs no longer have y off there, so the twin defines the same specialization (the NF352 body) with no
  pragma and no restore (the state there is already the owner's: s on, y on). With YOFF_TU kept, every header after CCountedPointer.h was
  y-off again and the CActionParam ??_G copies stayed frame-pointer (probe x/b/probe1.txt).
- The CActionParam inline-dtor opt-ins the TU needs (`FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27` / `_STATE_INLINE_DTOR`), as
  DEF49's batch A.

## Gates (evidence/)
- Grades: 11/11 RELOCATION_MATCH PASS non-strict and strict headers + strict leaf, HEAD and new (`runwork` grade logs; GRADES.txt).
- relsym 0 problems (11 objects). ppcheck same 11/11.
- pk_all vs HEAD (gates.sh, pk_new_*.tsv): 0 NEW NEQ on every object; NEQ per object drops 6-8 (e.g. 0x00582ACE 8 -> 1 NEQ, 11 -> 18 EQ).
  The four CActionParam ??_G copies, simulated at their retail addresses (`--addrs`, x/addrs4.tsv): HEAD 0 EQ / 2-3 NEQ, new all EQ, and
  0 EQ->NEQ transitions on any symbol (PROBE_TRANSITIONS.txt).
- vtgate2 (stock): new 11/11 GATE2 OK, HEAD 11/11 BAD.
- hdrcheck2: CCountedPointer.h CHANGED, default=same and every pre-existing macro =same; only the new macro DIFF. Includer preprocess
  compare: INCLUDERS_PP_summary.txt (all 14,812 landed sources / tests naming CCountedPointer: same; blank lines ignored). No file defines the new macro except
  these rows (SON_TU_DEFINERS_count.txt: 0 in the worktree).
- R52-1: one VC7.1 link of the 11 new objects, both orders: 0 LNK2005 (HEAD objects: 0). No stand-in is kept.
- R41-1: no binding change; the header change is add-only (includers preprocess the same), so no other landed object changes.
- Tracker: 0 moves. Witness (all runs): every table line of these rows reproduced (../WITNESS_control_all_runs.txt).
- Header set: engine/CCountedPointer.h is the def lane's (BRIEF_DEF32 / DEF33 chain); not in BRIEF_BEH57's set.
