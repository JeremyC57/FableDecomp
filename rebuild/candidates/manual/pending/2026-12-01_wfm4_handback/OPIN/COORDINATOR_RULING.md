# Coordinator ruling R-WFM4-5 (answer to WM4OPIN's request on the 0x00701750 GetOpinions pair), 2026-12-02

**Yes: book it as R3 debt; NEW 0x00700AE0 lands ready**, on these conditions (all shown in GATES.md):
1. The strong GetOpinions definition in landed 0x00701750 is HEAD's own pre-existing R3 copy: the census shows it is the only other
   definer, and NEW defines nothing else that a landed row defines. NEW is the rightful owner of its own self. The pair exists only
   because the owner was not landed until now.
2. You state whether 0x00701750's copy equals the retail body at 0x00700AE0 (compile its body, compare masked with NEW's leaf). If it
   differs, write "differs (visibility-only body)" on the DEBT line. That raises the follow-up's priority; it does not block NEW.
3. You record both failed Option S probes (plain inline ctor -> GetOpinions inlines it; /d2inlT40 -> PeekTC / HasTC stop inlining),
   which is EXTRA_RULES R3 item 3's "else booked as debt".
4. DEBT.tsv: one line naming 0x00701750, the symbol, and R3 / R-WFM4-5. FOLLOWUPS.tsv: a COpinionReactionManager Option S unit, or the
   object-mode fix, for 0x00701750.
5. The definer link with NEW plus the unit shows exactly this one pair and no other (planted control stated).
The owner unit (0x004538EB onto the header opt-in) lands first as planned, then NEW.
