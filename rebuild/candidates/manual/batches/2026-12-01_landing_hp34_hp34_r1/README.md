# HP34 landing (2026-12-01): three header opt-ins and five rows (PostVirtualDeed unit, the spot-light RenderPrimitive, CanThingBe_Heard engine form, CDriveManager::Initialise)

The hand-back is in `pending/2026-12-01_hp34_handback/`. Rulings RHP34-1..4 are in BRIEF_NF_BATCH.md.
agree_pdb 32,615 -> 32,618 (4 status moves). Landed with `land_all.sh` against NF564's post-landing tracker dump.

## Headers (add-only opt-ins)
- engine/CTCOpinionSource.h `FABLE_RETAIL_CTCOPINIONSOURCE_POSTVIRTUALDEED` (F560-3 / F562-1).
- engine/CEngineLightingManager.h `FABLE_RETAIL_CENGINELIGHTINGMANAGER_ADDSPOTLIGHTPRIMITIVE` (F563-3).
- engine/CDriveManager.h `FABLE_RETAIL_CDRIVEMANAGER_INITIALISE` (F562-2); its four static asserts are pinned to their old lines
  (`FABLE_STATIC_ASSERT_AT`) so includer objects keep their typedef names.

## Rows
0x007712F0 (self placeholder -> ?PostVirtualDeed@CTCOpinionSource@@...; split closes) with 0x0089C560 (CGameScriptInterface::
EntityPostOpinionDeedToAll; relabelled), 0x00B481E0 (CEngineLightingManager::RenderPrimitive off its row-local models; T3 nf374 closed),
0x0089CD70 (engine CThing form; retires DEBT RHP33-2), 0x009E4AD0 (CDriveManager::Initialise self, a narrowing at the same count).

## Pulled at landing
0x00A00940 (RHP34-1: CalcCRC would get a table address where 0x00A25040's landed copy reads NEQ) with the CBankStateBlock.h opt-in;
0x00834CD0 + 0x008350D0 (RHP34-2: both new objects still define `??_GCAnimFilterBase@@UAEPAXI@Z`, which reads NEQ once 0x00834CD0
leaves that name). Held at hand-back: 0x00909BA0 / 0x009064B0 (RHP34-3), NF562-1's chunk rows (RHP34-4). See HOLDS.tsv.

## Coordinator checks
Includer sample before and after the headers (all six CDriveManager.h includers outside the run, two each for the other two headers):
see the journal. `?GetFrame@CWorld@@SIJXZ`, which 0x007712F0 calls, is the PDB spelling and 0x0049D870 is agree_pdb (HP33's HOLDS
called it a stand-in).
