// NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::`scalar deleting destructor'(unsigned int flags) -- the implicit
//   destructor inline (eh vector destructor iterator over skeleton_object[4] with ~CCharString, then ~CEntityScriptBase out of line), then
//   free this when bit 0 is set
// Leaf: ??_GCSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DC3EA0, 50 bytes, `ret 4`; built without /EHsc like the landed rows of this script TU.
// Model (NF434): engine/CQ_OpeningGraveyardSecretPassageScript.h's nested CSecretPassageSkeleton (Ego_r.pdb layout at retail offsets, 0x34;
//   skeleton_object +0x20) on the shared engine/CEntityScriptBase.h, replacing the local models (a local CScriptBase whose in-class
//   virtual bodies emitted pick-any copies of CScriptBase::RegisterMain / Main / Init / OnPersist, and a local CEntityScriptBase).
//   The destructor is compiler-generated (FableWin.pdb), so the ??_G copy this TU emits with the vftable is the leaf.
// Emission: the PDB constructor (header opt-in FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS) is defined inline here and
//   expanded by an anonymous-namespace helper. VC7.1 still emits an unreferenced out-of-line ??0CSecretPassageSkeleton copy (HEAD emitted
//   the same name as a strong local-model definition; retail has none: the skeleton Alloc expands it).
// TU: VC7.1 writes the function beside the class table; the file of 0x00DC3DF0 emits both and is included with no code of its own.
#include "../src/compiled/00/dc/NScriptCQOpeningGraveyardSecretPassageScriptCSecretPassageSkeleton_CSecretPassageSkeleton_00dc3df0.cpp"
