# BASEREVERB_DTOR: CSalBaseReverb::~CSalBaseReverb and its two derived destructors

## Names
- 00c6ac50 ??1CSalBaseReverb@@UAE@XZ. Sources: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj defines the symbol; the body stores 0x012B5868 = ??_7CCodaObjectBase@@6B@ (landed binding), so the destructors of CSalBaseReverb and CSalReverb are implicit over the inline ~CCodaObjectBase.

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 00c6ac50 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BASEREVERB_DTOR/src/00c6ac50.cpp): implicit destructor of the shared class, emitted by the harness; needs the header opt-in of tables.tsv.
- 00c71cf0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BASEREVERB_DTOR/src/00c71cf0.cpp): the class is CSalOpenALReverb of the shared header; its destructor body stays word for word.
- 00c54110 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BASEREVERB_DTOR/src/00c54110.cpp): SDK class CSalSwReverb over the shared CSalBaseReverb (no shared header for the derived class).
- 00c54090 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BASEREVERB_DTOR/src/00c54090.cpp): the constructor of the same class.

## Settled: do not decide again
- The three callers sit on the shared header class, not on a renamed local struct: the header has CSalBaseReverb, so a new local model of it is not allowed.
- The binders of the three callers (00c54780, 00c71cd0 held by A; 00c3e640) call them by their own stand-in names through the address table. Nothing changes there; they are respelt when those rows are ported.
- The declared overrides of CSalSwReverb (Create, Update, Process) are the pure or replaced slots of the base; without them the class is abstract, which is allowed for a constructor or destructor body too. If the vftable then pulls names that have no landed definer, delete the three lines.
- If 00c71cf0 differs in its exception states, give the class back the empty non-trivial member the row had (the comment in the row explains it).

## Read or inferred
- Read: all rows, retail bytes of 00c6ac50, 00c6ad70, 00c54110, 00c71cf0, 00c71710; the header; the SDK symbol list.
- Read: 00c71710 stores vftable 012BEDF4 and adds no member; the header comment names that constructor for CSalOpenALReverb.
- Inferred: that the implicit chain folds to the single 0x012B5868 store.

STATUS: READY TO TRY (all four rows on engine/CSalOpenALReverb.h with the two new opt-ins)
