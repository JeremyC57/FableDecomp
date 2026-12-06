# BEH2 b16: NScript::CTestQuestCard1Script::WaitForBoasts in the in-class form (2026-12-06, Account A)

0x00EEF510, retail a lone `ret`: MATCH strict, test passing. FableWin.pdb ?WaitForBoasts@CTestQuestCard1Script@NScript@@QAEXXZ (one PDB, used as proven).
In-class per the coordinator ruling (FableWin defines level-script members in the class .hpp: SCRIPT_ALLOC_FORM evidence), through
engine/CTestQuestCard1Script.h `FABLE_RETAIL_CTESTQUESTCARD1SCRIPT_WAITFORBOASTS_INCLASS`: the opt-in arm defines the body, the `#else`
arm is the unchanged default declaration (a wrap, not a pure add; default output unchanged). Its 2 landed includers regrade
RELOCATION_MATCH PASS. The row emits the member through an anonymous-namespace address-taking helper (AUTH30 R2 scaffolding).
