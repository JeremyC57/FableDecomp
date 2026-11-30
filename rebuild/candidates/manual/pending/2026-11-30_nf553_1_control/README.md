# NF553-1 non-circular slot-label control (coordinator, 2026-11-30)

The first NF553-1 control compared slot labels with targets that were themselves named from those labels, so it could not catch a
shifted label table. This one compares each slot target's **retail `ret N`** (argument bytes of the `__thiscall` body, following a
tail `jmp` to its target) with the **label's parameter bytes** (`llvm-undname`, pointers / references 4, double / __int64 8, classes
by value from `struct_layouts_egor.tsv`, +4 for a class returned by value). No retail bytes are stored here: only counts and names.

## Files
- `retn.py` / `retn2.py`: the compare (`retn2.py cgsi` or `retn2.py <address TSV>`).
- `retn.tsv`: CGameScriptInterface, every slot of `cgsi_slots_aligned.tsv`.
- `held_rows.tsv` / `held_retn.tsv`: NF554's 192 slot-named held rows (bins hdr_new_slot 121 and nodecl 71) on their own PDB targets.
- `class_rows.tsv` / `class_retn.tsv`: every `rtti_port_compare.tsv` address in the 159 classes those rows belong to (982 addresses).
- `nf553_rows.tsv` / `nf553_retn.tsv`: NF553's 16 virtual class moves.
- `themes.txt`: call targets of retail 0x0088FF30 / 0x00890040 and their Ego_r twins (names and addresses only).

## Result
| set | match | mismatch | unresolved |
|---|---|---|---|
| CGameScriptInterface (917 function slots) | 907 | 0 | 8 `jmp [reg+N]` (vtable-indirect), 2 multi-ret |
| 159 classes of the held rows (982) | 965 | 0 | 15 indirect, 1 multi-ret, 1 by-value template class |
| NF554 held rows (192) | 190 | 0 | 2 indirect (0x00BCFCB0, 0x009357F0) |
| NF553 virtual class moves (16) | 15 | 0 | 1 indirect (0x00B2B820) |

**Reading:** zero mismatches anywhere rules out a shifted label table. It does not prove any single row: 688 of CGSI's 907 matches are
0, 4 or 8 bytes. A slot-named row is issuable when its own `ret N` matches (with the slot label, that is the label plus a signature
check, NF553-1); an unresolved row needs a callee or FSE check instead.

**Amended (NF555, 2026-11-30):** the compare has power only where `ret N` varies along a class's slots. 52 of the 159
classes have one N across every matching slot (`single_n_classes.txt`); a shift there is invisible. Every slot-named row therefore also
needs the NF542-2 callee check (its PDB-build twin calls the same named callees at the same points); a leaf with no calls needs a
slot neighbour with a different N, or it holds.

## The three rtti_conflict rows: the labels are right, the landed rows are misnamed
The first control's "labels contradicted by the bodies" read the landed rows' stand-in callee spellings, not retail. Retail:
- **0x00891AC0 = AddQuestInfoBar** (slot 324): tail-jumps to 0x0064F7FC, whose self is `NPlayerGui::CDrawQuestInfo::AddBar`, `ret 28`
  = the label's seven parameters. The landed row defines AddQuestInfoTimer (0x00891B20's self) and binds `AddCounter(CTimer, ...)` to
  0x0064F7FC.
- **0x00891BB0 = UpdateQuestInfoTimer** (slot 334): tail-jumps to 0x00643F79, a bare `ret 8` stub; Ego_r's
  `CDrawQuestInfo::UpdateTimer` (0x00686E5E) is the same 3-byte stub, while UpdateTick is a real body (retail 0x00644EC4, the target of
  0x00891BF0 = UpdateQuestInfoTick). The landed row defines UpdateQuestInfoTick and binds the placeholder `UpdateTick_00643f79`; the
  self at 0x00643F79 is a junk `?Hook@T@@QAEXHH@Z`.
- **0x00890040 = SetEnvironmentThemeWeightAllInternals** (slot 663): calls 0x006B3600, the proven `CEnvironment::SetThemeWeight`
  (self, bound from 0x00890090), as Ego_r's SetEnvironmentThemeWeightAllInternals calls SetThemeWeight; 0x0088FF30 calls
  TransitionToTheme 0x006B3800, as Ego_r's TransitionToThemeAllInternals does. The landed row defines TransitionToThemeAllInternals.
These are NAME_FIXES on landed rows: respell each self to its label and fix the callee lines with it.
