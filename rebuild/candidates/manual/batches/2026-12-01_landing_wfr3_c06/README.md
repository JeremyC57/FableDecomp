# wfr3 landing (2026-12-02): closure pool C06, 15 binder rows, 16 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C06/`.

- 15 rows in 13 units (0x004294D1 + 0x0042A33F, 0x00850670 + 0x0085CA40 share units): binder respells that call their targets by the
  PDB names (13 split_fixable -> agree_pdb), and two self respells 0x008F0570 / 0x00A69550 standin -> agree_pdb (FableWin, one PDB).
- 0x009FCD40 standin -> agree_unverified as a side effect: 0x00A69550 no longer shares its made-up ?ForwardToVolumeLevel self, so the
  name is unique. Follow-up: its real name is CVolumeTexture::Swizzle (porter F7).
- Pulled by the verifier: 0x0077D3D0, 0x007FDE70, 0x008100A0 (each retypes a row-local CThing / owner view whose class has an engine
  header, e.g. PBaseDef as CDefPointer<const CDefClassBase> where engine/CThing.h has CDefPointer<const CThingBaseDef>: re-port onto
  the header).
- T3: line nf311 1170 (0x0099B720 in column 2, not answered) pulled and restored.
- Debt: 0x007A6740 0x007C78C0 0x007DFEE0 0x007E1570 0x007E2450 keep HEAD's row-local thing / CTCBase views although the engine headers
  serve (unchanged from HEAD, strict not worse): queue the header port. 0x0099B720 borrows FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
  to make UnassignString protected: header debt.
- Gates: land_all OK, tracker exactly 16 moves (agree_pdb 32,907); purity genuine; multi-target 21 -> 21. 15 derived slot adds not applied.
