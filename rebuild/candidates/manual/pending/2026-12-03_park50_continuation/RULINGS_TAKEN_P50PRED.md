# Rulings taken by P50PRED (closest written precedent applied; coordinator to confirm or reverse at landing)

## RT-P50PRED-1: ??_GCIsThingAlive 46 v 45 in 0x00DA71E0's object is R-LINKORDER-1 debt, not a hold
Precedent: R-LINKORDER-1 (2026-12-01, 0x009F4590's 58-byte ??_GCSurface v 36). The four conditions:
1. compiler-generated (`??_G`);
2. retail's own bytes prove the cause: retail GuardChatter stores the CIsThingAlive vtable 0x012C32F0 (+0x0C), so its TU emitted the
   vtable and this scalar; the linker kept another TU's copy (0x00CDF160);
3. the EQ copy is landed (0x00CDF160, pick-any) and the definer link adds 0 duplicates (unit set: 0);
4. no single-TU form gives both: account B's measured profiles (research/00da71e0/physical-fixture/COMPILER_PROFILES.tsv, README) get
   the 45-byte scalar only with a 25-byte ~CIsThingAlive (NEQ at table address 0x00E241B0, NF532-4) and a 30-byte ??_GCScriptThing.
land_check reads it NOADDR (n, n) and only notes it; DEBT.tsv books it with --addrs evidence.

## RT-P50PRED-2: the owner port of 0x00E241B0 is required, not optional
R-WFM2-DUP / R-M2P2-1 ("cleared by porting the owner in the SAME unit"). By symbol the new row adds no LNK2005 (0x00D6A360 already
pairs with the owner), but it adds a second pair instance; the owner port removes both (unit definer link 0 duplicates). The port follows
the SFX 0x00884B60 precedent (qualified-call harness, Fidelity: scaffolding line).

## RT-P50PRED-3: 0x00EB5750 lands under the 2026-11-24 decision with pre-existing owner pairs booked as debt
- The leaf-referenced NEQ ~CScriptGameResourceObjectMovieBase (25 v 66) is the first-use case of the 2026-11-24 decision itself
  (0x00ED8680, same copy); all four conditions are shown in NEWEB/GATES.md.
- The new object also emits pick-any ??0CScriptGameResourceObjectMovieBase / ??1CWideScreenMagicPauseEntities beside NoDuplicates owners
  0x006E7B60 / 0x00CBE0B3, exactly as landed 0x00D62480 and 0x00ED8680 do (identical copies; definer link set 0 already has both
  symbols duplicated, added 0). Precedent: RN-W2B-2 (an identical-bytes LNK2005 against an owner lands with a DEBT line and a follow-up
  queuing the owner's pick-any port). F-P50PRED-4 queues the two owner ports (a ctor owner needs an emission form other than the
  qualified-destructor harness).

## RT-P50PRED-4: R-P50HELD-2 applied to 0x00D05A60 / 0x00D06130 (??_GCScriptGameResourceObjectScriptedThingBase, R-LINKORDER-1 debt)
The coordinator approved the booking if the 30-byte copy reads NOADDR n/n, equals a landed object's copy, and all four conditions are
shown. It reads NOADDR n/n (owner 0x007E7520 is tabled under a stand-in), and it is disassembly- and relocation-identical to landed
0x00EA2720's copy. The four conditions are in UNITS/assassins/README.md:
1. compiler-generated ??_G;
2. retail Main stores vtable 0x0127094C and calls the out-of-line dtor 0x007E74D0, while retail's vtable slot is the 87-byte 0x007E7520;
3. the 87-byte EQ copy is landed in 0x00E50FD0 (Any), and the unit definer link has 0 duplicates;
4. there is no single-TU form (probe and account B's measured profiles).
Also: account B's widened GATE2 `#ifdef` is rewritten as an added block, so the header diff is add-only (cl /EP identical).
