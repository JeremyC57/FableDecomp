# NE3_CODA_CTX_1: the GameCODA context, its EAX object and the output configuration take their SDK names

24 rows, 33 tracker moves: 1 agree_unverified -> agree_descriptive, 1 split_fixable -> agree_descriptive, 14 split_unknown -> agree_descriptive, 6 standin -> agree_descriptive, 6 agree_unverified -> agree_std, 5 standin -> agree_std (18 descriptive lines, 0 placement lines).

**Problem.** The context class of the sound library was landed under the names of unrelated classes with similar bytes (CTCFishingSpot, SExpSpendUndo, CTCHeroStats), and the DirectSound output configuration as CLandscapeBackgroundPatch and a local renderer model. The destructor of the context therefore stored the class table of another class (CALL_TARGETS.tsv, 0x00C3CB30).

**Names.** Research of this lane, checked for each row against the SDK library and the callers.
- Source: the GameCODA SDK 2.10, `CODA/lib/Win32/CODAApi.lib` (CodaContext.obj, CodaEAX.obj, SalPlatform.obj, SalOutputConfigDs.obj). The names are descriptive (one source), because no PDB name set covers this code.
- Each function was matched by the calls the library's function of that name makes, in order, and by the class table or caller given in its row.
- Class tables: CCodaContext 0x012B5870, CCodaEAX 0x012B87F4, CSalOutputConfig 0x012B5BA0, CSalOutputConfigDs 0x012B5BB0. The game holds an older fork: CCodaEAX has the destructor slot only, and the output configuration has no Set.
- The tables have no RTTI; the affected rows have a VT_ACCEPT line each and were read slot by slot against retail (logs/vtnortti_<row>.txt).


**Edit.** Five shared headers get opt-ins, all off by default: engine/CCodaContext.h, engine/CCodaEAX.h, engine/CSalPlatform.h, engine/CSalBuffer.h and engine/CSalOutputConfig.h. The landed rows that reach them preprocess or compile to the same result as at HEAD (hdrusers.py).
Deleting destructors are compiler-generated, so their units hold a small file-local function that makes the compiler emit them. It is marked as scaffolding and never called. The twelve EH funclet rows only include the source of their parent.

Left as at HEAD: 0x00C3DF10 reads the error callback at 0x0143BBD4 through the landed name `g_pfnReport_0143bbd4`. It is a member of CODA (0x0143BB58 + 0x7C, m_pfnErrorCallback in the header). The change of name and addend needs the DATA_ADDEND route (EXTRA_RULES R-B2-1), and 0x00C3DCD0 reads the same name, so both rows follow in one kit.

**Moves that the first prediction missed.** 17 moves came out of the build's simulation; all end better.
- 11 EH funclet rows close with their parents (agree_std).
- 0x00C3C8A0, 0x00C3C930, 0x00C3C980 and 0x00C52840 are callees with landed SDK names; their last callers under another name are in this kit.
- 0x012B5870 and 0x012B87F4 are the class tables of CCodaContext and CCodaEAX; every row that stores them now uses the one name.

