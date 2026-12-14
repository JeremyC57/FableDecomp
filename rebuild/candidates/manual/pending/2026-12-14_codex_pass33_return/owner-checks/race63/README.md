# Prison Race and related script evidence

## Debug evidence

PROCEDURES.tsv locates each of five procedures by its procedure and public records in both debug databases. LINES.tsv contains the line number, statement flag and program offset from each corresponding line table. SCOPES.tsv records typed frame locals and lexical blocks. The two databases agree independently on every line interval, block and local in these five functions. The local count includes this. The Fan Marker stream also has two static records and a label outside the local count. INLINE.tsv records the FableWin inline flags for the five procedures and the Prison Race starting guard family.

The guard has two sibling blocks under Main. The first owns seh_hero, the movie, pause and map. The later one owns attack_timer and contains the movement block with local_movetype, local_range and local_position. The declaration and factory route follows the in-class rule in the December packet. The script, its constructor, factory, GetParentScript and Init have fInlSpec set. The standalone body is still held.

## Reproduction and limits

RACE_CONTROLS.tsv compares the original retained source with the diagnostic in-class controls. A plus means the emitted function had the expected length and every non-relocation byte agreed. A dash means absent. The byte difference column compares raw compiler sections including unrelocated addends with the earlier matching primary. RACE_REF_COMPARE.tsv pairs the ordered references from two close experiments with the original. It includes disagreements in position.

The retained 2,044-byte primary has the wrong 25/46 movie pair. Removing the counted-pointer specialization alone gives the correct 66/87 pair and a 2,012-byte primary. Reconstructing Main and the real Alloc under the shared model produces an exact 145-byte factory. With /Og- /d2vol9 and global optimization re-enabled, separating early exits and the movie lifetime yields the two required calls to the counted-pointer cleanup. In q120 the movie deleting body is 87 bytes and there is no competing complete movie copy. The actor copies are 66/87. All 103 references have the correct names, but the primary is 16 bytes too long.

The b130 control reuses the timer index across SetTimer and GetTimer. The size returns to 2,044 and all 103 reference names agree, but seven reference offsets and 248 raw bytes still differ. The first difference is at +ED, with the zero register allocated differently. The compiler also orders the two stored fields of the counted assignment differently and uses a different register schedule for the first timer access. The extra index local is absent in the debug scopes. Neither diagnostic is selected. No exemption from the copy check is being used.
