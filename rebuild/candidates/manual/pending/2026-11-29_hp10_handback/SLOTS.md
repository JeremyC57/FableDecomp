# HP10 item 1: vftable slot lists, base first (RHP8-4, RHP9-6)

## Ranking (evidence/BASE_RANK.tsv, tools/rank_bases.py)
- Input: HP9's VIRT77_HP9.tsv, one verdict per address taken from its BEST body (vtcheck9 writes one line per body). Best-body
  count over the 77: BODY_BASE_SHORT 66, NOT_IN_OWN_VFTABLE 4, UNNAMED 3, OVERRIDE 1 (0x00B6CA20), NOT_NAMED_GAP 1, COMPLEX_CONDITION 1,
  PROBE_FAIL 1. HP9's "69" counted the three UNNAMED-best addresses (0x00453178, 0x004DE0BD, 0x00B4D2C0) as short through another body; the 66 are
  the addresses no body of which reads better.
- Bases = every RTTI ancestor (ghidra_out/rtti_bases.tsv) of the 20 short classes, ranked by short classes beneath, then by the
  rtti_identified addresses (OPEN.tsv) in the primary vftables of the base and every class under it. Top of the list:
  CBaseClass 9 / 1357 (1 slot), CIVCountedPointeeBase 5 / 551, CAIStateGroupBase 5 / 327, CEnginePersistentPrimitiveBase 4 / 108,
  CEngineInternalPrimitiveBase 4 / 106, CEngineInternalPrimitiveOcclusionBase 4 / 64, CBaseClassNonCopyable 2 / 400, ...,
  CResource 1 / 403, CScriptThing 1 class but 38 short addresses (CGameScriptThing's 37).

## What the base headers already hold
evidence/BASEPROBE_HEAD.tsv (tools/baseprobe.py) is a first-pass clang screen of every body with only the macros that enclose the
class line: no in-body macros, no prerequisites, so it shows e.g. CAIStateGroupBase SHORT (its list is under _MEMBERS, inside the body).
The proof is evidence/VTPROOF.tsv (VC7.1, below), run with each base's macros and prerequisites.
The short bodies are the DERIVED headers (e.g. CAIStateGroup_CleanHouse.h and CGameScriptThing.h are generated flat: `void* __vftable;`,
no base). The top bases already declare their whole list in a retail branch, under an existing macro set M:
| base | slots | M (with prerequisite) | `??_7` proof (VC7.1, evidence/VTPROOF.tsv) |
|---|---:|---|---|
| CIVCountedPointeeBase | 2 | FABLE_RETAIL_DEF_CLASS_BASE (+ rebuild_abi.h first) | dtor + 1 EQ, on both `??_7CIVCountedPointeeBase` and the probe table |
| CAIStateGroupBase | 14 | FABLE_RETAIL_CAISTATEGROUPBASE + FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS | dtor + 12 EQ + slot 12 PURE |
| CEnginePersistentPrimitiveBase | 5 | FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE | dtor + 3 EQ + slot 2 PURE (CollectStats) |
| CEngineInternalPrimitiveBase | 28 | the above + FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED + FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER | dtor + 26 EQ + slot 4 PDB2 (WasRendered, both PDB sets) |
| CResource | 10 | FABLE_RETAIL_DEF_CLASS_BASE (+ rebuild_abi.h) | dtor + 9 EQ |
| (sixth, by addresses) CScriptThing | 79 | FABLE_RETAIL_NSCRIPT (+ rebuild_abi.h, engine/CCountedPointer.h) | dtor + 76 EQ + slots 28 / 30 PDB2 (MsgWhoTalkedToMe, MsgWhoExpressedToMe: both PDB sets; no landed self at the address) |
- So for these bases "base first" is a proof, not an edit: no `_VIRTUALS` block was written for them. Duplicating a list into a second
  block would drift and collide when both macros are defined; having `_VIRTUALS` define M would turn on cross-header macros
  (DEF_CLASS_BASE, NSCRIPT: the RHP8-2 hazard). Whether M stands as the base's list macro under RHP8-4 is ruling RQ1.
- Without `_SETCHILDPRIMITIVE_ORDER` the CEngineInternalPrimitiveBase list has the two SetChildPrimitive overloads swapped (slots 7 / 8
  DIFF): NF325's opt-in is part of that base's M.
- CEngineInternalPrimitiveOcclusionBase (29 slots) does not compile alone under its macro (C2100 at line 37: CIVCountedPointer's
  operator* needs an includer-supplied model); it is not proven here (blocker, NOTES).

## One base list written: CCombatSequenceBase (HEADERS/engine/CCombatSequenceBase.h)
- Retail vftable 0x01278FEC, 19 slots; slots 1, 2 and 15 are _purecall. The header (FABLE_RETAIL_CCOMBATSEQUENCEBASE) declared them
  non-pure, so a `??_7CCombatSequenceBase` definer would name ?OnCreate / ?GetName / ?GetZone@CCombatSequenceBase there (VC7.1 probe at
  HEAD: 3 DIFF).
- New opt-in `FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS`: the three declared `= 0` (the old declarations stay in the `#else`, so the
  default preprocesses the same: equiv). Names from the descendants (OnCreate 54 named of 64, GetName 64, GetZone 64; RHP7-10).
  OnCreate keeps its body (both PDB sets carry ?OnCreate@CCombatSequenceBase@@UAEXXZ; derived OnCreate rows call it qualified).
- Probe with the opt-in: dtor + 15 EQ + 3 PURE = all 19 slots. It serves CCombatSequenceGeneric's 7 short addresses once that derived
  header has a retail branch (RQ2).

## Not done (measured gaps, by rank; "unnamed" is the vtlib name-source count, so a destructor or _purecall slot may still be nameable)
| base | gap | blocker |
|---|---|---|
| CEngineInternalPrimitiveOcclusionBase (29) | not proven | does not compile alone under its macro (C2100: CIVCountedPointer operator* needs an includer model) |
| CLandscapeBackgroundSubNodeBase (9) | header body has 4 of 9 slots | 2 slots unnamed in the name sources (first at slot 1); needs names or registered best-evidence lines |
| C3DMeshStats (10) | one flat body, 1 slot | no retail body; 6 slots unnamed (first at slot 4) |
| CBankFileAsync (20) | COMPLEX_CONDITION, not probed | 4 unnamed slots (first at slot 1) |
| CSB (5) | clang probe: header slot 0 pure, retail 0x00A19D00 | not checked under VC7.1; 3 slots unnamed |
| CBankFile (20) | clang MISMATCH at slot 16 (PrepareDataForInclusion) | likely the same template-name normalization artifact as CollectStats; not checked under VC7.1 |
| CMovableResource (4), CBankStateBlock (4), CChunkedFileChunk (11), CBaseObject (2) | clang FULL in a retail body | VC7.1 proof not run (names: 2 / 0 / 8 / 0 named) |

## The `??_7` proof (tools/vtproof.py)
- A probe TU: the macros, the prerequisites, engine/<Class>.h, then `struct FableVt7Probe : <Class> { ~FableVt7Probe(); };` with the
  destructor defined. cl 13.10.3077 (/O2 /Oy /W3 + row defines, then /Od so every vptr store stays). The probe's destructor always emits
  `??_7FableVt7Probe@@6B@`, whose slots are the class's final overriders (slot 0 the probe's own deleting destructor); the class's own
  `??_7` is emitted too when its destructor is inline. Slots are read from the table's relocations, (offset - symbol value) / 4, so the
  RTTI locator is skipped.
