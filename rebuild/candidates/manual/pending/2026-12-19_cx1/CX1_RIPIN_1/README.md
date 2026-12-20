# CX1_RIPIN_1: CBaseInputPin's destructor defines its DirectShow name over the shared CBasePin header instead of a made-up CVolume name, and binds CBasePin's destructor under its landed spelling

CX1 link-first hand kit (group 2 (0x00CA7C80 wrong binding from 0x00CA8940); 0x00CA8940's made-up self ??1CVolume_00ca8940@@QAE@XZ takes its vendor-proof spelling). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_RIPIN_1.tsv`, `logs/edits.patch`). Built at 87e184094c. Gated at 87e184094c: `KIT_CX1_RIPIN_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00CA8940 `??1CBaseInputPin@@UAE@XZ` (was `__ehhandler$??1CVolume_00ca8940@@QAE@XZ`), 0x00CA7C80 `??1CBasePin@@UAE@XZ` (was `??1CVolumeData_00ca8940@@QAE@XZ`).

**Headers.** No header change. The row includes the shared engine/CBasePin.h (FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23, as the landed CDynamicOutputPin rows); CBaseInputPin and IMemInputPin have no shared header and are declared in the row (AM_NOVTABLE CBaseInputPin, as amfilter.h).

**Form.** The SDK destructor body on engine/CBasePin.h (RELOCATION_MATCH under /EHsc, 94 bytes, LEAFEQ; the __ehhandler$ label pair is a map-only HAND line).
**Names.** Vendor-proof (strmbase amfilter.obj, high); no descriptive line.
**Not in this kit: 0x00CA7200 (~CRendererInputPin, list item).** Its implicit form (bare `jmp 0x00CA8940`) is a pick-any COMDAT, but the three landed adjustor-thunk rows 0x00CA6170 / 0x00CA6180 / 0x00CA6190 each define ??1CRendererInputPin@@UAE@XZ strongly (an empty stand-in destructor written so their TUs emit the renderer pin vftables): gate 6b stops on the clash. It needs those three rows' emission changed first; it keeps `_Forward` and its binding _ForwardTarget_00ca8940 (unresolved, as at HEAD).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00CA8940 (`_unattributed::~CVolume_00ca8940` -> `CBaseInputPin::~CBaseInputPin`).

**Link items cleared (1).** cleared: 0x00CA7C80 (wrong binding from 0x00CA8940). 0x00CA7200 (the 56-home `_Forward` collision) is not touched: see the note.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CBaseInputPin's destructor defines its DirectShow name over the shared CBasePin header instead of a made-up CVolume name, and binds CBasePin's destructor under its landed spelling, 1 rows, 0 tracker moves (CX1 kit CX1_RIPIN_1)`
- Body: `CBaseInputPin::~CBaseInputPin 0x00CA8940 defined a made-up CVolume destructor name over a local CVolumeData base; it now defines its vendor-proof name over the shared CBasePin header and binds CBasePin's destructor 0x00CA7C80 under its landed spelling. Built at 87e184094c: 0 moves expected (none).`
