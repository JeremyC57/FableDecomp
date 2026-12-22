# Class-table check (gate step 6): two changes, for account A to test and merge

The owner approved both in session B: "Prepare both changes" (2026-12-22, 18:26:09 UTC). It answers this question: "May I prepare the two changes to the class-table check, for A to test and merge?" The changes as described to the owner in the messages before it:

1. Better results may pass: an old fault may only disappear if the table is now right, or if we name the function that provides the correct one. Anything new still stops the kit.
2. The check compares tables it cannot read today, meaning those without a class name and those of classes with several base classes.

A's conditions of the same day are built in. Nothing of the gate changes until A has merged this.

| File | Goes to |
|---|---|
| `class_tables.patch` | `git apply`: `coordinator/vtgate2.py`, step 6 of `coordinator/kit/land_check.sh` |
| `files/vtbetter.py`, `files/vtgate2_test.py` | `coordinator/` |

## 1. A landed row passes when its result only got better (`vtbetter.py`)

Before, a landed row passed when its verdict was OK or line for line HEAD's. Now step 6 also compares table by table:

- **Wrong at HEAD, OK now:** passes.
- **Wrong now:** its lines must be HEAD's lines of the same table, word for word. A table that is only less wrong stops.
- **Not emitted any more, right or wrong:** stops, unless `VT_GONE.tsv` in the kit (`address  head_table  emitter  emitter_table`) names the row that emits it. The gate runs vtgate2 on that row's object, and the table must be OK there, at the retail address HEAD compared or bound. If HEAD neither compared nor bound the name, the pairing is printed for the reviewer.
- **New table:** passes only when OK.
- The number of tables compared at HEAD and now is printed. Output without a verdict, or with a verdict that does not follow from its tables, is an error.

## 2. Tables the type information does not give are read (`vtgate2.py`)

These are the classes without a type descriptor and the `??_7X@@6B<Base>@@@` tables of classes with several bases. Every slot is compared. What is asked of the address:

- One target in `reloc_bindings.tsv`, and HEAD already binds that address to a class table. A binding the kit adds or moves is printed with HEAD's names (`BINDING_BY_KIT`).
- An instruction in .text stores the address (GEN5's `table_stores`).
- A type descriptor in front of the table must name the class, and the `<Base>` part must stand at the locator's offset. This replaces conditions 1 and 2 of the 2026-12-18 ruling on several bases.
- No other table starts inside the emitted slots. The end is the next stored table, else the old rule.
- A deleting destructor's slot is compared by name when the slot has one. Its masked bytes are equal in every class, so they do not show a wrong class.

A table with a type descriptor and one base is read exactly as before.

## Tests

`W=<checkout> FABLE_EXE=<Fable.exe> python3 -B vtgate2_test.py`: 37 cases, 0 failed, under a minute. It makes its own small objects. A's four are among them: a wrong slot in a table without a descriptor, a removed table, a new wrong line beside a removed one, a wrong binding (six forms).

Also done:
- `vtgate2.py --selftest` passes.
- Old against new on 92 objects of our lanes: the 114 tables the old tool could read give the same lines. Of the 85 it could not, 18 are OK, 57 are BAD and 10 still have no binding.
- Step 6, cut out of the patched `land_check.sh`, on 29 real pairs: 22 pass, and 7 DirectShow rows stop. Their tables hold empty or stand-in slots that "check by hand" had hidden.

- Step 6 with a table that left the object (0x004317D0, two tables): stops without `VT_GONE.tsv`; passes with it, after the gate compiled the two named landed rows and read their tables.
- A whole gate run with the patched script, on B_DELDTOR_1: `KIT_B_DELDTOR_1_GATES_PASS`, 212 s, step 6 takes 9 s for nine rows. All nine were plain OK, so that run did not use the new comparison.

## What to expect

- "Unhandled" and "not found" lines change. A landed row whose tables did not change still passes, since HEAD's object is read by the same tool.
- A kit whose `VT_ACCEPT.tsv` records such a line in `logs/vt_<address>.expected` passes without the record if the table is OK now. Otherwise it stops and shows the slots.
- `session_kit/vtnortti.py` and `vtmi.py` are no longer needed for these two cases.
- Many slots of these tables have stand-in names. The cure is to name the row.

# Second patch, proposed: `vendor_names.patch` (not part of what the owner approved; A decides)

The first patch is on FullDecomp (8d2fcbe635). This one changes three lines of `vtgate2.py`. The landed row of a vendor library function has no `// Leaf:` line; its name stands in the `// Vendor-library:` proof line, which `lib_verify.py` proves. vtgate2 reads only the first, so a right name in such a slot was BAD. 53 landed rows have a decorated name there; 30 of them stand in the DirectShow tables.

No slot is exempted: a slot without a known name gets one, and another name stays BAD. The test has two new cases, one a deliberate mistake (39 cases, 0 failed). On 45 objects one table's verdict changes: `??_7CDynamicOutputPin@@6B@` in our draft of 0x00CAB750 goes from BAD to OK, since two of its slots are vendor rows with the right names. All other verdicts stay the same.
