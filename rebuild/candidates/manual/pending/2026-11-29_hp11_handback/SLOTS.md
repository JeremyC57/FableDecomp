# HP11 item 1 / 2: derived-class slot lists by script (RHP10-2)

## The script (tools/gen_virtuals.py)
- In: derived class, its direct base, the base's VC7.1 probe symbols per slot (vtproof), the base header, the derived header, an
  anchor line inside the derived header's existing retail branch. Out: one add-only block `#ifdef FABLE_RETAIL_<DERIVED>_VIRTUALS`.
- Per retail slot of the derived's primary vftable (rtti-vtables-full.tsv), against the direct base's:
  - slot 0: the destructor stays as the header has it (implicit for CGameScriptThing / CCombatSequenceGeneric, declared for the third);
  - inherited (same func as the base at that slot): never redeclared;
  - override: the base header's own declaration of that slot (by the base's probe symbol, the `// <slot>` comment picking an
    overload, multi-line declarations joined, `= 0` dropped); a pure base slot (`__purecall`) takes its method name from the
    derived's PDB-checked name at the address; access from the derived's PDB symbol letter (U / M / E);
  - appended: the derived header's own line for it, else the PDB name at the address through llvm-undname; with neither, stop;
  - a slot another opt-in of the derived header already declares goes under `#ifndef <that opt-in>` (both may be defined).
- Generated three headers with no hand edit; rerunning the script on HEAD reproduces each new header byte for byte.

## The three classes (VC7.1 probe, RHP10-7; tools/vtproof.py + scope check)
| class | retail vftable | slots | HEAD probe (control) | new probe | drop-one control | coexistence |
|---|---|---:|---|---|---|---|
| CGameScriptThing : CScriptThing | 0x012852CC | 79 | DTOR 1, EQ 2, DIFF 57, DIFF_SCOPE 19 | DTOR 1, EQ 59, PDB2 19 | slot 46 -> DIFF; slot 2 -> DIFF_SCOPE | + UNIQUEID QUERIES ISNULL ISALIVE MSGGETTHINGSKILLED CREATENULLTHING: all 79 |
| CCombatSequenceGeneric : CCombatSequenceBase | 0x01261D74 | 20 | slots 1 / 2 / 15 `__purecall`, DIFF 8, DIFF_SCOPE 3, MISSING 1 | DTOR 1, EQ 15, PDB2 4 | slot 15 -> DIFF (`__purecall`) | + MODULES ONCREATESPECIAL: all 20 |
| CScriptGameResourceObjectScriptedThing : ..Base | 0x0128D86C | 31 | DIFF 21, DIFF_SCOPE 7, MISSING 1 | DTOR 1, EQ 23, PDB2 7 | slot 14 (Speak overload) -> DIFF | + FOLLOW_ROUTE CLEARALLACTIONS: all 31 |
- Scope check (advisor): vtproof used to accept any both-sets symbol at a slot with no listed name, so an undeclared override (the
  base's own `?X@CScriptThing@@`) read PDB2. Now an override slot must carry a symbol scoped to the derived class and an inherited
  slot must not (DIFF_SCOPE otherwise). The HEAD probes' DIFF_SCOPE counts are those slots.
- Item 2: the pure slots 1, 2, 15 resolve to `__purecall` on the base (HEAD probe, base `_VIRTUALS` on) and to
  ?OnCreate@ / ?GetName@ / ?GetZone@CCombatSequenceGeneric on the new probe.
- One-set slot names (FableWin only, char-for-char): ?GetScriptCounter@CGameScriptThing@@UAEJXZ (slot 74, 0x008D4690),
  ?OnCreate@CCombatSequenceGeneric@@UAEXXZ (slot 1, 0x006F0750), ?IsNull@CScriptGameResourceObjectScriptedThing@@UBE_NXZ (slot 30,
  0x00905320). The first two are overrides, whose name C++ forces (the base's method); the third is an appended slot. No row self
  changes at these addresses in this pass (RQ HP11-2).
- CGameScriptThing slot 78: ?IsEqualTo@CGameScriptThing@@UBE_NABVCScriptThing@@@Z is public in both PDB sets (the base's is
  protected); the script takes the derived's letter.

## The rows (item 1 pilot: CGameScriptThing, 38 addresses = HP9's VIRT77 list)
- tools/port_cgst.py: 30 of 38 ported and graded (79%, above the 60% stop line): 2 placeholder accessors (GetName / GetPos) and
  28 `CGameScriptThingMethods` stand-ins. 8 sub-shapes with routes in VERDICTS.tsv (local CBaseIntelligentPointer 1, flat
  CScriptThing 2, flat CScriptThing + ScriptMethods return 3, int v EHeroAbility parameter 1, stand-in with an inline helper 1).
- CCombatSequenceGeneric's 7 and the third class's 3 short addresses are not ported this pass: each row is its own shape
  (placeholder `C_<addr>` / `S` / `_Retail` stand-ins reading CCombatSequenceDef fields with no shared header). NOTES item 2.
