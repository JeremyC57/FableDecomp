# Landing nfb36_sld (2026-12-09, account A, agent NFB36): the 0x00C4E1B0 class port, CSalOpenALBuffer::SetLocalDesc (F-NFB28-4)

Two rows, bytes unchanged. 0x00C4E1B0's self goes from the stand-in `?SetData@CAudioSoundBuffer@@QAEJPBUSWaveData@@@Z` to the GameCODA
SDK name `?SetLocalDesc@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z`, ported onto engine/CSalOpenALBuffer.h (SDK SalOpenALBuffer.obj; retail
fork with the same statement sequence). Its binder 0x00C3C7A0 (self unchanged) now calls SetLocalDesc instead of the row-local Rebuild.
- Table: two delete + add pairs: the self spelling of 0x00C4E1B0 (witness 0x00C3C7A0), and the callee 0x00C4DE00, whose last other spelling
  `?KeepShadowCopy@CAudioSoundBuffer@@QAEJXZ` (witness 0x00C4E1B0) becomes its landed self `?MakeStereoBuffer@CSalOpenALBuffer@@AAEHXZ`.
- Names: both are one-source GameCODA SDK names; two new descriptive_names lines (`one-source:gamecoda-sdk`), none removed.
- Tracker: 00c4e1b0 and 00c4de00 split_unknown -> agree_descriptive.
- No header, catalog, hand table or T3 change. Strict: 0x00C3C7A0 stays LEAF_MISMATCH PASS, the same as HEAD (its catalog leaf is a prefix).
- Ownership: 0x00C4DE00 is in B's batch 2026-12-08_landing_acctB_b12b18; listed, not reserved (owner, 2026-12-09).
- The create function 0x00C4DC40 keeps its stand-in binder spelling; it belongs to the OpenAL create unit.
