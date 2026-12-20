// 009cbb90 CBankFile::Align
// Leaf: ?Align@CBankFile@@QBEKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBB90, oracle length 24 bytes; Ego_r.pdb 0x00B198E0 / FableWin.pdb ?Align@CBankFile@@QBEKK@Z
// (lib_bank_file.obj); Ego_d line 1216, parameter n.
// Retail bytes:  mov ecx,[ecx+98h] ; mov eax,[esp+4] ; lea eax,[ecx+eax-1] ; xor edx,edx ; div ecx ; imul eax,ecx ; ret 4
// Rounds `n` up to the bank's Alignment (+0x98 on engine/CBankFile.h, its static assert). The same body is the header's inline Align
// (FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION, which row 0x009CE370 expands and emits as a pick-any copy); here it is spelt inline on the
// NF72 declaration (FABLE_RETAIL_CBANKFILE_ALIGN) and emitted through the scaffolding helper (rule-3 home change form (a)).
#define FABLE_RETAIL_CBANKFILE_ALIGN
#include "engine/CBankFile.h"
inline unsigned long CBankFile::Align(unsigned long n) const { return (n + Alignment - 1) / Alignment * Alignment; }
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; the address-of form of the rule-3 home change)
typedef unsigned long (CBankFile::*AlignPtr)(unsigned long) const;
template<AlignPtr F> struct CAddressOfAlign { static AlignPtr Get() { return F; } };
template struct CAddressOfAlign<&CBankFile::Align>;
}
