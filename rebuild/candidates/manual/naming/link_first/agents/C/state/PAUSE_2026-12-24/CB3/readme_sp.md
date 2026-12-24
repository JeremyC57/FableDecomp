# C_SPAWNEDHDR_1: 130 script rows get retail's `~CSpawnedFuncBase` (first of four kits)

Account C kit (builder CB3). ROWN landed rows, one `#define` more in each, and one new switch in `engine/CSpawnedFuncBase.h`, off by default. No compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`, `--headers`) at BASESHA, gated at GATEDSHA.

## 1. What changes, and why

Script rows that start a function in a thread of its own (`CSpawnedFunc<T>`, `CActiveEntityScript<T>` and the like) hold a copy of the base class's destructor `??1CSpawnedFuncBase@@UAE@XZ` (home 0x00CDD4C0) in their object. That destructor is the compiler's own.
Its member `PPredicate` is a `CCountedPointer<const NScript::CPredicateBase>`. Retail calls the pointer's destructor out of line at 0x00CDD4F0; in these rows VC7.1 wrote its body into the copy.

| | Fable.exe 0x00CDD4C0 | The copy before | Now |
|---|---|---|---|
| Length | 35 bytes | 76 bytes | 35 bytes |
| Release of the predicate | calls 0x00CDD4F0 | written out in place | calls 0x00CDD4F0 |

The copy is used: the deleting destructors of the spawned function classes in the same object call it. Fable.exe has no such 76-byte form anywhere (`used_copies/USED_COPIES.tsv`, result "not in retail").

**The switch.** `FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` declares `CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer()` before the class, without a body, so the compiler has to call it. It stands inside the header's existing branch
`FABLE_RETAIL_SUSPENDABLE_PROCESS`. Each row sets it on the line after its `#define FABLE_RETAIL_SUSPENDABLE_PROCESS`. Account A chose the form with a switch (log, 2026-12-23), because gate step 4b stops at every other row whose text changes.

**Effect, measured on the objects before and after** (every section except debug data; `logs/SPAWNED_COPIES.tsv` has one line per row, made by `logs/hdrcmp.py`):
EFFECT

## 2. Evidence

- **Out-of-line call**: read from Fable.exe at 0x00CDD4C0; the landed row 0x00CDD4C0 has it.
- **Name**: `??1?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@QAE@XZ` stands in FableWin.pdb; it is landed at 0x00CDD4F0.
- **All other users of the header**: OFFLINE
- **Gate steps run before the gate**, with the kit applied at PREBASE: STEPS
- **Class tables**: gate step 6: STEP6
- **Behaviour tests**: `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- `name_risk/research/used_copies/USED_COPIES.tsv`, home 0x00CDD4C0: **ROWN** of 519 used copies that Fable.exe does not have. C_SPAWNEDHDR_2, _3 and _4 take the rest (130, 130, 129).

## 4. Not checked, and left out

- The other copies of these objects that differ from their landed function are not part of this kit (section below).
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: ROWN script rows make retail's own ~CSpawnedFuncBase (C_SPAWNEDHDR_1)`
- Body: `Retail's ~CSpawnedFuncBase calls the destructor of its predicate pointer; the copies in our script rows had it written out, a form Fable.exe does not have. A switch in engine/CSpawnedFuncBase.h, off by default, declares that destructor without a body. ROWN rows set it; their copies equal Fable.exe at 0x00CDD4C0, no own function changes, and every row without the switch sees the same text as before. First of four kits for 519 rows.`
