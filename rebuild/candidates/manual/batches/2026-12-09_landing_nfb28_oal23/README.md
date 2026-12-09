# Landing nfb28_oal23 (2026-12-09, account A, agent NFB28)

The OpenAL 2D / 3D voice class cut, 11 rows: 0x00C56860 0x01216270 0x00C564C0 0x00C564E0 0x00C568C0 0x00C568E0 0x00C56CD0 0x01216290
0x00C56810 0x00C56830 0x00C56850.

- Factories 0x00C56860 / 0x00C56CD0 -> `?Create3DVoice@CSalOpenAL` / `?Create2DVoice@CSalOpenAL` (funclets follow); constructors 0x00C564C0 /
  0x00C56810 -> `??0CSalOpenAL3DVoice` / `??0CSalOpenAL2DVoice`; 0x00C564E0 -> `?Is3D@CSalOpenAL3DVoice@@UBE_NXZ`; 0x00C568C0 / 0x00C56830 ->
  the two `??_G`; 0x00C568E0 / 0x00C56850 -> the two implicit `??1` (closing R-NFB26-2).
- Evidence (two independent lines): retail vftable 0x012B8C18 holds the factories in slots 4 / 5, the SDK `??_7CSalOpenAL` slots
  Create2DVoice / Create3DVoice; 0x012B8CC8 differs from `??_7CSalOpenALVoice` only in slots 0 and 5 (byte-identical to SDK Is3D) and
  0x012B8D48 only in slots 0 and 19 (0x00C73340, equal to SDK GetBufferID@CSalOpenAL2DVoice).
- Form: one natural /EHsc TU per class emits factory, funclet, implicit ctor, `??_G`, implicit dtor and (3D) Is3D, all byte-equal; the other
  seven rows are thin rows of the two factory files (included by their landed file names).
- Headers, add-only, default off, each a header carrying B's opt-ins: engine/CSalOpenAL.h `FABLE_RETAIL_CSALOPENAL_CREATE_VOICE`,
  CSalOpenAL3DVoice.h `FABLE_RETAIL_CSALOPENAL3DVOICE_IS3D`, CSalOpenAL2DVoice.h `FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID`. PPID.txt; the agent
  regraded B's 0x00C71E10 / 0x00C71E90 / 0x00C724F0 / 0x00C4DE00 / 0x00C71870 / 0x00C4D9B0 read-only: 6 of 6 PASS.
- Table: 4 deletes (census: no other landed source uses the four stand-in spellings), 4 adds. Catalog: /EHsc on the 7 thin rows.
  Descriptive: 11 lines. T3 rename2 0x00C56860 / 0x00C56CD0 resolved and removed.

Rulings: RN-NFB28-1 slot-position for the two `??_G` (compiler-generated), as R-NFB26-1. Corrections to NFB27's flags: the destructor pairing
was crossed, and the 2D table has 20 slots. Open: 0x00C73340 keeps its stand-in self; 0x012B8C18 is `??_7CSalOpenAL` under two stand-in
bindings. Inferred: factory return type and Is3D constness come from the SDK symbols only.

## Landing notes (coordinator)
pk stage: 18 findings, read and waived (GATES.txt keeps the FAIL line): 4 x `__ehhandler$?Create{2,3}DVoice` (static, 10 bytes; in HEAD's
objects under the old `Create_00c56860` / `Create_00c56cd0` names: a rename) and 14 x EQ_AMBIG on the thin rows for the factory symbol, which is
EQ at its own address (0x00C56860 / 0x00C56CD0); the other target is its funclet row (NF532-4 identity waiver). Witness stage run alone afterwards.
