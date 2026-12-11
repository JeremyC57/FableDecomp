# 008E9B70 NCreatureMode::CModeStrafe::AnimUpdate

VC7.1 RTM /O2 /Oy reproduces all 1,705 bytes, 562 instructions and 67 relocation fields. PRIMARY_OPERANDS.tsv records the 34 target addresses. BOUNDARY.tsv records the terminal ret 4 and the alignment before FrameUpdate at 008EA220. The compiler uses ordinary source inlining throughout.

FableWin AnimUpdate at 02AD8730 calls SetUpStrafingAnimation at 02AD87D6. Its 75-byte debug helper at 02AD86D0 reads the parent creature before assigning StrafeAnimName and forwards the same creature to GetAnimDistanceAndIndexFromAnimName. Its parameter and local appear as anim_name and creature in Ego_d. Retail expands the helper at 008E9BC0.

FableWin IsMainAnimFinished at 01D92820 first tests the vector and calls CAnimSet::IsFinished. The latter reads only the Finished bit at 01D92880. This explains both retail sites, the vector and bit at 008E9BA8 and the bit alone at 008E9F6D. FINISHED_ACCESSORS.txt contains both editor bodies. The original IsChargingUpAbility call also accounts for the retail target 0072A860.

The aiming animation initializes both frame values from one frame_to_use. The loading path saves the previous GetFrame result and PullBackAmount, calls SetAsUpdated, supplies the current and last frames, and passes that same current frame to SetFractionComplete. The compiler emits the retail float spill at 008EA137 and reload at 008EA14A. The ordinary block retains the original add_bow_anims and add_charging_anims flags and const animation-entry references.

HEADERS.patch supplies three declarations or inline bodies gated by the shared FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32 macro. The object was rebuilt with these same hunks on the current pass headers. Caller, selectable-owner, linker and behavior checks remain open.
