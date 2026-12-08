# Agent NFB14 (2026-12-08): account B's five name lines (acctB_b12a17 / acctB_b12b19)

Workspace: $A = $S/w23/agentNFB14. Base: $W = wt_T1B2 at 49539cb647, as a symlink sandbox in $A/base.

## Count
4 runs, 18 rows: mapdesc 15, round 1, lsize 1, guid 1.

| run | rows | serves | grade (strict) | table | tracker moves |
|---|---|---|---|---|---|
| mapdesc | 15 | acctB_b12a17 (line 14468) + ruling R-NFB13-3 | 15 RELOCATION_MATCH (HEAD: 6 LEAF_MISMATCH) | 15 delete, 13 add, 1 hand add | 9 |
| round | 1 | acctB_b12b19 line 14469 | RELOCATION_MATCH (HEAD: LEAF_MISMATCH) | none | 1 (005cc530 agree_unverified -> agree_pdb) |
| lsize | 1 | acctB_b12b19 line 14470 | MATCH (unchanged; relabel only) | none | 0 |
| guid | 1 | acctB_b12b19 line 14471 | non-strict RM; strict HEADER_POLICY unchanged from HEAD | 1 delete | 1 (012b8ff4 split_unknown -> standin) |

Moves: runs/EXPECTED_MOVES_ALL.tsv (11 lines).

## Landing order
mapdesc -> round -> lsize -> guid. The four runs share no file, header or table line, so the order only follows the brief.
- mapdesc and round are already landed in main: batches 2026-12-08_landing_nfb14_mapdesc / _round. NFB13's rbt landed after mapdesc.
- lsize and guid are not landed yet (checked in main's batches/ at hand-back); they are next. Their orig/ still equals main's files.
- Each run's land_check pre stops only at the claim line (claim NFB14). lcrest gives PASS for all four.

## reloc_bindings lines deleted or respelt (full lists in each run's README)
- **mapdesc:**
  - 15 deletes. These include `??4?$_Rb_tree@KK...` 00512ce0 00517060, the R-NFB13-3 line; after the run no line names the K operator= at 0x00512CE0.
  - 13 adds: the CMapDesc / J spellings.
  - 1 hand add: the K `__destroy_aux<set<unsigned long>*>` -> 00ae76e0, witnessed by B's 0x00AE2E20. It clears B's RELOC_CONFLICT.
- **guid:** 1 delete, `?g_anyDeviceGuid@@3U_GUID@@B 012b8ff4 00c5db40`. There is no add: the `__GUID_0...0` pair is already bound by witness 00c5e4e0.
- **round, lsize:** none.

## Header opt-ins
None. No HEADERS/ overlay in any run, no shared header edited, no `// Flags:` change.

## Per-line answers
- **14468 mapdesc:** the vector<CStaticMapGenerationVisibiilityInfo::CMapDesc> family.
  - Element: {std::set<long> VisibleMaps}. Both PDB sets have it, with the spelling `Visibiility`.
  - B's suspects:
    - 0x0051C470 / 0x0051C920 / 0x0051D030: vector<CMapDesc> members.
    - 0x00512CE0: _Rb_tree<long>::operator=.
    - 0x00517060: fill<CMapDesc*>.
  - Uncertain identities go to FLAGS.tsv: 0x00513700, the 0x00514210 / 0x00515660 pair, and 0x00517850.
- **14469 round:** `?GFRoundFloatNear@@YIMMJ@Z`.
  - FableWin only: one PDB, used as proven.
  - Same body: the engine/GFPackFloat.h text, written out of line, grades RELOCATION_MATCH.
  - No landed binders.
- **14470 lsize:** there is no fold (RULINGS_NEEDED RN-NFB14-1).
  - Retail has no ICF, there are 54 byte-identical twins at separate addresses, and the address has one caller, whose FableWin twin uses list<CIntelligentPointer<CThing> >.
  - The self was already right. Only the catalog label changes. FOLD_LIST_ADDS.tsv is empty.
- **14471 guid:** the SDK name `__GUID_00000000_0000_0000_0000_000000000000` wins.
  - It is __uuidof(0)'s pick-any datum, defined by GameCODA SalOutputKS.obj.
  - Retail 0x012B8FF4 lies in that object's .rdata run, and one datum means one name.
  - descriptive_names: the style line is replaced by a one-source:gamecoda-sdk line.
- **14472 (0x00C5E220 dsEnumDevices), note only; there is no landed row.**
  - The SDK name is `?dsEnumDevices@@YGHPAU_DSPROPERTY_DIRECTSOUNDDEVICE_DESCRIPTION_A_DATA@@PAX@Z`: a file-static (`t`) function in GameCODA 2.10 CODAApi.lib SalOutputKS.obj, __stdcall, a DirectSound device-enumeration callback.
  - The SDK object relocates `__GUID_00000000_0000_0000_0000_000000000000` from it (+0x18). In retail that is 0x012B8FF4, now named by the guid run.
  - CSalOutputKS::Create (retail 0x00C5E4E0, B's row) passes its address (+0xC7 in the SDK object; retail operand at leaf +0xDF).
  - The future row's author should read the null GUID as `&__uuidof(0)` (or compare against `__uuidof(0)`), not a named global, so it binds the one name.
  - The name is SDK-only and needs a descriptive_names line (basis one-source:gamecoda-sdk).
  - 0x00C5DAA0, the CDSoundAccelerationQuery callback, is a separate function that does the same job for 0x00C5DB40.
- **Optional (landscape header debt):** proposal only, RULINGS_NEEDED RN-NFB14-2. One guarded header holding the FableWin-enumerated LANDSCAPE_EDGE_STRIP_SIDE, included by both headers. It is not add-only (the 10 files that define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH would move), so nothing was changed. An add-only `#ifndef FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS` guard around the stand-in is offered as an unverified alternative.

## Root files
- **FLAGS.tsv:** 10 lines. Uncertain identities, J/K mix-ups in other rows' bindings, gap functions with no manifest entries, list::size stand-in labels, and the same `__GUID_` pattern at 0x012B8DC0.
- **NAME_FIXES.tsv:**
  - Selves for 0x004A9CB0 (J _M_erase) and 0x004AC140 (J ~_Rb_tree): made-up today, bound by the table to the J spellings.
  - A catalog-label fix for 0x00AE76E0. The label landed with mapdesc fails label_agrees; the full template form passes.
- **DEBT.tsv:** the CStaticMapGenerationVisibiilityInfo shared header, 0x00C5DB40's strict HEADER_POLICY, and the J tree helpers' local models.
- **R522_7.tsv:** the 15 mapdesc rows whose row-local model changed more than name / access / qualifiers.
- **DESCRIPTIVE_NAMES.tsv:** the guid line. HEADER_REQUESTS.tsv, HELD.tsv and FOLD_LIST_ADDS.tsv have headers only.

## Learned
- `__uuidof(x)` in VC7.1 emits a pick-any .rdata COMDAT named `__GUID_<hex>`. Two TUs that use the same GUID share one datum, so a vendor object's `__GUID_` name is the name for every reader of that address. The ksmedia DEFINE_GUIDNAMED GUIDs work the same way.
- Before trusting an "ICF-folded" claim, scan retail for byte twins and callers. With no ICF, one caller means one instantiation.
