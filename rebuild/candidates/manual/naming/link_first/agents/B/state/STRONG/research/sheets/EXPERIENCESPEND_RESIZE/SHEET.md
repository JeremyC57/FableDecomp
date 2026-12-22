# EXPERIENCESPEND_RESIZE: std::vector<CTCInventoryExperience::ExperienceSpendInfo>::resize, both overloads

## Names
- 00579ef5 ?resize@?$vector@UExperienceSpendInfo@CTCInventoryExperience@@V?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@@std@@QAEXIABUExperienceSpendInfo@CTCInventoryExperience@@@Z. The callees 005798a3 (erase) and 00579b3c (_M_fill_insert) are landed under this element type, and the only outside caller is CTCInventoryExperience::OnCreate 0057713f on its three vectors. The one-argument overload is in Ego_r.pdb and FableWin.pdb (?resize@..@QAEXI@Z). Only 00579ef5 is in the 586 list: claim 00579f8a.
- 00579f8a ?resize@?$vector@UExperienceSpendInfo@CTCInventoryExperience@@V?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@@std@@QAEXI@Z. The callees 005798a3 (erase) and 00579b3c (_M_fill_insert) are landed under this element type, and the only outside caller is CTCInventoryExperience::OnCreate 0057713f on its three vectors. The one-argument overload is in Ego_r.pdb and FableWin.pdb (?resize@..@QAEXI@Z). Only 00579ef5 is in the 586 list: claim 00579f8a.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00579ef5 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPERIENCESPEND_RESIZE/src/00579ef5.cpp): STLport form on the real element type; new self.
- 00579f8a (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPERIENCESPEND_RESIZE/src/00579f8a.cpp): the one-argument overload, `resize(n, _Tp())`; new self.
- 0057713f (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPERIENCESPEND_RESIZE/src/0057713f.cpp): the three members are std::vector<ExperienceSpendInfo> of the shared header (recipe of landed 00651904).

## Settled: do not decide again
- The pragma stands after the header include in 0057713f: the file is a size TU.

## Read or inferred
- Read: all three rows, both callees, retail bytes.

STATUS: READY TO TRY (compile all three; 0057713f takes the shared vector class)
