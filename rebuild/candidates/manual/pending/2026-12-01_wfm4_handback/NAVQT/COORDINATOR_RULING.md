# Coordinator ruling (2026-12-02): NAVQT

R-WFM4-6. An `#pragma inline_depth(N)` ... `#pragma inline_depth()` pair around one `#include` may land, as recorded debt, when all three hold:
- it carries an `// Inline-budget:` line that names the retail behaviour;
- it is reset right after the include;
- the header's own emitted copies still read EQ.

Here the ??0CNavQuadTreeNode copy reads EQ at 0x00A7A570.

This differs from OPIN's blocker. OPIN's size pragma was what made a header class's copy read EQ at all, whereas inline_depth is the budget pragma that landed rows already use under `Inline-budget:`.

Recorded as D-NAVQT-7, with follow-up F-NAVQT-8 to move it into a header opt-in. The 0x00A78E20 standalone test is recorded as D-NAVQT-8.
