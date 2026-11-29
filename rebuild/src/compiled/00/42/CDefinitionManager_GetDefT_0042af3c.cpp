// CDefinitionManager::GetDef<CThingBaseDef>(long index, CDefPointer<const CThingBaseDef>* out) const -- GetPDefFromGlobalIndex @ 0x009AD9E0 returns the def pointer through the hidden pointer homed in the dead key slot; on a hit the out pointer is reassigned (old def released, new one addref'd) and the temporary released; true, else false; frame-pointer size TU
// Leaf: ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042AF3C, oracle length 98 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebp ; mov ebp,esp ; cmp dword ptr [index],0 ; jle F ; push [index] ; lea eax,[index] ; push eax ; call GetPDefFromGlobalIndex ; mov eax,[def] ; test eax,eax ; je F ; push esi ; mov esi,[out] ; mov ecx,[esi] ; cmp ecx,eax ; je K ; test ecx,ecx ; je A ; dec dword ptr [ecx+4] ; jne Z ; mov eax,[ecx] ; call [eax+4] ; Z: and dword ptr [esi],0 ; mov eax,[def] ; A: test eax,eax ; mov [esi],eax ; je R ; inc dword ptr [eax+4] ; mov eax,[def] ; K: mov ecx,eax ; add eax,4 ; dec dword ptr [eax] ; cmp dword ptr [eax],0 ; jne R ; mov eax,[ecx] ; call [eax+4] ; R: mov al,1 ; pop esi ; jmp X ; F: xor al,al ; X: pop ebp ; ret 8
// Definition lookup into a counted def pointer: GetPDefFromGlobalIndex @ 0x009AD9E0 returns a CDefPointer by
// value through the hidden pointer, which VC homes in the dead key argument slot; the
// temporary is re-read from that slot at every use. A null def fails (the false path sits at
// the end: the success branch is the `if` body). Otherwise `out = def` is inlined -- unless
// the out pointer already holds the def, its old def is released through CDefBase::Release
// (`this` in ecx, `dec [ecx+4] ; jne`, virtual slot 1 destroys at zero) and nulled, the new one
// stored and addref'd -- and the temporary's destructor releases the def through the
// ref-count base's two inline accessors (decrement, then test the count): the adjusted base
// pointer is materialised once for both (`add eax,4`), the stored value is forwarded to the
// test (re-read in the size TU: `dec [eax] ; cmp [eax],0`) and the def is kept in ecx for the virtual call. Frame pointer and size optimisation from the TU's pragmas. The manifest
// label names one instantiation: GetDef<CThingBaseDef> (Leaf and Identity lines). One of 13 bodies of this shape.
// Identity (NF360, 2026-11-24; was the made-up self ?GetDef_0042af3c@CDefinitionManager@@QAE_NJAAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z):
//   FableWin.pdb ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z; the reloc_bindings line
//   witnessed by the landed caller 0x007CBDC0 binds that symbol at 0x0042AF3C (FableWin UI-TU COMDAT order GetDef<CThingBaseDef> then
//   GetSubDef<CObjectAugmentationsDef> = 0x0042AF3C / 0x0042AF9E). Respelled in place on the local model in the strong explicit-specialization
//   form 0x0042B040 uses (then no shared-header port: NF356). The out pointer is the PDB's CDefPointer<const CThingBaseDef>*; the local model's
//   CDefPointer<T> holds the same CDefBase* for every T, so the inlined assignment is the model's CDefPointer<const CDefClassBase> one,
//   reached through the out pointer (the model has no converting assignment; the emitted inline set stays the landed one).

// Header port (HP2, 2026-11-29; T3 nf349 0x0042AF3C, R3 debt of Codex row 0x00850A80): the strong explicit specialization this row
//   defined from its local model clashed (LNK4006 / LNK2005) with the pick-any COMDAT every includer of the shared size body emits for
//   the same instance (Codex 0x00850A80's copy is EQ here). The row now takes the shared engine/CDefinitionManager.h body under
//   FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY (the same statements; that opt-in sets this row's two size pragmas
//   around the `inline` specialization) and takes its address in an anonymous-namespace helper, so it emits the one pick-any COMDAT
//   too (GOTCHAS nf86 / nf88 / nf135; the R3 form HP1 landed). The header copies replace the local model's inline COMDATs (NF356).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThingBaseDef.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GetDef<CThingBaseDef> so this object emits it out of line as a
// pick-any COMDAT (retail 0x0042AF3C is that out-of-line copy). Internal to this TU; never called.
bool (CDefinitionManager::* ReferenceGetDefCThingBaseDef())(long, CDefPointer<const CThingBaseDef>*) const
{
    return &CDefinitionManager::GetDef<CThingBaseDef>;
}
}
