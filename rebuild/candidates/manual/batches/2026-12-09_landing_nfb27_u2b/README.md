# Landing nfb27_u2b (2026-12-09, account A, agent NFB27)

The 2D-voice leftovers of SalSw unit U2, 5 rows, stacked on nfb27_u2a: 0x00C3F6B0 0x00C3F630 0x00C5CDC0 0x00C5C800 0x00C5C880.

- 0x00C3F6B0 -> `??_ECSalSw2DVoice@@UAEPAXI@Z`; 0x00C3F630 -> `??1CSalSw2DVoice@@UAE@XZ` (thin row; the implicit destructor, closing R-NFB26-2
  for this address); 0x00C5CDC0 -> `?MixReverbInput@CSalSw2DVoice` (SDK COMDAT of the same 18 instructions); 0x00C5C800 / 0x00C5C880 ->
  `?ProcessReverbMixMono` / `?ProcessReverbMixMultichannel@CSalSw2DVoice` (basis slot-position: call position in an SDK-equal caller, bodies differ).
- Header: engine/CSalSw2DVoice.h, two add-only opt-ins (IMPLICIT_DTOR, REVERBMIX); PPID.txt. Table: 3 deletes, 2 adds. Catalog: /EHsc on 0x00C3F630.

Left open: slot 26 of the 2D table (0x00C5CA00, SDK-equal `?MixChannel@CSalSw2DVoice`) is not a landed row and not in UNMATCHED_ROWS.
0x00C5C800 / 0x00C5C880 keep stand-in callee spellings (one target, 0x00C6AD10, is B's unmatched row). u2a's rows 0x00C3F760 / 0x00C3F970 do
not define the new IMPLICIT_DTOR opt-in (bytes do not depend on it; consistency debt).