**Funclets of edited parents.** 12 EH unwind funclet rows only include the source of a row that this kit edits: 0x01214F00 (0x00C3CB30), 0x01214F08 (0x00C3CB30), 0x01214F13 (0x00C3CB30), 0x01214F1E (0x00C3CB30), 0x01214F29 (0x00C3CB30), 0x01214FA0 (0x00C3D7D0), 0x01214FA8 (0x00C3D7D0), 0x01214FB3 (0x00C3D7D0), 0x01214FBE (0x00C3D7D0), 0x01215060 (0x00C3DF10), 0x01215310 (0x00C42DD0), 0x012160E0 (0x00C4F220). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Tests.** Unchanged; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C36090 | caller | `?StdcallForward_00c3cde0@@YGXPAX@Z` | its callee 0x00C3CDE0 takes its SDK name |
| 0x00C3CB30 | descriptive | `??1CCodaContext@@UAE@XZ` | destructor of the class whose vtable 0x012B5870 the constructor 0x00C3D7D0 stores; the static object at 0x0143BB58 is the landed CODA. GameCODA 2.10 SDK CODAApi.lib defines this symbol (CodaContext.obj): the same calls in the same order, Release and four times ~CCodaObjectList. It was ~CTCFishingSpot, a propagated label. |
| 0x00C3CBB0 | descriptive | `??_GCCodaContext@@UAEPAXI@Z` | slot 0 of the vtable 0x012B5870; compiler-generated in the unit of the destructor 0x00C3CB30. |
| 0x00C3CDE0 | descriptive | `?CodaReleaseBuffer@@YAXPAVCSalBuffer@@@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol with the same calls in the same order (CodaBuffer: CCodaObjectList::Remove and AddFree on CODA_Buffers); called by CCodaContext::Release 0x00C3D160. |
| 0x00C3D160 | descriptive | `?Release@CCodaContext@@UAEXXZ` | slot 1 of the vtable 0x012B5870; called by ~CCodaContext 0x00C3CB30. GameCODA 2.10 SDK CODAApi.lib defines this symbol: the same calls in the same order (four times CCodaObjectList::Release, the array deletes, CODA_Buffers, CodaReleaseBuffer). |
| 0x00C3D7D0 | descriptive | `??0CCodaContext@@QAE@XZ` | stores the vtable 0x012B5870; called by the static initialiser 0x01224BA0 of CODA (0x0143BB58). GameCODA 2.10 SDK CODAApi.lib defines this symbol; it was SExpSpendUndo (propagated label). |
| 0x00C3DF10 | descriptive | `?CreateEAX@CCodaContext@@QAEPAVCCodaEAX@@XZ` | GameCODA 2.10 SDK CODAApi.lib defines this symbol with the same calls in the same order: CodaMalloc, HasEAXHardwareSupport, the constructor, CCodaEAX::Create, CODA_Error. |
| 0x00C3E3C0 | descriptive | `??1CSalOutputConfig@@UAE@XZ` | called by the deleting destructor 0x00C3E3E0, slot 0 of the vtable 0x012B5BA0. GameCODA 2.10 SDK CODAApi.lib defines this symbol (SalPlatform.obj, 7 bytes). |
| 0x00C3E3E0 | descriptive | `??_GCSalOutputConfig@@UAEPAXI@Z` | slot 0 of the vtable 0x012B5BA0; compiler-generated; calls the destructor 0x00C3E3C0. |
| 0x00C3E4F0 | descriptive | `??_GCSalOutputConfigDs@@UAEPAXI@Z` | slot 0 of the vtable 0x012B5BB0. Compiler-generated; calls the destructor 0x00C3E510. GameCODA 2.10 SDK CODAApi.lib defines this symbol. |
| 0x00C3E510 | descriptive | `??1CSalOutputConfigDs@@UAE@XZ` | called by the deleting destructor 0x00C3E4F0, slot 0 of the vtable 0x012B5BB0. The class is in the GameCODA 2.10 SDK (SalPlatform.obj expands the destructor in ??_GCSalOutputConfigDs). |
| 0x00C3EBA0 | descriptive | `?HasEAXHardwareSupport@CSalPlatform@@QBE_NXZ` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by CCodaContext::CreateEAX 0x00C3DF10, as in the SDK. |
| 0x00C42DD0 | caller | `?Open@CAudioObject@@UAE_NK@Z` | calls CCodaContext::CreateEAX by name; the row-local model of the root class gives way to the shared one |
| 0x00C4E2A0 | descriptive | `??0CCodaEAX@@QAE@_N@Z` | stores the vtable 0x012B87F4; called by CCodaContext::CreateEAX 0x00C3DF10. GameCODA 2.10 SDK CODAApi.lib defines this symbol. |
| 0x00C4E2D0 | descriptive | `?Release@CCodaEAX@@QAEXXZ` | called by CCodaContext::Release 0x00C3D160 and by the failure path of CCodaContext::CreateEAX 0x00C3DF10 before the object is deleted. The class has ?Release@CCodaEAX@@ in the GameCODA 2.10 SDK (virtual there; no slot of the retail vtable 0x012B87F4 holds this function). |
| 0x00C4F200 | descriptive | `??_GCCodaEAX@@UAEPAXI@Z` | slot 0 of the class table 0x012B87F4; compiler-generated in the unit of the destructor 0x00C4F220 |
| 0x00C4F220 | descriptive | `??1CCodaEAX@@UAE@XZ` | stores the vtable 0x012B87F4, as the constructor 0x00C4E2A0 does; called by the deleting destructor 0x00C4F200, slot 0 of that table. The class is in the GameCODA 2.10 SDK (CodaEAX.obj expands the destructor in ??_GCCodaEAX). |
| 0x00C53260 | descriptive | `?Create@CSalOutputConfigDs@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z` | slot 1 of the vtable 0x012B5BB0. GameCODA 2.10 SDK CODAApi.lib defines this symbol (171 bytes) with the same references: CoInitializeEx, IID_IDirectSound, CLSID_DirectSound, CoCreateInstance, CoUninitialize. |
| 0x00C53310 | descriptive | `?Release@CSalOutputConfigDs@@UAEXXZ` | slot 2 of the vtable 0x012B5BB0. GameCODA 2.10 SDK CODAApi.lib defines this symbol (38 bytes, the same length as retail). |
| 0x00C53340 | descriptive | `?Update@CSalOutputConfigDs@@UAE_NXZ` | slot 3 of the vtable 0x012B5BB0. GameCODA 2.10 SDK CODAApi.lib defines this symbol with the same shape: the COM call, the failure path with CoUninitialize and a jump table of seven entries. |
| 0x01224B80 | caller | `_$E1` | static initialiser of CODA_Buffers |
| 0x01224BA0 | caller | `_$E1` | static initialiser of CODA: calls the constructor 0x00C3D7D0 |
| 0x0122AE10 | caller | `?GlobalMethodTailThunk_0122ae10@@YIXXZ` | static cleanup of CODA_Buffers |
| 0x0122AE20 | caller | `?GlobalMethodTailThunk_0122ae20@@YIXXZ` | static cleanup of CODA: calls the destructor 0x00C3CB30 |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 24 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the GameCODA context, its EAX object and the output configuration take their SDK names, 33 tracker moves (kit NE3_CODA_CTX_1)`
- Body: `CCodaContext, CCodaEAX, CSalOutputConfig and CSalOutputConfigDs, named from the GameCODA SDK 2.10.`
