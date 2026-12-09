# Landing def70_tag2 (2026-12-09, account A, agent DEF70)

Header ports of three rows onto engine/CTCCreatureGroupTag.h (DEF68's debt): 0x008138E0 (GetTagger, now on the header's std::map member with
the STLport const find, bound at 0x00812790), 0x00934100, and 0x00934120 (OnActivate, a full re-port from row-local models onto the shared AI /
mode-manager / group-tag headers; its slot-31 call is `CTCCreatureGroup::ActivateMember`). Selves, bytes, tables and headers are unchanged;
strict grade moves from HEADER_POLICY to RELOCATION_MATCH on all three. No tracker move.

Left open: tests still model the old bodies; the two made-up find lines at 0x00812790 belong to other rows (witnesses 0x00812E20, 0x00812F70).
Inferred: ActivateMember by the header's virtual order and the +0x7C slot offset; whether retail wrote `PTCGroupTag->` or `GetTCGroupTag().` was not tested.
