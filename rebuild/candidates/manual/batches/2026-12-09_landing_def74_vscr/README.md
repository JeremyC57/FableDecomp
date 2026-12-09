# Landing def74_vscr (2026-12-09, account A, agent DEF74)

Naming-queue run, ten rows, data respells only: nine made-up spellings of the two globals at 0x013961E8 / 0x013961F0 (g_VirtualWidth,
g_virtualScreenWidth, g_VirtualScreenWidth, g_ProgressScreenWidth, g_DeprecatedScreenWidth_013961e8 and the Height twins) become
`?VIRTUAL_SCREEN_WIDTH@@3NA` / `?VIRTUAL_SCREEN_HEIGHT@@3NA` (both PDBs). Eight queue lines go from partial to closed.
- Table: 9 deletes, 0 adds. Census as in glob1. Tracker: 013961e8, 013961f0 split_fixable -> agree_pdb.
Inherited from HEAD: one NEQ pick-any copy (GFAYToVY in 009e2240). Flag: 0069e980 keeps `g_RenderFrame_013b7d70`; the queue says GRenderFrame
but the table also binds `?GWorldFrame@@3KA` at that address (two candidate names, unresolved).
