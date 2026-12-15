// CSalOpenAL::ALGetProcAddress(unsigned char* name) -- resolve an OpenAL entry point through alGetProcAddress: on first use fetch the module's alGetProcAddress export (and, when the platform routes through it, re-resolve it through itself), then look the requested name up
// Leaf: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D740, 78 bytes, thiscall, ret 4.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z (an SDK header inline emitted as a
//   COMDAT in SalOpenAL.obj and five more objects): the same instruction sequence as retail over the row length (evidence SDKCMP.txt);
//   the SDK callers' relocations name the same symbol at the matching retail call sites (landed 0x00C71870, queue line dec1103). It is
//   the only SDK member that pushes "alGetProcAddress" 0x012B877C and caches into the resolver slot +0xE8. No PDB set names it. Was the
//   stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z on a row-local platform model (NFB32 run gpa); landed rows already bind the
//   address under this spelling (reloc_bindings witness 0x00C71870), the stand-in line stays for the unported callers.
// Callees: kernel32 GetProcAddress (IAT 0x0143FE44) on the module handle +4, then the resolved alGetProcAddress (cdecl).
// Shape: the router flag +0x104 is read before the first store (`mov cl ; test cl ; mov [esi+0E8h],eax ; je`); the second resolution
//   calls the value just fetched (`call eax`) and overwrites the member.
// Model: engine/CSalOpenAL.h (B's header, unchanged: it declares the member and defines it inline only under
//   FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31, which this row leaves off), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
// Owner port (advisor kit r16, RULINGS A4.2 / g52 HEAD_DUPLICATES): this row was the strong out-of-line definition (opt-in the class-body declaration) of a
//   CSalOpenAL inline that 2 to 12 landed audio rows also emit pick-any, a link-level duplicate (R-LNK2005-HEADER). It now takes the
//   header's in-class body under the opt-ins those emitters use, and a scaffolding helper takes the member's address so this object
//   emits the same pick-any COMDAT as every includer (the nf86 / nf88 form). The bytes are the same.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
#define FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef void* (CSalOpenAL::*ALGetProcAddressPtr)(unsigned char*);
ALGetProcAddressPtr AddressOfALGetProcAddress() { return &CSalOpenAL::ALGetProcAddress; }
}
