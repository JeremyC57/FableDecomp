# Landing DEF51 (2026-12-07): the implicit ~CSubDefClassBase becomes the header default (Q50-1); 0x0054A480 respelt to CActionParamFloat

Two runs land (6 rows), with 1 tracker move.

| record | rows | kind |
|---|---|---|
| this (fl) | 0x0054A480 respelt from the unscoped `??_GCActionParam@@UAEPAXI@Z` (shared with 5 other rows) to FableWin's `??_GCActionParamFloat@NUISystem@@UAEPAXI@Z` (one PDB; RTTI vftable 0x01248CD0 slot 0), on engine/NUISystem_CActionParamFloat.h. 0x0054B4B0 defines the new add-only `FABLE_RETAIL_CACTIONPARAMFLOAT_INLINE_DTOR` (both PDBs: user-declared public virtual dtor), so its Float `??_G` copy is EQ at 0x0054A480 | respell + port |
| `..._q1` | Q50-1: engine/CSubDefClassBase.h declares no dtor by default, the implicit one both PDBs mark compiler-generated. The keep-declared opt-out `FABLE_RETAIL_CSUBDEFCLASSBASE_DECLARED_DTOR` is defined only in 0x00682810, 0x00603000, 0x00680050 and 0x007CCF50. These rows match on a wrong model: listed debt (`DEBT.tsv`), each queued to be re-ported under the implicit dtor | header + port x4 |

## Rulings
1. **Q51-4 (advisor decision, 2026-12-07): a leaf relocation to the class's `??_7` satisfies Q50-2 condition 1.**
   - The parenthetical "(pk_all: leaf-referenced)" in Q50-2 named the wrong instrument: pk does not follow vftables. Everything else in Q50-2
     stands.
   - Evidence per exempt copy, in RETAIL_DISCARDED.tsv's leaf-reference column: two relocations from the same object.
     - The matched leaf relocates to `??_7X`.
     - That object's own `??_7X` COMDAT slot relocates to the `??_GX` copy.
     - X is the same class in both. For fl's gained copy, X is the base `CActionParam`, not `CActionParamFloat`.
   - A copy whose vftable is referenced only by a non-leaf helper in the TU is not exempt.
2. **Q51-1 (coordinator, advisor agreed): yes.** A header overlay does not reach includers that come in through root headers. A census of a
   non-add-only header change swaps the header into a full include-tree copy. Earlier add-only censuses stand, because hdrcheck2's
   `default=same` does not depend on the overlay. GOTCHAS has the line; the def-lane brief carries the rule.
3. **Q51-2 (coordinator, advisor agreed): yes, include-only.** The def lane may include engine/CThingPlayerCreature.h, a BEH-lane header, without
   editing it. HEAD's 0x004804DE / 0x004830A1 already include it.
4. **Q51-3 (coordinator, advisor agreed): the EBOOL respell does not wait on the header.**
   - HEAD's 0x004804DE and 0x004830A1 already declare a local `CTCFishing`, so under strict headers HEAD is HEADER_POLICY too.
   - R57-3 parity applies in the def lane as in the BEH lane: a narrow respell that keeps HEAD's row-local model does not add the policy failure.
   - So the EBOOL respell may land with the local models kept. Porting them onto engine/CTCFishing.h (add-only IsActive opt-in, includer proof)
     is a queue line. CTCFishing.h was in neither lane's set; it is now the def lane's.
5. **q1's pk FAIL is the HEAD-baseline artefact (landing beh55, R55-5).**
   - land_check compiles HEAD's source against the new header, and 13 NEQ copies in 0x00682810 / 0x00603000 read "not identical in HEAD and new".
   - Compiled at one path (HEAD source + HEAD header v landed source + new header, at a clean HEAD worktree), all four opt-out rows are SAME
     (`../..._q1/coordinator/ONE_PATH_AND_TEST.txt`).
   - The witness and rename stages then ran alone: 4 / 4 rows, control 26 / 26.

## Coordinator checks
- Both headers are unchanged since the agent's worktree (26e7424c6a).
  - NUISystem_CActionParamFloat.h is add-only, with one static assert pinned at its old line.
  - CSubDefClassBase.h makes the ruled default flip.
- **q1 census, complete at landing:**
  - DEF51 regraded every includer: 4,080 identical, 124 alignment-only (F51-2), and 161 DIFF on pass 1. Pass 2 recompiled those at one path:
    2 differ only in `$SG` numbering, and 159 are `/Od` tests that pass on both sides.
  - New includers since the worktree (`q1_delta.sh`, closure mode): 1, SAME.
  - Includers whose source changed (3), or whose closure headers changed (28), since the worktree: 31. HEAD header v new header at one path, at
    a clean HEAD worktree: 30 SAME.
    - The DIFF is the `/Od` test of 0x00934410, which drops its out-of-line `??1CSubDefClassBase`. Behaviour: HEAD PASS, new PASS.
  - No object becomes newly NEQ.
- **fl, an object-level check of the Float binding (R41-1):**
  - Every landed source naming CActionParamFloat (8 rows) was compiled at the landed state. Only 0x0054A480 (self) and 0x0054B4B0 emit
    `??_GCActionParamFloat@NUISystem@@UAEPAXI@Z`, and 0x0054B4B0's copy is EQ at 0x0054A480.
  - The base `??_GCActionParam@NUISystem@@UAEPAXI@Z` copy that 0x0054A480's object gains (NOADDR) is symeq-identical, relocations included, to
    0x0054B4B0's existing copy: one shape (`coordinator/FLOAT_DEFINERS_AND_SYMEQ.txt`).
- land_check:
  - pre PASS; land 2 / 4, 0 held.
  - fl post PASS: pk OK, with 15 NEQ debt lines each also NEQ in HEAD's object; witness 2 / 2.
- Derived lines: 4, all `??_E`. None applied.
- R52-1: q1 links in both orders with 0 LNK2005. fl's one LNK2005 (the shared `MakeOne` helper of the CActionParam stand-in rows) is the same at
  HEAD (F51-4).
- Tracker: exactly 1 move, 0x0054A480 agree_std → agree_pdb. agree_pdb is now 34,093.

## Held, and open (`PRIORITY def52`)
- The EBOOL respell 0x0047CEF3 (held/eb): may land under ruling 4.
- The Q50-2 binding, last. Its preconditions:
  - the 4 out-of-line copies (0x00535AB0, 0x00535AC0, 0x0054DF50, 0x00544D20);
  - 0x0047E196's 2 frame-pointer copies.
- 0x005A3E47 / 0x005A79E6 (ruling 3).
- The C-pragma objects; F49-5; 0x004292C0 (its STLport name is in no PDB, so it needs a descriptive_names line); DEF49 / DEF50's open list.
- The re-ports of the four opt-out rows under the implicit dtor.
- The 53 flattened sources that embed the old declared dtor (EMBEDDED_COPIES.txt).
