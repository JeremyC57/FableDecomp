# wfm4 AUDIO (porter WM4AUDIO, 2026-12-02): CAudioParamBlock slots 1 and 2, and their EH funclets

## Rows
| address | role | before | after |
|---|---|---|---|
| 0x00C0AF90 | NEW: parent | wfm2 draft `?ReadSecond@CUnprovenAudioChannelBank@@UAEMI@Z` (held) | `?GetGainTarget@CAudioParamBlock@@UAEMK@Z` |
| 0x01210E95 | NEW: EH funclet of 0x00C0AF90 | pass23 draft (a copy of the parent source) | thin funclet row: `#include` of the parent's landed file |
| 0x00C0B060 | landed co-row: parent | `?ReadFirst@CUnprovenAudioChannelBank@@QAEMI@Z` (row-local models) | `?GetGainValue@CAudioParamBlock@@UAEMK@Z` on the shared headers |
| 0x01210EA7 | landed co-row: EH funclet of 0x00C0B060 | self follows the parent; the test pastes the old row-local model | the same include; the new test is on the shared headers |

Landing order:
1. UNITS/AUDIO with land_all. The header diff comes first (HEADERS_AUDIO.diff), then relabel.tsv.
2. NEW 0x00C0AF90 with verify_and_land.
3. NEW 0x01210E95 in a second verify_and_land call. Its source includes `../src/compiled/00/c0/CAudioParamBlock_GetGainTarget_00c0af90.cpp`, which
   is the file name make_base gives 0x00C0AF90 from NEW/CATALOG.tsv. That file must exist before the funclet compiles.
   - Its payload entry needs `funclet_offset: 0` and `flags: ["/EHsc"]`, as recheck.py builds for landed funclets.

## 1. Identifying the class (F-M2P2-6)
`CUnprovenAudioChannelBank` is the class the repo already lands as **CAudioParamBlock**. There is no new class name to invent. Evidence:
- **Retail table.** The vtable 0x012B1E84 holds `C0B380, C0AF90, C0B060, C0AA10, C0AA40, C0AB60, C0AAD0, C0AC00, C0AC30`. Both rows of this
  unit are slots 1 and 2 of that table (read from Fable.exe at 0x012B1E84).
- **Landed rows.** The landed ctor 0x00C0B200 (`??0CAudioParamBlock@@QAE@PAUCSoundSystem@@@Z`) and dtor 0x00C0A9A0 install that table, and
  SetSlot 0x00C0B380 is its slot 0. The table line `??_7CAudioParamBlock@@6B@ -> 012b1e84` is witnessed by 0x00C0A9A0. The header
  `libpk/CAudioParamBlock.h` already models the class: vptr, `CRampedParam m_gains[16]` at +4, 8 pitch factors at +0x344, 16 + 8 CString names,
  owner at +0x3C4, sizeof 0x3C8. The pass23 draft's "CUnprovenAudioChannelBank" has exactly this layout (laymove: every pair SAME_OFFSET).
- **CRampedParam.** The 52-byte "channel" is libpk/CFader.h's CRampedParam:
  - "First" is `m_value` (+0) and "Second" is `m_target` (+4);
  - "WrapAngle" is `m_bAngle` (+0x30);
  - the wrap is CFader.h's inline `WrapAngle` (pi 0x0128F604, 2pi 0x0128F608, -pi 0x012B1EB8).
- **Libpk has no names.** No PDB set, RTTI, FSE manifest entry, GameCODA SDK symbol or string names it. That was checked by the pass23
  NAMING_EVIDENCE and again here: the egor / egod / fablewin sets have no `PKC*` / CAudioParamBlock entries, and the table at 0x012B1E80
  has no complete-object locator. The class keeps the landed descriptive name, CAudioParamBlock.
- Searches run in this session (2026-12-02):
  - the three PDB name sets (`egor_pdb_names`, `egod_carved_names`, `_fablewin_api`): 0 hits for PKC*, CAudioParamBlock, GetGain*;
  - `refs/fse_api_manifest.json`: 0 hits for 0x00C0AF90 / 0x00C0B060 / GetGain / ParamBlock;
  - retail strings. libpk's trace file names are `.\CSystem.cpp`, `.\CInstance.cpp`, `.\CInstanceManager.cpp`, `.\CFrame.cpp`,
    `.\PKC*.cpp` and `.\PKRA*.cpp`; none names a parameter block, a gain or a channel bank;
  - the GameCODA SDK names already registered (descriptive_names `one-source:gamecoda-sdk`): only Sal* / Float* / EAX / Coda* engine
    classes, none with this 9-slot gain / pitch shape.

  The SDK tree itself (`$S/sdk/gamecoda`) is not on disk on this lane. The pass23 evidence states that CODAApi covers the CODA engine
  and not this libpk owner. If a later SDK read finds a fitting class, the descriptive lines make the respell a one-line correction.

