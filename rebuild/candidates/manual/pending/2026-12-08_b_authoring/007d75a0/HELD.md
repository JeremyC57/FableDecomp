# HELD (owner, 2026-12-08): 0x007D75A0 CTCTavernGameCardPairs::GetRandomCard

**Owner decision:** "hold these with a note explaining the issue". Held until the build mode that compiles rows in retail's object
grouping and order exists (EXTRA_RULES "2026-11-24 owner decision: a build mode..."; its Gate 0 failed twice on 2026-11-24, so no working form yet).

**The row itself is exact:** RELOCATION_MATCH 465 on stock headers, strict vland PASS with no warnings, behaviour test PASS (B12A; source and
evidence in `BLOCKED.md`).

**Why it cannot land:** the leaf stores the CCardDef vtable, whose slot 0 is the compiler-generated deleting destructor `??_GCCardDef`. Our
object emits it as 54 bytes; Fable.exe has a 28-byte size-mode copy at 0x004EC0D4. The implicit `??_G` is built in the optimisation mode of
the first function that uses the implicit constructor -- here GetRandomCard, a speed-mode function -- so retail's own
tc_tavern_game_card_pairs.obj made the same 54-byte copy, and the linker kept the 28-byte copy from another object (tc_register.obj,
Ego_r 0x00468E77). No row spelling changes that (measured: optimize("s") around the class or at the row end does nothing; GetRandomCard in size
mode is DIFFER(223v465)). No landed object emits the 54-byte copy, so the 2026-11-24 identical-HEAD-copy debt rule does not apply: landing it
would add a new differing copy the linker could pick.

**What unblocks it:** compiling it with its object mates in retail's grouping (so the size-mode copy from tc_register.obj is the one in the
link), or an owner ruling that a copy retail's own object also made may land as debt.
