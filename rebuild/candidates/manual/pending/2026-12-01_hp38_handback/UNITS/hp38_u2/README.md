# Unit hp38_u2 = F569-4, 0x004E284B CFlammableDef::CFlammableDef (HP38; HEAD be45d099a0, base l568/post_trk/trk/after.json)

**STATUS: HELD (RULINGS_NEEDED RHP38-1).** Every gate is met except one: the gained pick-any `??_GCFlammableDef@@UAEPAXI@Z` reads NEQ (46 v 44) at
0x004E2869, a table address, and 0x004E2869's landed object defines the same symbol pick-any too (link order picks the copy). This is
NF532-4's concern and land_check stage_pk's finding. Two pragma probes (`optimize("s")` after the includes, then at the end of the TU)
did not reproduce retail's 44-byte inlined form: the first gives 28 bytes plus an out-of-line 25-byte ??1CFlammableDef, the second is
unchanged. The probe limit is reached, so I stopped.

## Row
- **0x004E284B, self unchanged `??0CFlammableDef@@QAE@XZ`** (agree_pdb). HEAD's file had no `// Leaf:` line; the new one names the self.
  - The row-local CFlammableDef / CBase_0044c0c0 / CMember_004e0a05 models are dropped for engine/CFlammableDef.h (PASS29 layout,
    RTTI_DECLS, new CTOR opt-in) and engine/CFireEffectCreationSet.h (new CTOR opt-in).
  - Callees: `??0CSubDefClassBase@@QAE@XZ` (0x0044C0C0's self) and `??0CFireEffectCreationSet@@QAE@XZ` (0x004E0A05's self), both
    Ego_r + FableWin.
  - The declaration-only `virtual ~CFireEffectCreationSet();` (FableWin `??1CFireEffectCreationSet@@UAE@XZ`) keeps the inline map
    destructor out of this TU (NF569: without it the object gains NEQ copies at 0x004DBB20 / 0x004DD470 / 0x004E0A1F).

## Headers (HEADERS/, HEADERS_hp38_u2.diff; add-only, new opt-ins, from be45d099a0)
- engine/CFlammableDef.h `FABLE_RETAIL_CFLAMMABLEDEF_CTOR` (only with PASS29): `public: CFlammableDef();`.
- engine/CFireEffectCreationSet.h `FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR`: `CFireEffectCreationSet(); virtual ~CFireEffectCreationSet();`.
- pin_asserts 0 (both CFlammableDef asserts already `_AT`). Includers: 4 rows each (evidence/includers). equiv: shared with hp38_u1 (real 0 / 203, token 203 / 203).
- Layout neutrality (probes/clang_probes.txt, fl_on / fl_off): with and without the two opt-ins sizeof(CFlammableDef) = 76, EffectCreationSet
  +0x38, sizeof(CFireEffectCreationSet) = 0x14 (CBaseClass is already polymorphic, so the declared virtual dtor adds no vfptr).
- ??_7 probe (probes/vt7_cflammabledef.txt, VC7.1, dtor-only derived classes): slot tables HEAD v new EQUAL (25 = retail 0x01242984's 25;
  CFireEffectCreationSet's 1; CDefPointeeBase's 10). The opt-ins add no slot. No override is declared, so there is no flipped slot and no control.

