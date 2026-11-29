# NF487 lessons (2026-11-29)

- **Read the generator's own parse of a stand-in before trusting a residue family.** NF485's 25 lines of "free stand-in for a member with
  arguments" were mostly one regex bug: the `@x@N` clang type `R (P) __attribute__((fastcall))` lost its attribute into the last parameter.
  One `GENDBG` print of ps / pp found it. The fix released 7 lines, and objgate passed all 7.
- **An objarg call to a virtual PDB member must be qualified (`Q::M`).** The MEMBER path did that, but the objarg path did not, and objgate
  DIFFERed (008b6530: a virtual call instead of the direct one). Check each shape's call text against the stand-in's direct call.
- **The r449d strict check is the gate that bites for the new shapes.** 10 of 14 d3 rows flipped PASS -> HEADER_POLICY: bodiless
  CTCCreatureModeManager (nested CModeBase) and CTCAIScratchpad, both header classes. objgate was ALL_EQ for all 14, so the bytes were never
  the problem. A shape whose PDB class has an engine header gains nothing on a row that is strict PASS at HEAD. Screen for this before
  generating: the class has a header, and the row is PASS at HEAD.
- **Run name_gate even when objgate and strict pass.** 0089b330 was HEADER_POLICY at HEAD (no strict flip) but name_gate went 5 -> 6
  (SHARED_HEADER_AVAILABLE for CTCHeroAttachableAppearanceModifiers).
- **Check whether a test links the row before writing q2 stubs.** Most landed tests are standalone copies: the old identifier in them is
  harmless. mkb481's testhits flags every mention. Only a test that declares the row's self without defining it (0041735a "NF415: linked")
  needs the stub renamed, with parameters in PDB order.
- **A census of made-up method names on header-modelled classes explodes.** For the 9 stale CInputProcess lines, `dtor` / `destroy` /
  `Destroy` give 1,334 to 4,597 candidates, because shared headers name every scope token. Run `ref_scan --dry` first; never launch it blind.
- **Export S in every call, including ones that only run pre481.sh.** A precheck launched without S wrote no log and failed silently.
