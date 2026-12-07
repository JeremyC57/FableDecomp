# BEH60 HELD draft nJ1: 0x009032BC CAIStateGroup_JackOfBladesStage3::Alloc (NOT for landing; NF532-4)
- Draft: rows/009032bc.cpp on engine/CAIStateGroup_JackOfBladesStage3.h + a new add-only FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE3_ALLOC_DECLS (HEADERS/; its one
  plain static assert pinned at line 15; hdrcheck2 =same, includer proof 1 / 1 SAME), the landed Stage1 Alloc's preamble plus FABLE_RETAIL_JACK_SETUPARENA_PASS23 (the
  JackOfBladesBase overrides: without it vtgate2 is BAD on slots 1 / 2 / 7-10 of both tables).
- Grades: vland strict headers + strict leaf RELOCATION_MATCH + PASS, no WARN; relocsym2 OK; objcheck9 bad 0; vtgate2 at HEAD GATE2 OK (every slot bound).
- Blocker (unchanged from BEH58, NF532-4): pk_all NEQ 1, the gained pick-any COMDAT ??1?$vector@V?$CIntelligentPointer@VCThing@@@@...@std@@QAE@XZ (retail 0x004406D0,
  ours 30 bytes v retail 50): the inline ~CAIStateGroup_JackOfBladesBase (FableWin ai_brain_tables.obj, implicit as in retail) pulls in the STLport vector dtor,
  whose shared model differs from retail's. Not this row's code: fix the STLport vector<CIntelligentPointer<CThing>> dtor model, or rule a waiver (RULINGS_NEEDED 1).
- 0x004406D0 IS a landed row (stdvector_vector_004406d0.cpp, tracker split_fixable): its own source matches retail, but the shared STLport vector header that
  this TU instantiates emits a different body. So the fix is a model port of the shared STLport vector<T> dtor to the landed row's shape (or the waiver).
