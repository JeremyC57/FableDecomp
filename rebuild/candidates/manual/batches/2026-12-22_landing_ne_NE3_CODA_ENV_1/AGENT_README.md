# NE3_CODA_ENV_1: the GameCODA environment class takes its SDK names

11 edited rows, 2 rows staged by hand and 2 include-only funclets, 11 tracker moves: 7 split_unknown -> agree_descriptive, 1 standin -> agree_descriptive, 2 agree_unverified -> agree_std, 1 split_unknown -> agree_unverified (9 descriptive lines, 0 placement lines).

**Problem.** The environment class of the sound library was landed under invented classes (CListenerState, CEffectOwner, CProjectionOwner, CScreenEvent) and the destructor of a PDB class (CScriptDefinitionManager), so the class table that the destructor stores belonged to another class (CALL_TARGETS.tsv, 0x00C3CEC0).

**Names.** Research of this lane, checked for each row against the SDK library and the callers.
- Source: the GameCODA SDK 2.10, `CODA/lib/Win32/CODAApi.lib` (CodaEnvironment.obj, CodaContext.obj, Coda.obj, SalPlatform.obj). The names are descriptive (one source), because no PDB name set covers this code.
- Each function was matched by the calls the library's function of that name makes, in order, and by the class table or caller given in its row.
- Class table: CCodaEnvironment 0x012B5A84 with the destructor slot only; the SDK 2.10 class has more virtual functions, so Release is an ordinary member here.
- 0x00C40750 still calls 0x00C3E640 under its landed name: that function is CSalPlatform::CreateReverb, and it belongs with the reverb classes of another lane.

- 0x00C40750 (Create) and 0x00C40800 (Release) are in the kit too, staged by hand; see "Data relocations" below.

