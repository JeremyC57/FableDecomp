# WH3B F570-1 (wfh3) notes

- The item is landable as unit UNITS/wh3b_f570_1 (one row, 0x00717D40), and every gate is in its README.md. The header hunk is add-only:
  8 lines in engine/CSubtitledMessage.h under the new FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR.
- The row defines PASS29 / SUBTITLED_MESSAGE_PASS29 / PASS30 (NF570's screened set) plus the new macro. With PASS30 the destructor comes
  from the PASS30 block. The opt-in's `#ifndef PASS30` destructor arm serves includers without PASS30; a VC7.1 probe of both arms is in
  evidence/probe_ctor_dtor_arms.txt.
- Tracker: 004cdb70 and 004d1db0 split_fixable -> agree_pdb (Ego_r + FableWin), agree_pdb +2. 0x0071A5C0 stays split_unknown: the
  CSubtitledMessageArray -> CArray<CSubtitledMessage> vector-instance port is a separate item (T3 nf302).
- Probe budget: one design, compiled once, which passed the first time. Nothing is held.
- Tools: tools/ (copied from the wfh2 F571-3 folder and repointed). tools_unused/ holds the copies that read git refs or carried another
  item's content; none of those ran.
- relabel.tsv: empty (the catalog name stays NTCScriptedControl::CActionTalkToThing::CActionTalkToThing).
