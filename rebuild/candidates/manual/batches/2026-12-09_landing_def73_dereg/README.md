# Landing def73_dereg (2026-12-09, account A, agent DEF73)

Two rows. 0x009F03B0 `?RemoveSection@CCodeSectionManager@CodeSections@@QAEXVCCharString@@@Z` -> `?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z`
(Ego_r.pdb and FableWin.pdb); its caller 0x00CB5B90 `??1CScriptInfoManager@@QAE@XZ` keeps its self and calls the real name.
**This corrects def72_ccsim**, which bound the member under the descriptive name RemoveSection.
- Header: engine/CCodeSectionManager.h, add-only `FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION` and `..._GETSECTIONDESC` (the second makes
  CSectionDesc a struct under the opt-in, as the PDBs mangle it, and declares the private GetSectionDesc); PPID.txt. DEF72's `_REMOVESECTION`
  opt-in now has no user and stays (add-only rule).
- Table: 2 deletes, 2 adds (RemoveSection -> DeregisterSection at 009f03b0; made-up `CodeSections::GetSection` -> `?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z`
  at 009f0240). Census: one binder per deleted spelling.
- Tracker: 009f03b0 split_unknown -> agree_pdb; 009f0240 split_unknown -> split_fixable (side effect).
Not a full re-port: the three maps are still walked through row-local tree views in namespace CodeSections, so five made-up table lines stay.
Inferred: that 0x009F03B0 is DeregisterSection rather than another void(CCharString) member (it erases from all three maps; the destructor calls it).
One comment line in the row changed after the agent's full gate pass; the landing gates here ran on the final text.
