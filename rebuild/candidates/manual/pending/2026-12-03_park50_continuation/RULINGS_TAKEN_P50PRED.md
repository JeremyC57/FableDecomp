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
