// CTCCameraPointScripted::CTCCameraPointScripted(CThing&) -- CTCCameraPointDefinitionBase(thing), the scripted camera-point vtable, StartPos zeroed, ThingUID / PAT / TransitionTime zeroed and the three "set" flags cleared
// Leaf: ??0CTCCameraPointScripted@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: both constructors take CThing& as the PDBs spell them.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075CC60, length 66 bytes (+ int3 padding). Manifest label "CTCHeroCentre::
// CTCHeroCentre" is propagated; vtable 0x01269C84 = CTCCameraPointScripted (rtti-vtables.tsv).
// Callees: CTCCameraPointDefinitionBase::CTCCameraPointDefinitionBase(CThing&) @ 0x0075C180 (stores vtable 0x01269B04; manifest
// "CTCOpinionSource" is propagated).
// Shape: Ego_r.pdb layout (0x88 bytes): StartPos +0x40, EndPos +0x4c, LookPos +0x58, LookPosEnd +0x64 (C3DVector, default
// constructor does nothing), ThingUID +0x70 (unsigned __int64), PAT +0x78, TransitionTime +0x7c, LookDirSet / StartPosSet /
// EndPosSet +0x80..+0x82. Only StartPos is explicitly built from (0,0,0) -- the other three vectors are left untouched, which
// is why the zero stores skip +0x4c..+0x6c. One `xor eax,eax` feeds every dword and byte store, all after the vtable store.
// Unit: it also makes the deleting destructor 0x0075F290, a row of its own that includes this file.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CTOR
#include "engine/CTCCameraPointScripted.h"

CTCCameraPointScripted::CTCCameraPointScripted(CThing& thing)
    : CTCCameraPointDefinitionBase(thing), StartPos(0.0f, 0.0f, 0.0f), ThingUID(0), PAT((EEditorPointAcquisionType)0),
      TransitionTime(0.0f), LookDirSet(false), StartPosSet(false), EndPosSet(false)
{
}