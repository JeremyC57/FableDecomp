# CX1_CODALISTCDHDR_1: guarded, default-off GameCODA SDK opt-ins on the shared CCodaContext / CodaCaps headers (the CCodaObjectList constructor / destructor declarations, the SAL_DefaultCaps record)

CX1 link-first hand kit (header-only kit (no rows), prerequisite of CX1_CODALISTCD_1, as CX1_CODALISTHDR_1 was of CX1_CODALIST_1: CODALISTCD_1's unwind funclet rows 0x01214EE0 (of 0x00C3CAA0) and 0x01214FA0..0x01214FBE (of 0x00C3D7D0) include their parents' sources, which the header step cannot compile against HEAD headers once the parents define and call the SDK list constructor / destructor). Hand-assembled from CX1_CODALISTCD_1's hdr.patch.

**Rows (0).** .

**Headers.** Two guarded, add-only opt-ins (default off; no includer defines either macro):
- engine/CCodaContext.h FABLE_RETAIL_CCODAOBJECTLIST_CDTOR: `CCodaObjectList();` and `~CCodaObjectList();`, the GameCODA SDK 2.10 out-of-line constructor and destructor (CODAApi.lib ObjectList.obj ??0CCodaObjectList@@QAE@XZ, strong COMDAT, 27 bytes = retail 0x00C3C8A0; ??1CCodaObjectList@@UAE@XZ, strong, 38 bytes, retail 0x00C3CAA0 is its /EHsc build).
- engine/CodaCaps.h FABLE_RETAIL_SAL_DEFAULTCAPS: `extern const _CCAPS SAL_DefaultCaps;`, the SDK default capability record (CODAApi.lib SalContext.obj relocation ?SAL_DefaultCaps@@3U_CCAPS@@B; native 0x012B5AD8, copied over g_SalCaps by CSalContext::Release 0x00C4D1F0).

**Gated at 6848bc17a0: `KIT_CX1_CODALISTCDHDR_1_GATES_PASS` (`logs/land_check.log`).** 4b: see below.

**No rows.** The proof is step 4b: every includer of the two headers is equivalent (0 differ). CX1_CODALISTCD_1 then puts the list constructor / destructor / deleting destructor / Release and their holders on the opt-ins with no header change of its own.

**Link items cleared (0).** none (prerequisite of CX1_CODALISTCD_1).

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: guarded, default-off GameCODA SDK opt-ins on the shared CCodaContext / CodaCaps headers (the CCodaObjectList constructor / destructor, the SAL_DefaultCaps record), 0 rows, 0 tracker moves (CX1 kit CX1_CODALISTCDHDR_1)`
- Body: `Two guarded, default-off opt-ins declare what CX1_CODALISTCD_1's rows define and read: the GameCODA SDK 2.10 out-of-line CCodaObjectList constructor and destructor on engine/CCodaContext.h, and the SDK default capability record SAL_DefaultCaps on engine/CodaCaps.h; no includer's object changes (4b 0 differ).`
