# 0092f310 CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase -- B12B run 12

State: DIFFER(1945v1945), 9 grades this run, best $W/v/v4.cpp (v5 = same 13 hunks; differ/0092f310.cpp = v5).
fg hunk count 13, of which ~9 are fake REL zero-immediate hunks (ours-side `mov ecx,0` / `push 0` reloc slots).
Real residue: register / scheduling ties only, size and layout equal:
  - by-value CCharString arg copy: 0x0092F580 retail edx ours eax; 0x0092F755 retail eax ours edx
  - begin-load `mov ecx,[edi]` before the pushes in ours, after in retail, both std::find calls (0x0092F5EE, 0x0092F67B); lea ecx vs lea edx
  - talk PeekTC (inlined, HasTC bit 0x8000 + map find 0x004365B0): retail `mov edx,[esp+30h]; mov eax,[edx+4]` and key `lea ecx,[esp+48h]` before `lea esi,[eax+44h]`; ours eax/ecx and key lea after
  - 0x0092F725 `xor edx,edx` vs ours `xor eax,eax`
  Consistent eax/edx swap at several independent sites -> probably one IL-order / temp-count difference upstream, not a local spelling.

What moved it (2009 -> 1945v1945):
  1. FableWin 0x02B583E0 structure: for-scope macro `if (false) {} else for` on both loops, add_category flag + one push_back,
     `if (!found)` second lookup with "_1_5", tail `if (phrases) { ... return phrase > 0; } return false;` with release ASSERT dead arms.
  2. Existing per-TU opt-ins FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ / _TEXT_EQ (retail expands both string compares) -- needs an `// Inline-budget:` marker line.
  3. FABLE_RETAIL_STLP_FIND_NOINLINE_BODY (visible noinline __find homes the empty tag on a live arg slot, fixed the tag slot + byte slots).
Inert (13 hunks each): one-arg PeekTC (v5), FableWin HasTC+GetTC head (v6b), three include-order permutations (v7-v9).
Untried (first): explicit-temp v implicit-conversion audit of every CCharString argument (0x00524290 lesson: an explicit CCharString("...") temp made c2 load the object pointer before building the temp and swapped registers); then __iterator_category-style find tag spelling (needs a nested fable_algorithm.h opt-in), `creature` local at the talk site,
  assert arms in the head (FableWin asserts the village-member GetTC), CCharString("") temp order, bracket lever.

Naming / binding notes for the coordinator:
  - 0x004FAEE0 landed as CTCTalk GetDialogueVoice, reloc_bindings also binds `?GetBankHandle@CTCText@@` (ICF fold) -> RELOC_NAME warn expected.
  - 0x004B8FF0 bound as non-template `?__find@@YIPAVCCharString@@...` / `?FindString@@...`; our template instance mangles differently -> RELOC_NAME warn; pick-any check of the __find COMDAT body vs 0x004B8FF0 still to do.
  - 0x00414EA0 has stand-in names (`@sub_A@4`).
Markers: `// Inline-budget:` (FORCEINLINE_EQ / TEXT_EQ opt-ins), Grade line 2.
