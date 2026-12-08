# HELD (owner, 2026-12-08): 0x00D67890 NScript::CQ_GuildTrainingWoodsWillScript::Main

**Owner decision:** "hold these with a note explaining the issue". Held until the build mode that compiles rows in retail's object
grouping and order exists (EXTRA_RULES "2026-11-24 owner decision: a build mode..."; no working form yet).

**The row itself is exact:** RELOCATION_MATCH 3426 with the b24 private header (B12A regrade; `BLOCKED.md`). That header is a full
replacement of today's NF436 `engine/CQ_GuildTrainingWoodsWillScript.h`; porting the row onto NF436 is still to do.

**Why it cannot land:** two copies the leaf CALLS differ from the ones Fable.exe kept: `~vector<CScriptGameResourceObjectScriptedThingBase>`
(ours 50 B, retail 35 B at 0x00CD319B, which calls __destroy_aux) and `map<CCharString,ScriptedThingBase>::operator[]` (ours 216 B,
retail at 0x00CD3D2E). Every quest script is in one retail object (register_scripts.obj); these template copies come from whichever
object the linker kept, and no landed object checked (15 users of these types) emits our two forms, so the 2026-11-24 identical-HEAD-copy debt
rule does not apply. Landing would put two new differing copies in reach of the linker.

**What unblocks it:** the object-grouping build mode, or an owner ruling on copies another object supplied; then the NF436 port.