- Per retail slot (rtti-vtables-full.tsv, primary vftable): 0x00BFEA08 must be `__purecall` (self_symbols LIBRARY_MATCH `_purecall`);
  an address with a PDB-checked name (vtlib: self_symbols / OPEN / reloc_bindings / SCREEN_BE, kept only when the symbol is in a PDB
  set) must be that exact symbol; slot 0 a `??_E` / `??_G`; otherwise the built symbol must be in Ego_r AND FableWin (PDB2; Ego_d carved names are a third set, reported as PDB2D). Every PDB2 slot above
  was grepped in each set: WasRendered, MsgWhoTalkedToMe, MsgWhoExpressedToMe, CEngineLandscapeRenderer::OnReleaseDefaultPoolResources are in both.
- Planted control: CResource.h with OnResourceLoaded / CanAbortResourceLoad swapped (work/inc_ctl): slots 5 and 6 DIFF (flags).
- Definer set HEAD v new: the five base headers are unchanged (byte-equal to HEAD), so no landed object's `??_7` changes; for the one
  edited header the new block sits under a macro no landed row defines, and equiv_check over its closure is the proof (NOTES).

## How a `__purecall` slot is declared
`virtual <ret> <Name>(<params>) [const] = 0;` at its retail position, with the name, signature, access and cv taken from the
descendants' overrides at that slot index (every override at that index in rtti-vtables-full.tsv names the same method and every such
class descends from the base: the RHP7-10 check). No symbol exists for the base's own method; the slot references `__purecall`.
Precedents in the tree: CAIStateGroupBase `virtual void Update() = 0;` (slot 12), CEngineComponent `PeekSceneFilterFlags() const = 0`
(slot 10), CEnginePersistentPrimitiveBase `CollectStats(...) const = 0` (slot 2); the VC7.1 probe shows each as `__purecall`.
- Measured (tools/purecheck.py): CAIStateGroupBase slot 12 -> every named descendant override is `Update` (84 named, 124 unnamed,
  14 still pure); CEnginePersistentPrimitiveBase slot 2 -> `CollectStats` (43 of 43); CEngineComponent slot 10 -> `PeekSceneFilterFlags`
  (20) and one `Render2DPrimitive` (a body another name shares; a fold candidate, not a naming source), 6 still pure.

## A slot with no PDB name
A destructor slot is named by its class. Any other slot needs a name both PDB sets give at that class and slot (the VC7.1 probe's PDB2
check), or a registered best-evidence line in rebuild/oracles/descriptive_names.tsv; without one the list stops at that slot. None of the
lists above stops: every slot is EQ, PURE, DTOR or PDB2. No DESCRIPTIVE.tsv line was needed.

## 0x00B6CA20, the end-to-end proof (UNITS/hp10_celr)
- CEngineLandscapeRenderer : CEngineComponent; CEngineComponent's 13-slot list is in its retail branch (proof: CELR rows of VTPROOF.tsv).
  Retail overrides slots 0 1 3 4 9 10 11. The header already declared 0 (~), 10 (PeekSceneFilterFlags), 3 (under
  _LOADFOREGROUND_PASS30) and 11 (under _ONRELEASEDEFAULTPOOLRESOURCES).
- New add-only block `FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS`: FrameStart (1), LoadNewScene (3, unless PASS30), Render (4),
  GetConsoleEnableFunctionName (9), OnReleaseDefaultPoolResources (11, unless its opt-in). Only overrides: an inherited slot is never
  redeclared (that would rebind it in every `??_7` definer).
- VC7.1 probe: HEAD (the control) gives slots 1 3 4 9 as CEngineComponent's (DIFF) and 11 as the base's; new gives every slot EQ
  (11 EQ + slot 11 PDB2 + dtor).
- Row: the stand-in `CEngineLandscapeRenderer_Methods` replaced by the header; Leaf the PDB spelling. Gates in NOTES.md / VERDICTS.tsv.
