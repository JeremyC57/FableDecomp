# Landing nfb28_oalv_gpc (2026-12-09, account A, agent NFB28)

One row: 0x00C71E00 `?Get@T@@QAEHXZ` -> `?GetPlayCursor@CSalOpenALVoice@@UBEIXZ`. Slot 13 of the three OpenAL voice vftables, between
ReleaseEnvelopes and SetPlayCursor as in the SDK table; the SDK 2.10 COMDAT is byte-identical (3 bytes, `xor eax,eax ; ret`, which alone proves
nothing: the name rests on the slot position). Basis `one-source:gamecoda-sdk`, new descriptive_names line. No header, table or catalog change.
Tracker: standin -> agree_descriptive.
