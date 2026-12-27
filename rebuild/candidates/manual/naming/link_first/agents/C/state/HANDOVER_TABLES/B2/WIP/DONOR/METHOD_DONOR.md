# When a function is equal except for which destructors are expanded: read the donor, then the compiler's estimate

Worked out on 0x00EFEB60 (`CBalvMarker::Main`, 1,074 bytes, then 856, then equal at 751), 2026-12-27. The rule itself is older work of this repository (GOTCHAS.md, notes of the c2 traces); this file says how to use it.

## 1. Read the donor first

FableWin.exe is a debug build of the same source: it has every call that the release build expands. FableWin.pdb has the locals and their blocks.

- `pdbfun.py FableWin.pdb MODULE NAME`: locals with their real names, blocks, length.
- `dbgdis.py "=MANGLED" LENGTH`: the function with the names of what it calls.
- `screen.py ROW...`: the loops that begin with a constant test, next to what our text has. It finds the pattern "clear a register with itself, je over the next jump, jmp".

What to look for:

| In FableWin.exe | In the source |
|---|---|
| a constant test in front of a loop | `if (false) { } else for (...)`, the old Visual C++ macro for the scope of loop variables |
| a call of `TRetVoid::Return` before each way out | `TRetVoid _Fail_Val;` and `return _Fail_Val.Return();` |
| a jump over the third part of the loop at the start | `for (;; Game->NewScriptFrame())`, not a call at the end of a `while` |
| the same test once more behind an endless loop | it stands in the source, though it can never run |

Use the macro form only where the donor shows it. A loop without the test stays a plain loop.

## 2. The rule

VC7.1 (13.10.3077, plain `/O2`) decides each call by itself:

- cost = size of the callee's own compiled body in bytes, less a few bytes saved at the call. The 66-byte destructors `~CScriptThing` and `~CScriptGameResourceObjectScriptedThingBase` cost 60.
- f = how often the compiler thinks the block runs. The function starts at 1; each branch halves it; a loop raises it.
- score = cost * (1/f + 6) / 7 for f of 1 or less. The call is expanded when the score is below 74.

| f | score at cost 60 | |
|---|---|---|
| 1 | 60 | expanded |
| 0.625 | 65 | expanded |
| 0.5 | 68 | expanded |
| 0.38 | 74 | limit |
| 0.3125 | 78 | called |
| 0.25 | 85 | called |
| 0.156 | 106 | called |

A callee of cost 74 or more is called even at f = 1: `~CIsThingAlive` and `~CIsThingConscious` with `~CScriptThing` expanded in them (84 bytes, cost 78).

There is no budget here that is used up from exit to exit. Later exits are called because every wait before them halves f again.

**The macro counts as a branch.** `if (false) { } else` leaves no code, but halves f for everything behind it. In 0x00EFEB60:

| Way out | plain `for` | with the macro | Fable.exe |
|---|---|---|---|
| in the first wait | f 1.25, expanded | 0.625, expanded | expanded |
| behind the first wait | 0.625, expanded (wrong) | 0.3125, called | called |
| all later ones | 0.3125 and less, called | called | called |

The column "with the macro" is half of the traced figures of the plain form and agrees with the compiled result; the traced run was the plain form. For 0x00EF3F00 the form with the macro was traced itself: 0.625 (65, expanded) and 0.3125 (78, called).

## 3. What was measured and changes nothing

- `TRetVoid::Return()` at each return: 856 bytes with and without.
- The checks inside the counted pointer, empty or as dead assertion code: 856. Only bytes of the compiled body count.
- `ReleaseData()` as a function of its own under the destructor: 856.
- `do { ... } while (0)` round a return: no change with the `for` form; with the `while` form it did change the result (967 for 1,074).
- The order in which two inline destructors are defined (0x00EF3F00): no change.

## 4. How to trace

`run.sh KITDIR ROW FUNCTION_PART` compiles one file with a private copy of the compiler under gdb and prints a line for each decision: `r` (1 expanded), `sz`, `c1` (cost), `f`, `sc` (score). It changes nothing in the toolchain. About one to three minutes for a file. The paths at the top of the scripts are those of one lane and must be set.

Then: find the last site that must be expanded and the first that must be called; f has to lie on the two sides of the limit. The factor that is missing (2, 4, 5 ...) says what the text lacks: a branch, or another kind of loop.

## 5. What the rule does not explain

A member of `CScriptThing` that is **nested** in another expanded member is called in Fable.exe where the rule expands it:

| Row | Expanded in Fable.exe | Nested in it, called in Fable.exe | Score by the rule |
|---|---|---|---|
| 0x00EF3F00 | `~CIsThingConscious` | `~CScriptThing` | the outer one itself has 78 and is called |
| 0x00EF87D0 | constructor of `CSpawnedFunc1` | copy constructor and destructor of `CScriptThing` | 60 for the destructor, expanded |
| 0x00D2A180 | `~CScriptGameResourceObjectMovieBase` | the destructor of its counted pointer (0x006E7AB0) | the outer one has f = 0.0078, score 1,148, and is called |

The cause is not known. The movie rows belong here: a loop head does not help them.

**The class records do not explain it** (flags of the members in FableWin.pdb and Ego_r.pdb, the same in both):

| Member | PDB | Our headers | Measured |
|---|---|---|---|
| `~CIsThingConscious` | written by hand, virtual | by hand (`inline ... { }` in the row) | no difference |
| `~CScriptThing` | written by hand, virtual | by hand (`inline ... { }` in the row) | no difference |
| destructor of `CCountedPointer<T>` | written by hand | by hand | no difference |
| `~CScriptGameResourceObjectMovieBase` | compiler-generated | compiler-generated | no difference |
| copy constructor and `operator=` of `CScriptThing` | compiler-generated | declared by hand, implicit behind two switches | 0x00EF3F00 with both implicit: 560 bytes for 547 (544 before); the copy in the filter is expanded, Fable.exe calls it |
| constructor of `CScriptGameResourceObjectMovieBase` | compiler-generated | forced inline in the movie drafts | 0x00DF4BE0 with it implicit: 515 bytes for 531, the same as forced; `~Movie` keeps its call (score 120) |
| destructor of `CSpawnedFunc1` | compiler-generated | not compared | - |

What fits all three cases, as a description and not as a cause: the outer member is expanded as if its own body were small, with the nested member already a call. `~CIsThingConscious` has 25 bytes when the body of `~CScriptThing` is not in sight of the file, and then VC7.1 expands it as Fable.exe does; but the same function of Fable.exe expands `~CScriptThing` elsewhere, for which the body must be in sight.

## 6. After a match

Count the wrong used copies of the object, all of them and how many are new (uc_count.py). An own function that is equal says nothing about the copies: 0x00EFEB60 keeps a wrong `??_GCIsThingAlive`, as at HEAD.

`@SCRATCH@` in the scripts stands for the work folder of the machine that made them; set it before use.
