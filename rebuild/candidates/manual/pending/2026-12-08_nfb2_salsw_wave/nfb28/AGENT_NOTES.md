# NFB28 notes (2026-12-09, naming lane, account A; base wt_BEH69 = main e7eb469b38)

Runs (all closed, all handed back by message; each has README.md, tables, evidence/). 16 rows.
Landing order: **oal23, then oal2d_gb** (stacks on oal23's CSalOpenAL2DVoice.h opt-in); **mix3d** and **oalv_gpc** are independent.
- **oal23** (11 rows): the OpenAL 2D / 3D voice class cut. Factories 0x00C56860 / 0x00C56CD0 -> ?Create3DVoice / ?Create2DVoice@CSalOpenAL
  (T3 rename2 pulled), funclets, and as thin rows of the two factory TUs: ??0 (0x00C564C0 / 0x00C56810), ??_G (0x00C568C0 / 0x00C56830),
  implicit ??1 (0x00C568E0 / 0x00C56850), ?Is3D@CSalOpenAL3DVoice (0x00C564E0). Headers CSalOpenAL.h, CSalOpenAL2DVoice.h, CSalOpenAL3DVoice.h.
- **oal2d_gb** (2 rows): 0x00C73340 -> ?GetBufferID@CSalOpenAL2DVoice, 0x00C732F0 -> ?GetStereoID@CSalOpenALBuffer (thin). Headers CSalBuffer.h,
  CSalOpenALBuffer.h.
- **mix3d** (2 rows): 0x00C54F30 -> ?Mix@CSalSw3DVoice, 0x00C54EA0 -> ?ProcessReverbMix@CSalSw3DVoice. Header CSalSw3DVoice.h.
- **oalv_gpc** (1 row): 0x00C71E00 -> ?GetPlayCursor@CSalOpenALVoice. No header change.

New opt-in macros (tell account B the first five): FABLE_RETAIL_CSALOPENAL_CREATE_VOICE, FABLE_RETAIL_CSALOPENAL3DVOICE_IS3D,
FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID, FABLE_RETAIL_CSALBUFFER_GETOPENALBUFFER, FABLE_RETAIL_CSALOPENALBUFFER_GETSTEREOID_INLINE;
FABLE_RETAIL_CSALSW3D_REVERBMIX (A's header). All add-only, default off; none retires a macro.

What I learnt (verified unless marked):
- **VC7.1 keeps the out-of-line COMDAT of an implicit constructor and of an inline member even when every use is inlined** (as the SDK
  objects do). So a class with no declared ctor / dtor, compiled /EHsc in the TU that holds its `new`, emits factory, funclet, ??0, ??_G,
  implicit ??1 and inline virtuals together, byte-equal to retail. The stand-in "declared ctor + out-of-line body" rows are not needed:
  make them thin rows of the factory TU. The same holds for an inline member and its one user (GetStereoID / GetBufferID).
- The `??_G` relocation must be read with llvm-objdump -r: sdkcmp2 and qc.sh mask relocations and cannot tell `??1<derived>` from `??1<base>`.
- Class cut proof that worked: (a) the factory's slot in the creator's vftable against the SDK table, (b) the override set of the created
  table against the base table, with each override body SDK-compared.
- F-NFB27-1 / 1b were wrong in two points (destructor pairing crossed; the 2D table has 20 slots, 0x00C56E40 belongs to 0x012B8D98).
- An FABLE_HDR_OVERLAY copy of engine/CSalOpenAL.h breaks its same-directory include; cl then spins under Wine (stage/README.md).
- Inferred: retail was linked without discarding unreferenced COMDATs in this library (0x00C564C0, 0x00C56810, 0x00C732F0 have no reference).

Open items: FLAGS.tsv (F-NFB28-1..4), HELD.tsv, DEBT.tsv (D-NFB28-1 closed by oal2d_gb, D-NFB28-2 open), RULINGS_NEEDED.tsv (RN-NFB28-1).
Resume steps: stage/README.md. D-NFB27-3 ends when oal23 lands (the stand-in derived classes are gone).
