# SORT_COMPOSITE: std::sort of CVectorMap<long,CCompositeSurfaceInfo> (home 00BEF5C0)
Nothing was compiled. The home and its binder 00BECBA0 are right; the two other callers are mislabelled rows. A released 00BEF810 on 2026-12-22; 00BEF9A0 stays with A (its kit LF23_CVM_1).
- 00BEF810 (self CGuiVarTransferBool::TransferToGui) is `CVectorMap<long,CCompositeSurfaceInfo,CKeyPairCompareLess<..> >::Sort()`: begin/end in ecx/edx, the Compare byte +0Ch pushed, sort called, Dirty +0Dh cleared.
- 00BEF9A0 (self CTCVillage::OnInitialActivate) is `::Update()` of the same map: the same with a test of Dirty first.
- Sources: Ego_r.pdb / FableWin.pdb have Sort / Update of CVectorMap; the callee is the sort of this element only; landed twins 00829950 / 00829970 are the same bodies in one-line form (their old names were the same two wrong labels).
## Edit (1 row; 00BEF9A0 is not in this kit)
- 00BEF810 becomes the explicit member instantiation of Sort on engine/CVectorMap.h with FABLE_RETAIL_STLP_SORT_FASTCALL + FABLE_RETAIL_CVECTORMAP_SORT and engine/CCompositeSurfaceInfo.h (its class needs FABLE_RETAIL_PASS22_STATIC_MESH_RENDER).
- Sort is a public member of the class (QAE in the landed twins).
- Neither row has a landed caller and neither calls the other, so the two kits are independent. The right self of 00BEF9A0 is `?Update@` + the class text of 00BEF810's new self + `@@QAEXXZ`, for A.

STATUS: READY TO TRY (compile 00BEF810; 00BEF9A0 is done by account A)
