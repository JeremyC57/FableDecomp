# NE3_CREATE_REVERB_1: CSalPlatform::CreateReverb takes its SDK name

2 rows, 2 tracker moves: 1 split_unknown -> agree_descriptive, 1 standin -> agree_std (1 descriptive lines, 0 placement lines).

**Problem.** 0x00C3E640 was landed as InitializeRenderer of an invented CAIStateGroupBase, and its only caller, CCodaEnvironment::Create 0x00C40750, bound it as CManager_00c3e730::CreateEffect. The link cannot join the two.

**Names.** Given by main, looked up again in the SDK library and in the exe by this lane.
- **CSalPlatform::CreateReverb**: the GameCODA 2.10 SDK, CODAApi.lib (SalPlatform.obj), has `?CreateReverb@CSalPlatform@@QAEHPAPAVCSalReverb@@@Z`. Its body allocates with CodaMalloc and calls the constructor of CSalSwReverb; retail does the same with 0x00C3C360 and 0x00C54090. The SDK body of CCodaEnvironment::Create calls it by this name.
- **CSalSwReverb::CSalSwReverb** 0x00C54090 (binding only): it calls the base constructor 0x00C6AD70, stores the class table 0x012B89C8 and constructs the member at +0x2F8; the SDK constructor calls ??0CSalBaseReverb, stores ??_7CSalSwReverb and constructs its two members (retail has one call there). The row itself keeps its landed name CAIStateGroupBase_00c54090 until GEN5 respells it, so this address stays split after this kit.
- The device's CreateReverb is slot 6 of CSalHw (`call [eax+18h]`), the slot of ?CreateReverb@CSalOpenAL@@UAEPAVCSalBaseReverb@@XZ in the table 0x012B8C18.


**Edit.** Two landed headers get one opt-in each, both off by default: engine/CSalPlatform.h FABLE_RETAIL_CSALPLATFORM_CREATE_REVERB (the declaration, nested in the reverb block) and engine/CSalOpenAL.h FABLE_RETAIL_CSALHW_CREATE_REVERB (slot 6 of CSalHw). engine/CSalSwReverb.h is new: engine/ had no model of the class. It declares the class over CSalBaseReverb with the SDK names of the slots that differ from the base table and its size, 0x824 bytes; the members past the base are left open for GEN5. The local models of both rows go.

**Funclets of edited parents.** One EH unwind funclet row only includes the source of a row that this kit edits: 0x01215100 (0x00C3E640). It is in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Moves that the first prediction missed.** One: the funclet 0x01215100 goes from standin to agree_std. It includes the source of 0x00C3E640. That function's cleanup of a failed `new` belongs to the stand-in class IRenderer_00c3e640 at HEAD and to CSalSwReverb now; the call itself (0x00C33100, operator delete of CCodaObjectBase) is unchanged. EXPECTED_MOVES holds the corrected list.

**Class tables.** No object of the kit defines a class table (vtb.py: 0 objects).

**Tests.** The tests of both rows are unchanged and pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C3E640 | descriptive | `?CreateReverb@CSalPlatform@@QAEHPAPAVCSalReverb@@@Z` | GameCODA 2.10 SDK CODAApi.lib, SalPlatform.obj, defines the symbol; its body allocates with CodaMalloc and calls ??0CSalSwReverb@@QAE@XZ, as retail does (0x00C3C360, 0x00C54090); called by CCodaEnvironment::Create 0x00C40750, whose SDK body calls it by this name |
| 0x00C40750 | caller | `?Create@CCodaEnvironment@@QAEHXZ` | its name stays; calls CreateReverb by its name and drops the local class CManager_00c3e730 |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 2 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: CSalPlatform::CreateReverb takes its SDK name, 2 tracker moves (kit NE3_CREATE_REVERB_1)`
- Body: `CSalPlatform::CreateReverb and its caller.`