## 2. Method names, index type, virtuality
- The bodies return `m_gains[index].m_target` / `.m_value`, wrapped once for an angle gain: exactly CRampedParam's inline
  `GetTarget()` / `GetValue()` (out of line at 0x00C0B770 / 0x00C0B730). The names are **GetGainTarget** (slot 1) and **GetGainValue**
  (slot 2):
  - they follow the class's own landed GetGain / GetPitch;
  - they do not overload the landed `GetGain(float, unsigned short) const`.
  They are descriptive, so DESCRIPTIVE lines are given for all four addresses (each funclet carries its parent's self, as the tracker
  records it; descriptive_names already has funclet lines, for example 0x01216180..).
- Both are virtual (`UAE`). The retail table read is the proof. The old landed `QAEMI` was a guess from a one-slot row-local model.
- The index is `unsigned long` (`K`), the landed slot siblings' type: SetSlot `QAEXKPAX0`, 0x00C0AA40 `QAEXKPBD`, 0x00C0AAD0 `QAEMK`,
  0x00C0AB60 `QAEXKM`. The bytes are the same either way (`cmp eax,10h ; jb`). Nothing binds either spelling: the table has no line to
  0x00C0AF90 or 0x00C0B060.
- Non-const, like the slot siblings 0x00C0AAD0 / 0x00C0AA10.

## 3. Header (HEADERS_AUDIO.diff, +8 / -0)
- A new opt-in, `FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS`, declares the two virtuals right after SetSlot, in slot order. Every added line
  is inside the `#ifdef`. There is no layout change: the class already has its vptr. sizeof stays 0x3C8 (laymove, and the header's own
  FABLE_STATIC_ASSERTs compile in all three objects).
- **Includers.** The only landed includers are 0x00C0B130 GetPitch (row and test). Neither defines the macro.
  - The exact gcc-cpp comparison DIFFERs only because the static-assert typedef names carry `__LINE__`, which shift by 8. The loose
    comparison (EQUIV_LOOSE) reads 0 / 2 differing, and the planted control (macro forced on) reads 2 / 2.
  - Because the exact text differs, the includer was rechecked with VC7.1: HEAD header v unit header, strict. Both are RM PASS. The row
    object (symbols and every non-debug section) and the test object are RAW_EQUAL.

## 4. Source form: hand-authored, one change at a time
Retail 0x00C0AF90 and 0x00C0B060 are the same 193 bytes except the field displacement: `fld [eax+esi+8]` v `fld [eax+esi+4]`.
1. **Probe 1, pure type and name swap** of the matching wfm2 draft onto the shared headers. It keeps the draft's statement form:
   - `CRampedParam& gain = m_gains[index]; const float value = gain.m_target;`
   - a nested conditional return with literal pi / 2pi.
   Result: RELOCATION_MATCH PASS, ns and st. The reference local is what keeps retail's dead `lea eax,[eax+esi+4]` after the load: the
   `this` of the expanded GetTarget.
2. **Probe 2, `return m_gains[index].GetTarget();`** with the CFader.h opt-in FABLE_RETAIL_CRAMPEDPARAM_GETVALUE. It also matches
   (RM PASS, the same leaf), but the object gains two pick-any copies:
   - `?WrapAngle@@YGMM@Z`, EQ at 0x00C0B4C0. That address is a landed NoDuplicates owner; HEAD carries the same pair through 0x00C3A7D0;
   - `?GetTarget@CRampedParam@@QBEMXZ`, EQ at 0x00C0B770 with `--addrs`.
   It also binds the split data spellings `_kPi` / `_kTwoPi` / `_kMinusPi` (name_gate DEBT).
   **Kept probe 1**, which adds no copy, no definer pair and no data binding:
   - its literals go through the `__real@` pool, which reloc_identity skips;
   - it is the form T3 line nf418 / 3092 asks libpk rows to use.
   Probe 2's pk is in NEW/evidence/pk/probe2_gettarget_pk.tsv. FOLLOWUPS F-WM4AUDIO-6 says how probe 2 becomes debt-free.
