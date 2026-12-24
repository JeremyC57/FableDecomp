// CBaseClassNonCopyable::CBaseClassNonCopyable() -- protected default constructor: install the CBaseClassNonCopyable vtable and return this
// Leaf: ??0CBaseClassNonCopyable@@IAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099A2F0, 9 bytes, thiscall: `mov eax,ecx ; mov [eax],0129A7C4h ; ret`.
// Identity: the stored vtable 0x0129A7C4 is CBaseClassNonCopyable's (rebuild/manifest/rtti-vtables.tsv; slot 0 =
//   0x0099A470); Ego_r.pdb's name set has `??0CBaseClassNonCopyable@@IAE@XZ` (protected) and the protected virtual
//   destructor `??1CBaseClassNonCopyable@@MAE@XZ`. 364 call sites: every non-copyable engine object's constructor
//   runs it first.
// Fix (sweep2 1g): the landed text modelled a `class CBase` with no `// Leaf:` line, so grading fell back to the only
//   function in the object; the model now names the real class, access and leaf.
// Unit: the functions of CBaseClass, CBaseClassNonCopyable, CInitBaseClass and CBaseObject stand together at 0x0099A2D0..0x0099A4D0, in one file in both PDBs. They expand
//   each other's bodies (the constructors CBaseClass's, the destructors CBaseClass's, Uninitialise and ClearIntelligentPointers), so they are written here in one file;
//   sixteen rows only include it. ~CBaseClass 0x0099A2E0 and ~CBaseClassNonCopyable 0x0099A300 have files of their own (pick-any copies).
// Copies (GEN5, 2026-12-22): on the shared header classes. This unit emits the vftable 0x0129A7C4 and with it the deleting destructor; retail's (0x0099A470) expands both
//   destructors, so they are inline here. The base constructor is expanded in place (one vftable store is left).
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CINITBASECLASS_INITIALISE
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CInitBaseClass.h"
#include "engine/CBaseObject.h"
#include "engine/CBaseObjectPointer.h"

extern unsigned long GNoInitClassesInitialised;           // 0x013BCA14
extern unsigned long GNoInitClassesInstantiated;          // 0x013BCA18

CBaseClass::CBaseClass()                                  // 0x0099A2D0
{
}

inline CBaseClassNonCopyable::~CBaseClassNonCopyable() { }

CBaseClassNonCopyable::CBaseClassNonCopyable()
{
}

CInitBaseClass::CInitBaseClass()                         // 0x0099A310
    : Valid(false)
{
    ++GNoInitClassesInstantiated;
}

bool CInitBaseClass::IsValid() const                      // 0x0099A330
{
    return Valid;
}

void CInitBaseClass::Validate() const                     // 0x0099A340
{
}

bool CInitBaseClass::Initialise()                         // 0x0099A350
{
    Valid = true;
    return true;
}

void CInitBaseClass::Uninitialise()                       // 0x0099A360
{
    if (Valid == true) {
        --GNoInitClassesInitialised;
        Valid = false;
    }
}

CInitBaseClass::~CInitBaseClass()                         // 0x0099A410
{
    Uninitialise();
}

CBaseObject::CBaseObject()                                // 0x0099A380
    : IntelligentPointer(0)
{
}

CBaseObject::CBaseObject(const CBaseObject& other)        // 0x0099A390
    : IntelligentPointer(0)
{
}

CBaseObject& CBaseObject::operator=(const CBaseObject& other)   // 0x0099A3B0
{
    return *this;
}

void CBaseObject::ClearIntelligentPointers()              // 0x0099A3C0
{
    if (IntelligentPointer) {
        IntelligentPointer->object = 0;
        if (IntelligentPointer->refcount == 0)
            delete IntelligentPointer;
        IntelligentPointer = 0;
    }
}

void CBaseObject::Validate() const                        // 0x0099A400
{
}

CBaseObject::~CBaseObject()                               // 0x0099A430
{
    ClearIntelligentPointers();
}
