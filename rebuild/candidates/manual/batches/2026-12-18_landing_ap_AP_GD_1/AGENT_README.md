# AP_GD_1: 7 scalar deleting destructors become Option S thin rows, 14 rows, 7 tracker moves

Autoport `??_G` recipe (codex_review/autoport: gdtor_survey.py, gd_edit.py, gd_kit.sh; proven and assembled by `respell_batch.py prep / build --hand`).
Gated at bee3535a71 (`logs/gate_AP_GD_1.log`, last line `KIT_AP_GD_1_GATES_PASS`, 92 s). Kit input `logs/AP_GD_1.tsv`, `logs/HAND.tsv`, plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at bee3535a71.

**Recipe.** For each `??_G` row the tool compiles every landed row that names the class and keeps those whose object defines
`??_G<Class>@@UAEPAXI@Z`. The row becomes an Option S thin row (`// Leaf:` plus one `#include "../src/compiled/..."`) of an emitter whose
`??_G` COMDAT is leafeq-equal to the row's HEAD leaf (LEAFEQ.tsv; OPTION_S.tsv names the parents). Every other landed emitter of the same
`??_G` must be comdat_cmp IDENTICAL to the parent's copy.

**Rows (thin).**
- 0x008C3B70 `??_GCCombatAction_WillHealRelease@@UAEPAXI@Z`: parent 0x008C3CB0; vftable 0x01280644 slot 0; callee 0x0062E900; name basis: fablewin_pdb_names (one PDB name set).
- 0x008E4D20 `??_GCCombatAction_Guildmaster_HealFollowersRelease@@UAEPAXI@Z`: parent 0x008E5070; vftable 0x012869BC slot 0; callee 0x0062E900; name basis: compiler (RTTI slot, the 0x008D4720 form).
- 0x008E4D40 `??_GCCombatAction_Guildmaster_ShieldFollowersRelease@@UAEPAXI@Z`: parent 0x008E50A0; vftable 0x01286B04 slot 0; callee 0x0062E900; name basis: compiler (RTTI slot, the 0x008D4720 form).
- 0x008E4D60 `??_GCCombatAction_Guildmaster_SpeedUpFollowersRelease@@UAEPAXI@Z`: parent 0x008E50D0; vftable 0x01286C4C slot 0; callee 0x0062E900; name basis: fablewin_pdb_names (one PDB name set).
- 0x009785F0 `??_GCCombatAction_Guildmaster_HealFollowersInto@@UAEPAXI@Z`: parent 0x00978650; vftable 0x0129846C slot 0; callee 0x0062E900; name basis: compiler (RTTI slot, the 0x008D4720 form).
- 0x00978610 `??_GCCombatAction_Guildmaster_ShieldFollowersInto@@UAEPAXI@Z`: parent 0x00978680; vftable 0x012985B4 slot 0; callee 0x0062E900; name basis: compiler (RTTI slot, the 0x008D4720 form).
- 0x00978630 `??_GCCombatAction_Guildmaster_SpeedUpFollowersInto@@UAEPAXI@Z`: parent 0x009786B0; vftable 0x012986FC slot 0; callee 0x0062E900; name basis: compiler (RTTI slot, the 0x008D4720 form).

**Rows (emitter fix, 7).** 0x008C3930, 0x008E4860, 0x008E48D0, 0x008E4940, 0x009784A0, 0x00978510, 0x00978580: the constructor row's local `CCombatActionBase` model declared no destructor, so its pick-any `??_G` copy
called `??1CCreatureActionBase` where retail calls 0x0062E900 `??1CCombatActionBase@@UAE@XZ` (Ego_r / FableWin). One added declaration
(`virtual ~CCombatActionBase();`) makes the copy IDENTICAL to the parent's; the constructor leaf is unchanged (LEAFEQ.tsv, the row's own leaf
under the one callee pair). The self-contained tests are unchanged.

**Headers.** No shared header changes.

**Addresses taken (lane A units, assign/a; lane A is paused).** 008c3930 008c3b70 008e4860 008e48d0 008e4940 008e4d20 008e4d40 008e4d60 009784a0 00978510 00978580 009785f0 00978610 00978630.

**Reservation check.** `reserved.py --kit`: no address of the kit is in plan5 RESERVED.tsv, assign/codex, assign/b, assign/c or a lane PAUSE_STATE.

**Moves (7).** 008c3b70 rtti_identified -> agree_pdb; 008e4d20 rtti_identified -> agree_pdb; 008e4d40 rtti_identified -> agree_pdb; 008e4d60 rtti_identified -> agree_pdb; 009785f0 rtti_identified -> agree_pdb; 00978610 rtti_identified -> agree_pdb; 00978630 rtti_identified -> agree_pdb.

**Left.** 2 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 7 scalar deleting destructors become Option S thin rows binding their ??_G spellings, 7 tracker moves (autoport kit AP_GD_1)`
- Body: `Autoport ??_G recipe, lane A E1 rows. 0x008C3B70 CCombatAction_WillHealRelease, 0x008E4D20 CCombatAction_Guildmaster_HealFollowersRelease, 0x008E4D40 CCombatAction_Guildmaster_ShieldFollowersRelease, 0x008E4D60 CCombatAction_Guildmaster_SpeedUpFollowersRelease, 0x009785F0 CCombatAction_Guildmaster_HealFollowersInto, 0x00978610 CCombatAction_Guildmaster_ShieldFollowersInto, 0x00978630 CCombatAction_Guildmaster_SpeedUpFollowersInto drop their made-up scalar_deleting_destructor stand-ins and become Option S thin rows (0x00741370 / 0x008D4720 precedent) of a landed row of the same class whose TU emits the 30-byte ??_G pick-any (leafeq against the HEAD leaf). 7 constructor rows (0x008C3930, 0x008E4860, 0x008E48D0, 0x008E4940, 0x009784A0, 0x00978510, 0x00978580) gain the virtual ~CCombatActionBase() declaration on their local CCombatActionBase model, so their pick-any ??_G copy calls 0x0062E900 as retail does and is comdat_cmp IDENTICAL to the thin row parent (leafeq on the unchanged constructor leaf). No shared header changes. Built at bee3535a71: 7 moves expected (rtti_identified -> agree_pdb).`
