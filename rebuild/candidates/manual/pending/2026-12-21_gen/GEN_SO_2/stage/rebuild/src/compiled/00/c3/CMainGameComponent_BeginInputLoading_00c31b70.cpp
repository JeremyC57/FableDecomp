// Leaf: ?ForwardWithConstant_00c31b70@CMainGameComponent@@QAEXPAX@Z
// Name: ForwardWithConstant_00c31b70 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardWithConstant) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?BeginInputLoading@CMainGameComponent@@QAEXPAX@Z was a shared catalog label, also
//   defined at 0x00C31B60, 0x00C31B80. Callers resolve through the alias table: they keep their spelling (?Serialise@CPKSerialiseParser_00c3b850@@QAE_NAAG@Z; ?TransferShort@CArchive@X_00c3b970@@QAE_NAAG@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): map proposal ?BeginInputLoading@CMainGameComponent@@IAEXABVCWid is given to 4 addresses (at most one is right) and no binder proves it here: cheaper edit unless evidence turns up. Evidence seen: pdb-set proposal ?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z | pdb-set proposal ?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z | class token CMainGameComponent on ?BeginInputLoading@CMainGameComponent@@QAEXPAX@Z.
//   The class token CMainGameComponent is a pre-existing stand-in, kept because renaming it would move other symbols.
extern void __stdcall bil_helper(void* p, int n);
class CMainGameComponent { public: void ForwardWithConstant_00c31b70(void* a); };
void CMainGameComponent::ForwardWithConstant_00c31b70(void* a){ bil_helper(a, 2); }