## Gates (evidence/)
- **vland:** non-strict RELOCATION_MATCH PASS both sides; strict HEADER_POLICY (SHARED_HEADER_AVAILABLE CFlammableDef) -> RELOCATION_MATCH, 0 warns.
- **objects:** leaf raw-equal 26 / 26; `.drectve` EQUAL; Leaf defined.
  - Gained pick-any definitions: `??_GCFlammableDef`, `??_GCDefPointeeBase`, `??_7CDefPointeeBase`, `??1CSubDefClassBase`, `??1CDefClassBase`,
    `??1CDefPointeeBase` (the vftable the ctor stores now carries the real 25 slots, HEAD's carried 1 stand-in slot `?v00@CFlammableDef`).
- **pk:** default run (pk/pk_n_004e284b.tsv) all gained copies NOADDR leafref n reach n, no NEQ (R524-1: may land).
  - With retail addresses (pk/addrs_u2.tsv, pk_n_004e284b_addrs.tsv): `??_GCDefPointeeBase` EQ at 0x0042D9A0, and
    `??_GCFlammableDef` **NEQ 46 v 44 at 0x004E2869**, leafref n reach n.
  - It is not leaf-referenced (R502-2) and not reachable (R524-1), but it sits at a table address (my own slot add `??_ECFlammableDef` ->
    0x004E2869, and 0x004E2869's self). 0x004E2869's object defines it pick-any as well (definer link below), so this copy could become
    the linked definer: NF532-4, hence the HOLD.
  - Retail 0x004E2869 is the same chain ending `pop ecx` (size-optimised); ours ends `add esp,4`. This is RHP35-3's 0x0041CCE4 / 0x00834CD0 pattern.
  - 0x004E284B, 0x004E2865 and 0x004E2869 are adjacent in retail, so the ctor's TU is probably ??_G's real owner. The likely fix is a combined
    unit with 0x004E2869 (FOLLOWUPS F-HP38-2).
- **callee pairs:** only the two respelled ctors change; both are the targets' selves; the `??_7CFlammableDef@@6B@` data pair is unchanged.
- **layout** (layout/LAYMOVE_u1_hp38.tsv): m_member +56 = EffectCreationSet +56 SAME_OFFSET; sizeof 60 -> 76.
  - The sizeof line reads DIFF: HEAD's view was truncated. NF531-2 is met: 76 is retail-proven (landed 0x004E2865 GetSizeofClass returns 76), the one touched member keeps +0x38, and the ctor has no sizeof / new / by-value use.
  - Tool: the committed laymove.py reads NO_FIELD on HEAD's `CMember_004e0a05 m_member (empty)`, because its parser drops a member line ending in `(empty)`.
  - laymove_hp38.py (tools/) changes only that line. It reproduces the committed tool's output on the RHP37-2 calibration set ($S/laycal r1 / r2 / u1, 26 / 26 identical, = r2tool outputs).
  - The other 3 rows read the same with both tools.
- **definer link** (link/): the unit gains pick-any `??_GCFlammableDef@@UAEPAXI@Z`, the `// Leaf:` self of landed 0x004E2869 (the only rec-dump
  row whose self is one of the gained symbols). HEAD 0x004E2869 compiled and linked with HEAD v new 0x004E284B (job_u2link.sh states the
  expectation first): duplicates 1 = 1, added 0. The one duplicate is HEAD debt: `??0CFlammableDef@@QAE@XZ`, defined strong by 0x004E284B and as a
  pick-any copy (EQ, pk) by 0x004E2869's MakeOne device.
  - Control (+ a planted second copy of the new 0x004E284B object): the stated expectation was "+1 ??0CFlammableDef@@QAE@XZ". The link shows
    it as a second DUP line for that symbol (1 -> 2), not as an added symbol, because HEAD already carries that duplicate. So the control is
    seen, but not by link_dups' added-symbol count.
  - 0x004E2869's object defines `??_GCFlammableDef` as a COMDAT (llvm-objdump -t, link/nm_004e2869_symbols.txt), as does the new 0x004E284B.
    Neither is strong, so the linker keeps whichever comes first. That is the NF532-4 risk behind the hold.
  - The hp38_u1 link set (0x007EC710 / 0x00899D50 with all four HP38 rows) also adds 0.
- **name_gate:** FAIL(7) -> PASS.
- **table:** control on HEAD 3 / 3. TABLE_CHANGES (apply_table --dry: misses 0, multi-target 21 = 21):
  - delete `??0CBase_0044c0c0` / `??0CMember_004e0a05`: the census finds those classes as code only in HEAD's 0x004E284B, and the PDB pairs are already tabled under 0044c57d / 004e59e1;
  - add slot pairs `??_ECFlammableDef` -> 0x004E2869 and `?GetSizeofClass@CFlammableDef@@UAEKXZ` -> 0x004E2865 (both targets' selves).
  - **Not added (derive listed them):**
    - 6 CDefClassBase / CDefPointeeBase slot pairs whose targets are rtti_identified with stand-in selves; adding them would split those targets.
    - 2 `__purecall` pairs at slots 18 / 19 (0x004E599D Transfer, 0x004E5834 Copy): the header does not declare those overrides. Follow-up F-HP38-1.
- **T3:** nf372 line 2901 closed. nf359 line 2876 and nf303 line 698 are pull_and_restore (T3_PULL.tsv).
- **tracker:** 0x0044C0C0 and 0x004E0A05 split_fixable -> agree_pdb (EXPECTED_MOVES); 0x004E2869 / 0x004E2865 gain the slot spelling, status unchanged; 0 NEW_SPLIT.
