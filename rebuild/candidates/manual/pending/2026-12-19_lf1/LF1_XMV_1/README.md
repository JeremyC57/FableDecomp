# LF1_XMV_1: CXMVPlayer's two static text-layout setters get their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_XMV_1.tsv`, `logs/edits.patch`). Built at 47483580e4. Gated at 47483580e4: `KIT_LF1_XMV_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x009BC890 `?SetLeftAlignText@CXMVPlayer@@SIX_N@Z` (was `?SetLeftAlignText@@YIX_N@Z`), 0x009BC8A0 `?SetNoHangulWordWrap@CXMVPlayer@@SIX_N@Z` (was `?SetLeftAlignText@@YIX_N@Z`).

**Headers.** No header change: the setters are declared in rebuild/include/engine/CXMVPlayer.h (FABLE_RETAIL_CXMVPLAYER_TEXTLAYOUT_SETTERS).


**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x009BC890 (`_global::SetLeftAlignText` -> `CXMVPlayer::SetLeftAlignText`), 0x009BC8A0 (`_global::SetLeftAlignText` -> `CXMVPlayer::SetNoHangulWordWrap`).

**Link items cleared (2).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 009bc890 split_fixable -> agree_pdb; 009bc8a0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CXMVPlayer's two static text-layout setters get their PDB names, 2 rows, 2 tracker moves (LF1 kit LF1_XMV_1)`
- Body: `Link-first group 1: 0x009BC890 / 0x009BC8A0 both defined ?SetLeftAlignText@@YIX_N@Z; they now define the Ego_r/FableWin static setters CXMVPlayer::SetLeftAlignText / SetNoHangulWordWrap. The written flags keep their landed data stand-ins g_flag_013ca7ea / g_flag_013ca7eb (PDB names ?LeftAlignText@CXMVPlayer@@0_NA / ?NoHangulWordWrap@CXMVPlayer@@0_NA, Ego_d carved, for a later data kit). Built at 47483580e4: 2 moves expected (split_fixable -> agree_pdb).`
