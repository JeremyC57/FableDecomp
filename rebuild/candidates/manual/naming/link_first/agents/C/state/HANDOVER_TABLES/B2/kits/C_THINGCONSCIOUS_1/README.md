# C_THINGCONSCIOUS_1: CLeader::Main is an inline function of its class, and its class tables are Fable.exe's

Account C kit, made on C's second machine. One row, 0x00EF3F00, 1 new test, no shared header, no switch, no flag (plain /O2 /Oy /W3). The own function does not change a byte (547). Built with VC7.1 RTM (cl 13.10.3077) at 05114a7adc, gated at ae9ccd77c3.

**Copies that differ from their home** (uc_count.py): used: 0 total / 0 new; unused: 0 new.

**On top: what needs reading**

- **The row changes its selection, strong to pick-any** (HOME_CHANGE.tsv), because `NScript::CPersonalScript_EmptyScript::CLeader::Main` is an inline function of its class. FableWin.pdb and Ego_r.pdb give its lines in the header: jonathan_test_scripts.hpp 1375-1400. Alloc and the constructor stand on line 1370, Init on 1372.
- **This is also what makes the class tables right.** With Main outside the class, the deleting destructor of `CIsThingConscious` had 46 bytes, where Fable.exe has 45 (0x00CDDB10). With Main inline it has the home's bytes, with no device at the predicate.
- **The name changes** from the stand-in `?Main@CLeader@@QAEXXZ` to `?Main@CLeader@CPersonalScript_EmptyScript@NScript@@EAEXXZ` (both PDBs, one function, no overload). Fable.exe refers to it from the class table 0x012F6450 only; no row calls it.
- **Two scaffolding functions,** marked so in the file, both in an unnamed namespace, so that no other object sees them:
  - `UseScriptedThingHandle` has one local handle. The compiler expands a destructor completely if an earlier function of the file has used it. In Fable.exe's object other scripts did that before this Main. Without it Main has 511 bytes: `~handle`, expanded, calls `~CCountedPointer`.
  - `CreateLeader` constructs a leader, so that the compiler writes the class table and with it the inline Main. In Fable.exe `CLeader::Alloc` 0x00EF3E20 does that; it is a row of its own with a strong home, and a second copy of it here would clash.

**Inline-budget:** one place. `inline_depth(0)` at the end of the loop's block: Fable.exe calls `~CScriptGameResourceObjectScriptedThingBase` 0x007E74D0 and `~CScriptThing` 0x004AA840 there (0x00EF405C, 0x00EF4065). Without it both are expanded there and Main has 661 bytes. No forced function.

## 1. What changes, and why

At HEAD the row had its own models of the script thing and the handle, ended both by hand at every exit, and so emitted two class tables under made-up names (VT_GONE.tsv). Now it stands on the shared headers, and the compiler ends the objects.

| Class table | Fable.exe | At HEAD |
|---|---|---|
| `CScriptThing` | 0x01238C8C | `CScriptThingInline`, 1 of 79 slots |
| `CScriptGameResourceObjectBase` | 0x0126008C | `CScriptGameResourceObjectBaseDtor`, 1 of 2 slots |
| `CScriptGameResourceObjectScriptedThingBase` | 0x0127094C | 3 of 30 slots |
| `CIsThingConscious` | 0x012C2FE8 | equal |
| `CPredicateBase` | 0x012C2FF4 | equal |
| `CEntityScriptBase` | 0x012C3224 | not in the object |
| `CLeader` | 0x012F6450 | not in the object |

All seven are Fable.exe's now (vtgate2.py).

- **Copies equal to their homes, 11 of 11 that have one:** `~CScriptThing` 0x004AA840, its deleting destructor 0x004AB170, the constructors 0x006E7A60 and 0x007E72A0, `~CScriptGameResourceObjectScriptedThingBase` 0x007E74D0, and the deleting destructors 0x006E70A0, 0x007E7520, 0x00CDDB10, 0x00CDDB40, 0x00CDEBF0 and 0x00EF3EE0 (`CLeader`). The object writes no copy of Alloc or GetParentScript. Its copy of the constructor has no home: Fable.exe has it expanded in Alloc.
- **The PDB's structure is not followed in one point:** FableWin.pdb has a one-byte local `TRetVoid`, and every exit is `return _Fail_Val.Return();`. Trials with that local gave 524 bytes and a different frame; the row has plain `return;`.

**The owner's three tests.** Matches retail: 547 of 547 bytes, all copies with a home equal. Matches retail behaviour: the test runs the row's own function. Clean portable C++: shared classes, no asm, the one pragma stands in `#ifdef _MSC_VER`.

## 2. Evidence

- **Before the build, on the trial object:** own function equal; strong-definition check 0 clashes; clash check 0 pairs; class tables 7 of 7; call targets 12 functions compared, 0 new differences; local class models 0 new. Rows outside the kit that include the source: 0.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 1 of 1 missing none | names with another letter 0. The used copies are the same as above.
- **Test:** new; it runs the row's own function from the row's object: a handle that is valid at once or not, control after 0 to 3 frames, and the thread ending at each of its first 60 questions. Order of the calls, texts, things and counted blocks are checked. Tests outside the kit that take in the source: 0 (logs/testinc.log). No stand-in of the test is shadowed by the C library (altstage.py).
- **Control:** 48 single changes in the numbers and jumps of the function, one at a time: the test notices 45. The other three change a `push 1` for a bool argument of `MoveToThing` to 5, which means true as well.

## 3. Not checked

- The order of functions in a linked image. Where the original has its pragma or whether it has one: no source shows it.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- HOME_CHANGE.tsv: 0x00EF3F00, strong to pick-any (account A's list). Binding of the old name: replaced (row name above).
- Queue subject: `land: CLeader::Main is an inline function of its class, and its class tables are Fable.exe's (C_THINGCONSCIOUS_1)`
- Body: `The patrol leader of the empty script stands on the shared script classes. Main is written inline, as both PDBs have it, so the predicate's deleting destructor has the home's 45 bytes. The own function does not change a byte; the row becomes pick-any.`
