# Sound position update exception cleanup

The VC 13.10.3077 fixture was compiled with /EHsc and linked to the exact 445-byte retail parent reconstruction. It passed the 8,064 normal cases and 168 controlled exceptions under Wine. The standalone link failed to resolve just the production UpdateSourcePositions method.

The exceptions cover 42 listener configurations at each of four sites. A matrix inversion failure occurs before acquiring the lock. Pool lookup and the source-position driver call fail while the lock is held and each releases it exactly once through the generated cleanup. A commit failure occurs after normal scope exit, with the lock already released. Each catch checks the original exception value, lock depth, acquisition and release counts, and whether commit was reached.

The two generated code ranges at 01212472 match all 21 bytes. The parent and the cleanup remain parked pending the mirrored-transform and receiver identities documented under 00C1C460.
