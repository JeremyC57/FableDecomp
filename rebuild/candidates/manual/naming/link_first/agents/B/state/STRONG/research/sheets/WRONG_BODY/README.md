# WRONG_BODY: calls whose name leads to another function than the exe calls

Read at 06fe9ae974 on 2026-12-23. Names, addresses and sizes only.

**What it says.** A landed row can call a function by a name N while the exe calls the function at X, and X carries another self name. If an
object defines N with other code, a plain link gives the caller that code. `reloc_bindings.tsv` cannot show this. The sheet lists 184 pairs (N, X)
where the copy behaves differently (class A), with 320 caller uses. Most are short stand-in bodies in the caller's own row.

**In the played build this did no harm where it could be tested.** `gen_cut.py` binds every relocation in proven code by the address in the exe
(`moves()`, `other()`), whatever name the caller uses. `gen_alias.py --defined` makes a name without a home row an alias if its readable uses mean one row.
- Class A uses tested with `uses.places` and `gen_cut.moves`: 170 of 320. 167 go to the row at X, 3 keep an own copy that has the exe's bytes, 0 are wrong.
  The other 150 are not tested: their caller objects were not compiled here.
- Calls followed inside 4,613 objects from the row's own function: no name of `PRIVATE_COPIES.tsv` reached. The same walk without the binding
  reached 15 in a third of the objects. Only 892 of the 19,660 objects known to hold a private copy are in this sample.
- The self table for both tests came from the census, not from the build's `self.tsv`.

So class A matters for a link without `gen_cut.py`, and for new or modded code that calls such a name.

**Start-up code.** Nine objects have initialisers that no address proves: 00413200, 00839940, 0098de70, 009f49b0, 009f4a00, 01228930, 01229260, 0122a200,
0122a5e0. None reaches a private copy. `gen_vars.py` cuts all ten of their start-up pointers (checked with its own `startup()` and `pointers()`), so this is no
gap. One is wrong in a plain link: the two exit functions of 00839940 (`hit_pos`, `hit_dir`) release the primitive twice; the exe does it once (01229fc0, 0122a010).

## Files

| File | Content |
|---|---|
| `WRONG_BODY.tsv` | one line per caller, name and address, 881 lines: class A, class B, and what was not read or not compared |
| `CLASS_A.tsv` | one line per class A pair: definer (pick-any or strong), callers, difference, cure, kits and claims that hold a row |
| `CURE_GROUPS.tsv` | the 13 cure groups; rows of one group share a header or a template |

- **kind**: a = N has no home row; b = N is in `PRIVATE_COPIES.tsv`; c = N has a home row. Sorted by kind, then class, then reachable.
- **class A**: other behaviour. "Placeholder": the copy calls a helper that no object defines, so the link reports that helper too.
- **class B**: same behaviour as far as read or run; other flags, an inlined callee, or a harmless difference. "Undefined callee": as B, but a helper has no definer.
- **reachable**: from the entry point by calls, jumps and stored addresses. "unknown": only data that nothing reached refers to leads there.
- **gen_cut.py does**: the test above, per caller. **Known group** (group 13, and 009e6fa0): 36 callers, in B_CALLTARGETS_1 and B_FASTCOMPARE_1.

## Method

Relocations of the graded functions from the census cache, symbols from the object cache and 4,613 single objects. The first definer in catalog order was
compared with the exe at X, bytes and relocations. Differing pairs were run on synthetic inputs, and read by hand unless the runs agreed.

## Not covered

- 23 pairs differ in bytes and were not read; 43 pairs were not compared (no copy of the first definer here). Both are marked.
- 150 class A uses are not tested against `gen_cut.py`. Class tables were not checked.
- Only relocations of graded functions count as uses, not those inside copies. 1,165 rows have only an older census entry, 406 a symbol entry not proven current,
  2,075 were left out because their text cannot define such a name.
- Later definers of a name were not compared. Names that no object defines are unresolved, not wrong, and not listed.
- A run on synthetic inputs is a screen, not a proof. The cures are proposals: nothing was built, and a caller may need the visible body to match.

## How to check it

After `gen_cut.py`, look up each class A line of `WRONG_BODY.tsv` (object of `caller`, `name_bound`, `retail_address`) in `moved.tsv`. It is settled if
it is there with a target, if the name is in the alias table with the row at `retail_address`, or if the object's own copy has the exe's bytes. A
line with none of these is a real fault.

STATUS: usable as it stands; 23 pairs not read, 43 not compared, 150 class A uses not tested.
