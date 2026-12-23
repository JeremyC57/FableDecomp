# WRONG_BODY: calls whose name leads to another function than the exe calls

Read at 06fe9ae974 on 2026-12-23. Names, addresses and sizes only.

**What it says.** A landed row can call a function by a name N while the exe calls the function at X, and X carries another self name. If an
object defines N with other code, a plain link gives the caller that code. `reloc_bindings.tsv` cannot show this. The sheet lists 182 pairs (N, X)
where the copy behaves differently (class A), with 318 caller uses. Most are short stand-in bodies in the caller's own row.

**In the played build this did no harm where it could be tested.** `gen_cut.py` binds every relocation in proven code by the address in the exe
(`moves()`, `other()`), whatever name the caller uses. `gen_alias.py --defined` makes a name without a home row an alias if its readable uses mean one row.
- Class A uses tested with `uses.places` and `gen_cut.moves`: 170 of 318. 167 go to the row at X, 3 keep an own copy that has the exe's bytes, 0 are wrong.
  The other 148 are not tested: their caller objects were not compiled here.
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
| `WRONG_BODY.tsv` | one line per caller, name and address, 868 lines: class A, class B, and two left to open kits |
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

## The ten private names used by a graded function

| Name | Caller -> address | In the sheet | Caller's own copy | Right name |
|---|---|---|---|---|
| `_Rb_tree_base<pair<EDamageAttribute const,float>>` constructor | 00451a9c -> 004512b6 | no | same bytes | as bound |
| `~_List_base<CIEngine*>` | 00437040 -> 00436900 | no | none | as bound |
| `~set<EEvent>` | 0052e2f0 -> 0052e1e0 | no | same bytes | as bound |
| `~CAnimationEntry` | 00451c83 -> 00450bba | class B | none; first definer 006a08b0 behaves the same | as bound; the self `CIVPointerRecord` is a stand-in |
| `pair<ulong,CAnimationEntry>` deleting destructor | 00454404 -> 00451c83 | no | same bytes | as bound |
| `CPersistTraits<long>::TransferBinaryIn` | 00463732 -> 0040fe60 | class A | differs: gives the stream position, reads nothing | as bound |
| the same | 006c9e40 -> 0040fe60 | class A by the first definer | same behaviour; both copies are strong, so a plain link has it twice | as bound |
| the same | 00619620 -> 006148a0 | class A | none | wrong type: `CPersistTraits<CHeroLogBookEntry::ECategory>` |
| `CExpressionSet::TransferBinaryOut` | 00675e20 -> 0086f590 | no | none | as bound |
| `_Rb_tree<void*,...>::_M_erase` | 004da40e, 004dbb91 -> 004da40e | no | same bytes | as bound |
| `vector<CThing*>::_M_insert_overflow` | 0080eb40, 0080ebe0 -> 00436ac0 | class B | same behaviour | as bound |
| the same | 0048d5c0 -> 0048d0d0 | class B | same behaviour | wrong type: `vector<CThingHolySite*>` (cured in b7/kc2) |
| `vector<CBodyPartMesh>::_M_insert_overflow` | 0086e880 -> 0086e3b0 | class A | differs: placeholder, never grows | as bound; the self `Vector_0086e3b0` is a stand-in |

- 00619620: `vector<long>` reads through 00466aa7 and 0040fe60; 006148a0 is a second function with the same bytes and this one caller. The function above it,
  00619890, is `TransferVector<ECategory>`, and its writer 00614750 is the ECategory one. The self of 00619620 (`<long>`) has the same fault.
- 0048d5c0: it tests a byte at +d4 of each thing; `CThing` has a8 bytes, `CThingHolySite` f0. Its caller 00488b20 looks for the start holy site.

## Not covered

- 2 pairs stand in open kits and are not judged here: 005bb5ae (b6/k53) and 00a6fb40 (B_FASTCOMPARE_1).
- 148 class A uses are not tested against `gen_cut.py`. Class tables were not checked.
- Unwind funclets (0121xxxx): the census takes the first funclet with equal bytes, so it can name the wrong one. All 67 in the sheet were checked against the
  object of their parent; 12 names were wrong and are corrected. Funclets outside the sheet were not checked.
- Only relocations of graded functions count as uses, not those inside copies. 1,165 rows have only an older census entry (the 45 of them in this
  sheet were compiled again: 12 lines now bind another name, 1 name has no definer left, all 13 are gone), 406 a symbol entry not proven current,
  2,075 were left out because their text cannot define such a name.
- Later definers of a name were not compared. Names that no object defines are unresolved, not wrong, and not listed.
- A run on synthetic inputs is a screen, not a proof. The cures are proposals: nothing was built, and a caller may need the visible body to match.

## How to check it

After `gen_cut.py`, look up each class A line of `WRONG_BODY.tsv` (object of `caller`, `name_bound`, `retail_address`) in `moved.tsv`. It is settled if
it is there with a target, if the name is in the alias table with the row at `retail_address`, or if the object's own copy has the exe's bytes. A
line with none of these is a real fault.

STATUS: usable as it stands; every pair is read except 2 left to open kits; 148 class A uses not tested.
