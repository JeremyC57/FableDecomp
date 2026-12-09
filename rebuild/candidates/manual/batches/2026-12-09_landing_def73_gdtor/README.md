# Landing def73_gdtor (2026-12-09, account A, agent DEF73)

Two rows take scalar-deleting-destructor selves: 0x004A8380 -> `??_GCAtmosProcess@@QAEPAXI@Z` and 0x004A83A0 -> `??_GCScriptInfoManager@@QAEPAXI@Z`
(their leaves were stand-ins with no self_symbols line; two lines inserted). No table or header change. Tracker: both standin -> agree_pdb.
**One PDB**: both names are in FableWin.pdb only. Census over the 1,148 landed sources naming either class: only 0x004A9B50 / 0x004A9B70 emit a
copy, both EQ to retail.
