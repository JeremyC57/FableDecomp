// Leaf: ??_GCEngineWeatherSettings@@UAEPAXI@Z
// CEngineWeatherSettings::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over CBase_0099a300::~CBase_0099a300, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B50BE0, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CEngineWeatherSettings::`vftable' ; call CBase_0099a300::~CBase_0099a300 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CEngineWeatherSettings() {}`: installs this
// class's vtable (0x012A2424, rtti-vtables.tsv), runs the base destructor @ 0x0099A300 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 9 bodies of this shape.
// Copies (GEN5, 2026-12-22): CBaseClassNonCopyable is the shared header class now. Its constructor is out of line (0x0099A2F0), as in retail, so this unit no longer emits a vftable
//   of that base with a copy of its deleting destructor (0x0099A470) that calls the destructor where retail expands it.
#include "engine/CBaseClassNonCopyable.h"

struct CEngineWeatherSettings : CBaseClassNonCopyable {
    CEngineWeatherSettings();                  // 0x00B50FB0
    virtual ~CEngineWeatherSettings() { }
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
// Fidelity: scaffolding, not retail. The class's inline destructor stores its vftable, which makes VC7.1 emit the table and this row's leaf; the constructor (0x00B50FB0) is only declared here.
void DestroyOne(CEngineWeatherSettings* object)
{
    object->CEngineWeatherSettings::~CEngineWeatherSettings();
}
}
