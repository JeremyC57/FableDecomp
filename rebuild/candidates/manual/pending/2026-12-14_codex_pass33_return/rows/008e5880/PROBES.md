# Step-based movement

The handoff held this row for a missing test. The first new standalone fixture found the two-step case when an impulse leaves speed unchanged. The helper recalculates the remaining count after each contact, so the second contact at 0.54 units leaves a limit of two. The fixture covers 18,432 combinations of speed, height, player type, shape, filter, normal, terrain, map bounds and response. It checks all interaction counters, reference release and the final coordinates, velocity and ground flag.

The original object also had an extra strong step-count definition and a 116-byte instead of 108-byte GetDef copy. Hiding the definition gave 1,222 primary bytes. Optimizing the header for size kept the wrong copy. The existing CDEFPOINTER_SETDYNAMICCAST_REREAD option gives the same reloads as the definition owner, preserving the caller. REBOUND.tsv includes all four helpers and the 1,210-byte primary. The step-count copy is inline. The first combined link exposed LNK2005 with its non-inline owner. The port now requests that owner through a private member reference, giving the same 128 bytes and five operands in both objects. Apply respell/008e52f0 and respell/009ad9e0 together. PDBs also confirm RespondToCollision at 006afe60 on both native calls.

Secondary integration compiled the landed fabs, GetMagnitude and GetDef owners, plus both ports. The loader populates a real table entry.

## Integrated fixture review

All ten formerly strong overlaps now use inline definitions. Member pointer checks keep protected signature and calling convention intact. The isolated build and two mixed orders pass 216,995 checks each. The linked selections for the absolute value, step count and definition lookup change with order and are identical after masking each relocation. The unused GetMagnitude copy passes the independent comparison and is discarded at link time.
