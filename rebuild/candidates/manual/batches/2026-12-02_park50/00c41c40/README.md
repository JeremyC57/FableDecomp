# GameCODA spatial source parameters

Both GameCODA 2.10 libraries define SetPosition, SetVelocity, SetConeDirection and SetParams in Coda3DSource.obj. Each vector setter matches 96 retail bytes and SetParams matches 498. The three setter entries include that single physical source file. Each remains independently gradeable. The native link uses one object for the four entries under the branch's Option S ruling.

The previous 13-object group emitted three duplicate definitions. The equivalent reconstructed 10-object group emitted zero. The fixture for SetParams covers all 8,192 combinations of the 13 changed properties against the complete 476-byte retail object. Separate setter fixtures check 256 scenarios each. SDK_SCALARS.tsv records byte comparisons for the ten inline scalar setters, with 31 or 42 exact bytes apiece.

The public C wrapper at 00C33FD0 uses CHANDLE and a const CVECTOR pointer. The existing playback caller at 00C27550 now shares that declaration. Its separately linked fixture checks the lock and engine-to-sound axis conversion. The caller's descriptive receiver spelling is the branch's existing spelling.
