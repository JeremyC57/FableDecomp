NF503 tracker/ (git-free dry runs; NF502's anchor / chain patches and lists are landed in the working tree and were removed from here)
- ns503.py: the working tree's tools/decomp_pipeline/naming_status.py with git stubbed (NS_ROOT / NS_OVERLAY), made by mkns502.py after the
  coordinator's 2026-11-29 note (anchor + chain rules and the 2-line einit_thunks.tsv landed). run_trk.sh runs it.
- trackdry503.sh (thunk units: A base, B overlay with rows / SELF_SYMBOLS / TABLE_CHANGES / DATUM_WITNESSES / EINIT_THUNKS, Bn without the
  einit lines, Bp planted) -> compare/trkcmp_t12*.txt. trackdry502.sh (gen batches) -> compare/trkcmp_s1.txt.
- compare/trkcmp_t12_chain_plant.txt is the pre-note sidecar control (wrong-hash DATUM_WITNESSES line keeps 0x01228BB0 and 0x0121A3A0 open).
- s_unit_check: NO patch needed. The working tree's coordinator/s_unit_check.py already accepts static `_$E<n>` leaves (defs() takes scl 3);
  the planted control (thin Leaf `_$E9`) FAILs: batches/t1/evidence/su_t1_plant.out, batches/t2/evidence/su_t2_plant.out (tools/sunit503.sh).
