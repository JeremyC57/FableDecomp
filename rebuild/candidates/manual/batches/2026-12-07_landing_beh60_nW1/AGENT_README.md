# BEH60 run nW1 (batch form, R56-2): new tier-1 0x00902466 CAIStateGroup_WorkAtSchool::Alloc and 0x0090248A CAIStateGroup_TellStory::Alloc (lands AFTER rW1)
| address | self (Ego_r + FableWin) | size | inlined ctor | vftable |
|---|---|---|---|---|
| 0x00902466 | ?Alloc@CAIStateGroup_WorkAtSchool@@SIPAVCAIStateGroupBase@@XZ | 0x14 | R1 implicit: ??0CAIStateGroupBase 0x008FD255 + vptr | 0x0128BC08 |
| 0x0090248A | ?Alloc@CAIStateGroup_TellStory@@SIPAVCAIStateGroupBase@@XZ | 0x14 | R1 implicit (WorkAtSchool's inlined): ??0CAIStateGroupBase + vptr | 0x0128BC44 |
- Header: engine/CAIStateGroup_WorkAtSchool.h (HEADERS/), add-only FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_VIRTUAL_MODEL inside the existing _INITSTATEGROUP opt-in of the
  polymorphic FABLE_RETAIL_WORKATSCHOOL_MOVE branch: the overrides InitCreaturePosition / OnReplace / IsRunnable / Update (protected virtual, both PDBs). Retail's own
  overrides, not R59-1 debt. hdrcheck2: default and every macro =same; includer proof 6 / 6 SAME.
- Known model debt (pre-existing, not added here): the MOVE branch derives CAIStateGroupBase directly; Ego_r's base is CAIStateGroup_WorkBase<CAIStateGroupBase>
  (no members, no own virtuals: same bytes and slots). Two new rows now sit on that branch: open re-port line in NAME_FIXES.tsv (model, not bytes).
- TellStory has no engine header: declared in its row over the WorkAtSchool header (overrides IsRunnable 0x00942D40, Update 0x00942EE0, protected).
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS 2 / 2, no WARN. relocsym2 OK; objcheck9 bad 0 of 2 (with rW1's self).
- vtgate2 with rW1 applied: GATE2 OK (TellStory's object also carries WorkAtSchool's table, OK). At HEAD only slot 3 (the rW1 spelling) is BAD.
- pk_all: NEQ 0. symeq: ??0WorkAtSchool = 0x008FFCC2, ??0TellStory = 0x008FFCF0, ??1CAIStateGroupBase = 0x008FD288.
- Link (evidence/LINK_R52.txt): LNK2005 on ??0WorkAtSchool vs 0x008FFCC2 (both rows) and ??0TellStory vs 0x008FFCF0: Option S, every Alloc and ctor in FableWin
  ai_brain_tables.obj (evidence/OPTION_S_fablewin.tsv). The two new rows link with each other (pick-any).
- Tracker + witness on HEAD + rW1 + nW1: moves = rW1's 1 only; 3 / 3 RELOCATION_MATCH; 0 missing pairs. Derived: 7 proposed, 2 ??_E skipped.
