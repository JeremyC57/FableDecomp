# Does retail fold identical bodies? No (PLAN3 N1 round 2, item 1)

Short answer: **the retail link did not fold identical functions (no /OPT:ICF), and it kept unreferenced COMDATs (/OPT:NOREF).** A
retail address is one function, so every address has exactly one right name. An external COMDAT symbol can never sit at two
retail addresses, folded or not, so a symbol that is the self of two or more landed rows is wrong for at least one of them.

## Evidence (Fable.exe, read with `fold/refs.py` and `fold/fold.py`; census objects at 69940c3a88)
1. **Template instances that are COMDAT by language rule.** 0x00CDD100, 110, 120, 130, 140 and 150 are six byte-identical `jmp 0x00CBD510`
   (`~CScriptBase`) thunks: the implicit `~CLevelScriptBase<T>` of six T (STANDIN_IDENTITY.md; chunk 664's label note). A template
   member is always a COMDAT, so an ICF link would have kept one. `refs.py` finds **no** reference to any of the six (no call, jmp,
   jcc, short jump or 4-byte pointer anywhere in the image), so retail also kept dead COMDATs: /OPT:NOREF, which is consistent with no ICF.
2. **The 176 identical two-home symbols** (TWO_HOMES_TRIAGE.tsv, both "retail targets agree" classes: 168 decorated + 8 C), in
   `fold/IDENTICAL_176.tsv`: the retail bytes are equal at every home over the object length with relocation fields masked (176 / 176).
   77 of them have two or more homes that each have their own retail call sites, for example `??1CCriticalSectionLock@@QAE@XZ`'s homes
   0x00A62960 (12 call sites) and 0x00A629A0 (73 call sites). (The `sel=` column there is the census object's selection: these are the
   strong-only LNK2005 symbols, so it is 1 by construction. It is not retail evidence.)
3. **Pairs named in a PDB, inline / implicit members:** 0x00A62960 v 0x00A629A0 are `CCriticalSectionLock::Release` and
   `~CCriticalSectionLock` (identical bodies, the destructor inlines Release): retail's order 0x00A62920 ctor / 0x00A62960 /
   0x00A62980 Lock / 0x00A629A0 is Ego_r `lib_critical_section_lock.obj`'s proc order ctor / Release / Lock / ~ (0x00C014B0 / 0x00C014F0 /
   0x00C01510 / 0x00C01530). The `CRetailTree_erase*` destructor pairs (implicit destructors of classes holding an STLport map, always
   COMDAT) are identical at 2 or 3 addresses each.
4. **The PDB build folds; retail does not.** Ego_r `release\ui_manager.obj` procs 51 CTCInventoryAbilities::SetSpellToAssign and 54
   CTCInventory::SetThingToAssign share Ego_r VA 0x0042D4A1 (likewise 52/55 at 0x0042D494, 53/56 at 0x0042D4AE). In retail they are
   six separate 13-byte functions, 0x0041C965 / 0x0041C972 / 0x0041C994 and 0x0041CA31 / 0x0041CA3E / 0x0041CA52, which this kit names.
   So a folded Ego_r VA (one public for several procs) never proves that retail folded.

## The one PDB-folded K06 address, 0x00BFEA30
This is not a fold. The VC7.1 `msvcrt.lib` chkstk member defines `__alloca_probe` and `__chkstk` as two public labels at section 1,
offset 0 of one body. The compiler picks which name a caller emits, so the `__alloca_probe` binder 0x00C8DC90 stays as it is
(coordinator ruling, 2026-12-15). It is an exception in the K04-K06 results table.