**Edit.** engine/CodaEnvironment.h gets one opt-in, FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME, off by default. engine/CCodaObjectBase.h gets one, FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW, for the array operators alone: the vector deleting destructor 0x00C3D0F0 frees through CodaFree 0x00C3C370 on both branches. A second opt-in of CodaEnvironment.h, FABLE_RETAIL_CCODAENVIRONMENT_CTOR_DECLARED, only declares the constructor: with it the objects of 0x00C3CEC0 and 0x00C3D0F0 hold no constructor copy of their own (retail's out-of-line copy 0x00C3CEA0 is another shape). Its include of CodaMemory.h is written engine/CodaMemory.h. The landed rows that reach it preprocess or compile to the same result as at HEAD (hdrusers.py). The vector deleting destructor is compiler-generated. A small file-local function in the units of 0x00C3D0F0, 0x00C3CEC0 and 0x00C3DDE0 makes the compiler emit it, so that all three hold retail's function in the class table and none a scalar one. The function is marked as scaffolding and never called. The EH funclet rows only include the source of their parent.

**Data relocations with a changed addend (DATA_ADDEND.tsv, EXTRA_RULES R-B2-1).** Two rows read the first member of CODA, its platform pointer. At HEAD that address has a name of its own; now it is read through the object. respell_batch cannot prove this change, so both rows are staged by hand (CX1's handown.py) and gate step 7d proves them. Every other byte of the two functions is equal.

| row | offset | HEAD: name + addend | this kit: name + addend | retail address |
|---|---|---|---|---|
| 0x00C40750 | +0x05 | `?g_pManager_0143bb5c@@3PAUCManager_00c3e730@@A` (0x0143BB5C) + 0 | `?CODA@@3VCCodaContext@@A` (0x0143BB58) + 4 | 0x0143BB5C |
| 0x00C40800 | +0x0C | `?g_pManager_0143bb5c@@3PAUCManager_00c3e730@@A` (0x0143BB5C) + 0 | `?CODA@@3VCCodaContext@@A` (0x0143BB58) + 4 | 0x0143BB5C |

Evidence for CODA: the GameCODA 2.10 SDK symbol and its landed binding at 0x0143BB58. The old name has no other user, so its binding line is deleted.

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): 6 objects define a class table; 5 are OK slot by slot, 1 has HEAD's verdict (0x00C1C230). VT_ACCEPT.tsv has no line: the tables without type records are found by their landed bindings.

**Moves that the first prediction missed.** 0x00C40D10 (split_unknown -> agree_unverified): the kit respells the last caller with another name. The funclets 0x01214F60 and 0x01215040 (agree_unverified -> agree_std) take the final names of their parents. 0x00C3D0F0 was predicted to move and does not: at HEAD it already has the name of a compiler-generated member and stays agree_std. No row ends worse than at HEAD.

**Funclets of edited parents.** 2 EH unwind funclet rows only include the source of a row that this kit edits: 0x01214F60 (0x00C3CEC0), 0x01215040 (0x00C3DDE0). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Tests.** Unchanged; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C1C230 | caller | `??1CAudioResources@@QAE@XZ` | destructor of CAudioResources: releases the environment at +0x10 through CODA_EnvironmentRelease |
| 0x00C33100 | caller | `??3CCodaObjectBase@@SAXPAX@Z` | thin row of 0x00C3DDE0; its unit changes with the parent |
| 0x00C33990 | descriptive | `_CODA_EnvironmentRelease@4` | calls CCodaContext::ReleaseEnvironment 0x00C3D6A0 on CODA. GameCODA 2.10 SDK CODAApi.lib defines this symbol (Coda.obj) with the same call. |
| 0x00C3CEC0 | descriptive | `??1CCodaEnvironment@@UAE@XZ` | stores the vtable 0x012B5A84; element destructor of the 128-byte environments (0x00C3D0F0, CCodaContext::Create 0x00C3DFD0). GameCODA 2.10 SDK CODAApi.lib defines this symbol: Release, then ~CCodaObject. It was ~CScriptDefinitionManager, a propagated label. |
| 0x00C3D0F0 | descriptive | `??_ECCodaEnvironment@@UAEPAXI@Z` | slot 0 of the vtable 0x012B5A84, which ~CCodaEnvironment 0x00C3CEC0 stores; the element size is 128 and the element destructor is 0x00C3CEC0. GameCODA 2.10 SDK CODAApi.lib defines this symbol. |
| 0x00C3D6A0 | descriptive | `?ReleaseEnvironment@CCodaContext@@QAEXPAVCCodaEnvironment@@@Z` | works on the list at +0x58; called by _CODA_EnvironmentRelease@4 0x00C33990 and by the failure path of CreateEnvironment 0x00C3DDE0. GameCODA 2.10 SDK CODAApi.lib defines this symbol with the same calls in the same order. |
| 0x00C3DDE0 | descriptive | `?CreateEnvironment@CCodaContext@@QAEPAVCCodaEnvironment@@XZ` | works on the list at +0x58 and its limit at +0x78; called by the EAX listener code 0x00C52980. GameCODA 2.10 SDK CODAApi.lib defines this symbol with the same calls in the same order. |
| 0x00C3E730 | descriptive | `?ReleaseReverb@CSalPlatform@@QAEXPAVCSalReverb@@@Z` | GameCODA 2.10 SDK CODAApi.lib defines this symbol; called by CCodaEnvironment::Release 0x00C40800 with the environment's reverb, as in the SDK. |
| 0x00C40830 | descriptive | `?SetParams@CCodaEnvironment@@QAEXABU_CENVIRONMENT@@@Z` | called by the EAX listener code 0x00C52980 between CreateEnvironment and Commit. GameCODA 2.10 SDK CODAApi.lib defines this symbol (45 bytes) with the same reference, m_ffSourceCommit. |
| 0x00C4E3C0 | caller | `?ApplyListenerProperties@CEAXManager@@QAEHPBU_EAXLISTENERPROPERTIES@@@Z` | calls SetParams and Commit by name on the environment; its row-local block is CENVIRONMENT of the SDK, member for member (the EAX property that each member receives fits the SDK name) |
| 0x00C52980 | caller | `?SetListenerProperty@CEAXManager@@QAEJPBXKPAXK@Z` | calls CreateEnvironment, SetParams and Commit by name; the row-local models of the environment give way to the shared class |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 13 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the GameCODA environment class takes its SDK names, 11 tracker moves (kit NE3_CODA_ENV_1)`
- Body: `CCodaEnvironment and its creation and release, named from the GameCODA SDK 2.10.`
