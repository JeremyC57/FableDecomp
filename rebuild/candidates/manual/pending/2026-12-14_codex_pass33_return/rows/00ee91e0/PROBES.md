# 00EE91E0 DebugCycleThroughSpeechScript

The 613-byte Main now calls the tree destructor at +0x9a and the set destructor at +0x1f3. All 28 fields match the proposed owners. The two identical destructor bodies require an inferred ordering. Apply the paired R1/R2 script registration, the tree and set proposals, the 00CBD510 owner change, script slots and the other groups listed in [compatibility/trophy63/README.md](compatibility/trophy63/README.md) together.

The canonical build and its separate test pass 816 speech, 4,096 marker and 2,144 Trophy cases. Nine links include both complete object orders and real active-thread checks. REBOUND.tsv and OPERANDS.tsv cover 28 selectable bodies and 155 fields. SCRIPT_TABLES.tsv covers all 140 emitted slots. COPY_CHECK.tsv is the staged 27 EQ, six unreachable NOADDR result. The frozen checker records an unequal five-byte forwarding jump under the old 148-byte owner. The staged proposal fixes the caller identity. Details and limits are in the linked note.

The old source, test, evidence and controls remain in compatibility/trophy63/prior/speech. This paired source is not a full object-mode build. The speech-only control still differs.
