# CXD_C8_Faders_1

Base: 33a79fbcc30d985965e5d5d2a1d4fc122e97ebdd

Eleven descriptive decisions. Pending check passed against 108 ledger lines. Reservation check passed for the kit and for all 18 affected addresses. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings. Decisions only, no staged sources, header claims, builds or measured moves.

## Evidence

The CEngine slots +128 through +140 in libpk/CSoundEventManager.h identify the three timing setters and SetReverbParameters. Their retail implementations at 00c11710, 00c11780, 00c117f0 and 00c11860 all pass the same embedded CFader at +7d8h. libpk/CFader.h identifies its layout and the owning constructor at 00c11d00. The threshold at +40h is set by SetReverbTailWaitTimeMS. Its only role in 00c25de0 is comparison with elapsed silence. Update accumulates that time on zero output and clears it on nonzero output. This is the evidence for correcting SetMaxRate.

The setter at 00c11860 copies 21 words, marks the change pending and starts the fade-out. Update at 00c12880 calls 00c12040. The latter uses the same 84-byte block and the +7bch CAudioResources pointer. The empty 00c1c210 also receives the static block at 012b3238 via Init. The const reference is inferred from the manager interface and the read-only default block. The empty body alone cannot establish that type. DECISIONS.tsv records the source and observations for each name.

## Port dependencies

- The private methods need declarations in libpk/CFader.h, libpk/CSoundEventManager.h and libpk/CAudioResources.h. Preserve Init at 00c1c700, update the constructor at 00c26010 and account for its same-TU fader definitions. Preserve the already landed P5C_RD_1 floating literal at 00c25ea0.
- Coordinate the 00c12000 binder to 00c13700 with the PKCFrallocStatic group and the 00c27540 jump with the physical player group. The jump reaches 00c271e0, which reads and discards the manager fader output. Neither callee is claimed here.

## Additional address references

- 00c1c220  `?Init@CAudioResources@@QAEXXZ`  
  one-source:libpk/CAudioResources.h. The constructor at 00c1c700 binds Init and the shared declaration identifies this address. Passes 012b3238 to the same method that gets the pending reverb parameters from 00c12040.
- 00c25e00  `?FadeIn@CFader@@QAEXXZ`  
  one-source:00c12040 and 00c25f40. Sets state 1 unless already fading in or fully up. Update raises the level in state 1. The manager calls this immediately after clearing the pending change.
- 00c25e20  `?SetFadeInTime@CFader@@QAEXM@Z`  
  one-source:00c26010 and 00c11780. Existing self and constructor agree. SetReverbFadeUpTimeMS supplies the float time that determines the +44h fade-in step.
- 00c25e50  `?SetFadeOutTime@CFader@@QAEXM@Z`  
  one-source:00c26010 and 00c117f0. Existing self and constructor agree. SetReverbFadeDownTimeMS supplies the float time that determines the +48h fade-out step.
- 00c25e80  `?SetTailWaitTime@CFader@@QAEXM@Z`  
  one-source:00c11710 and 00c25de0. SetReverbTailWaitTimeMS passes its float directly to this +40h store. The time threshold is compared against accumulated silence at +3ch. This corrects SetMaxRate in both self and constructor.
- 00c25f40  `?Update@CFader@@QAEXXZ`  
  one-source:libpk/CFader.h and 00c12040. Established self. Advances the ramp by the time step, tracks silent time and steps the level in states 0 and 1 of the embedded fader.
