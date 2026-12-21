// Leaf: ?TransferOut_00cdcc00@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z
// Name: TransferOut_00cdcc00 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (TransferOut) says what the body does. descriptive_names.tsv basis generated:link-only:template=CPersistContext_TransferableComponent::TransferOut; later evidence replaces it.
//   The body is an instance of CPersistContext_TransferableComponent<T>::TransferOut (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00cdcbe0 agree_pdb CPersistContext_TransferableComponent<enum EGameflowPosition>.
//   The class token CTransferableLong_009e2560 is a pre-existing stand-in, kept because renaming it would move other symbols.
// CTransferableLong_009e2560::vfunc_0(CPersistContext*, long) -- copies the target dword into a local and hands it to the __fastcall helper 0x009E2560
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDCC00, oracle length 30 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ecx ; mov eax,[ecx+0x4] ; mov ecx,[eax] ; lea edx,[esp] ; mov [esp],ecx ; mov ecx,[esp+8] ; push edx ; mov edx,[esp+10h] ; call TransferOut ; pop ecx ; ret 8
// Persist write hook of a four-byte transferable component: the dword behind the target
// pointer at +0x4 is copied into a stack local whose address goes to the __fastcall helper
// @ 0x009E2560 (context in ecx, the dword second parameter in edx, &local on the stack).
// The manifest label (`CPersistContext_TransferableComponent::vfunc_0`) is propagated; the
// class is named by the helper. One of 15 bodies of this shape.
class CPersistContext;
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOut_009e2560`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"

struct CTransferableLong_009e2560 {
    virtual void v00();
    long* m_pValue;                        // +0x4
    virtual void TransferOut_00cdcc00(CPersistContext* context, long name);
};

void CTransferableLong_009e2560::TransferOut_00cdcc00(CPersistContext* context, long name)
{
    long value = *m_pValue;
    CPersistTraitsSLONG::TransferOut(*context, *(CCharString*)name, value);
}