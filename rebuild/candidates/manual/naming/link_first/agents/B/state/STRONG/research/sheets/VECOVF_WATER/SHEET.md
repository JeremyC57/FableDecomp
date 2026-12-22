# VECOVF_WATER: vector<CWaterPatchMesh*> growth (home 00BF5DB0)
Nothing was compiled. 2 rows edited; the home is right.
- 00BF5EA0 (`CRetailVector_dword::PushBack_dword_00bf5ea0`) is `std::vector<CWaterPatchMesh*>::push_back`: its only landed caller is 00BF44A0 on GeneralPatches, and the growth call is the home of that element. One-line instantiation, form of the landed 00A17400. Released by account A on 2026-12-22.
- 00BF44A0 CEngineLandscapePatch::RenderForegroundWater: the two vector types become std::vector<CWaterPatchMesh*>; the call of 00BF5FE0 (vector of the 28-byte boxed patch) keeps its present spelling.
- Retail expands push_back twice and calls it the third time. The row fakes that with a second member `push_back_inline`. Try the plain shared header first (inline budget). If all three expand, report it; FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE would stop the first two as well.

STATUS: READY TO TRY (compile 00BF5EA0 and 00BF44A0; the split of the three push_backs is the uncertain point)