3. **0x00C0B060** is probe 1 with `m_value`. Against HEAD:
   - leaf RAW_EQUAL 193 B, 14 relocations, under the map {self, its `__ehhandler$`, the lock respell};
   - every non-debug section is EQUAL under the same map;
   - `.drectve` is EQUAL, although the new row now includes CFader.h / CString.h.
   The row-local models, the dead `extern const float g_pi_0128f604...` declarations and the `UnknownSlot0` placeholder are gone.

## 5. The lock 0x0143BB14 (the only judgement call)
- **What the object is.** Static init 0x01224B20 runs `mov ecx,0x0143BB14 ; call 0x00C1C810` (PKCCriticalSection ctor) and registers
  0x0122ADE0 (`jmp 0x00C1C820`, the dtor). It is libpk's one global PKCCriticalSection, handed to PKCProtectionInstance by every libpk
  scoped lock.
- **Its name.** No source names it. The tracker reads it as split_unknown with 7 table spellings. Landed sources (full grep):
  - 130 spell `g_lock_0143bb14`; one of them, 0x00C12300, uses the U / CGlobalLockTarget type;
  - 5 spell `g_AudioProfileSection_0143bb14`, 3 `g_AtmosProfileSection_0143bb14` and 2 `g_settingsLock` (V and U table lines);
  - 1 spells `g_AutoTinyThunkObject_0143bb14`;
  - a `g_SteeringTimer` (PAD) table line is witnessed by 0x00C094A0, whose source no longer spells it.
- **The choice.** `?g_settingsLock@@3VPKCCriticalSection@@A` is the only landed spelling that is both right-typed (class PKCCriticalSection,
  the header's key) and not an address placeholder.
  - name_gate reads it as DEBT: an existing spelling at an open address with no PDB name.
  - The tracker keeps 7 spellings, so no split widens.
- **The alternatives fail.**
  - The majority `g_lock_0143bb14` is a stand-in (`_<addr>`). name_gate FAILs it (NEW/evidence/name_gate/alt_lock_majority.txt), and the
    brief bars `_<addr>` spellings in the unit.
  - Any new, better name widens the split to 8 spellings and FAILs name_gate.
  - Respelling all ~140 binders is not this unit.
- The pick is recorded as debt, not as proof: DEBT.tsv, FOLLOWUPS F-WM4AUDIO-1 (the unification unit) and a non-blocking line in
  RULINGS_NEEDED.tsv. The coordinator can swap it for another landed spelling in one token per row. Both rows and both tests spell it
  only in one `extern` line and one guard line.

## 6. Tests (R-WFM4-1)
- **What each test is.** Each parent test is the row text verbatim: the same defines, the same shared headers (libpk/CAudioParamBlock.h,
  CFader.h, engine/CString.h, libpk/PKCProtectionInstance.h). No test-local class is defined.
- **Stubs.** The externals are instrumented stubs:
  - the guard's ctor / dtor record order and the section pointer;
  - a write made inside the guard must be the value read;
  - the PKCCriticalSection ctor / dtor count the one global.
  The other slots abort if called.
- **What is checked.**
  - The call goes through the vtable (a `CAudioParamBlock*`). Inputs are 20 indices x angle on/off x 12 values x poke on/off = 960 cases.
  - The return value is compared to the exact float result.
  - The lock is taken then released, once.
  - No write is made to the block, and the out-of-range words (`m_pitchFactors`) are left untouched.
- **Mutations.** Four per row, all FAIL: other field, no wrap, no lock, `>` for `>=`. The `>` mutant first passed, because index 16
  read zeroed memory. The test now seeds m_pitchFactors, so the mutant FAILs.
- **Funclets.** Each funclet test is its parent's test with its own pass pattern (01210e95_TEST PASS / 01210ea7_TEST PASS). The funclet
  has no code of its own.

## 7. What did not apply
- Option S / R3: there is no sibling copy (definers: no landed definer of any symbol the new objects define).
- RHP37-3: no new header (CAudioParamBlock.h exists).
- Table: no line is witnessed by any unit row, so there is nothing to re-derive. Every relocation pair the rows emit is already in the
  table (PKCProtectionInstance ctor / dtor witnessed by 0x00C10B00; g_settingsLock V witnessed by 0x00C14B50): duplicates under NF517,
  not adds.
