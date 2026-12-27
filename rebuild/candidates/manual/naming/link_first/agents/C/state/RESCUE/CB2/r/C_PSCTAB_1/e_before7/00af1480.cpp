// NParticleEngine::CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer<CParticleEmitter>&, bool) -- create and start loading the emitter data on first use; hand out its emitter template (building it first if needed) once the data has finished loading, or after forcing the load to complete when asked to; false when the template is not available yet
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF1480, length 204 bytes (manifest label correct).
// Callees: operator new @ 0x00BFEA1A (0x30 bytes), CResource::CResource @ 0x009FBEC0 (the inlined CEmitterData
//          constructor stores vtable 0x0129F354 = NParticleEngine::CParticleEmitterInfo::CEmitterData),
//          CEmitterData::BeginLoading @ 0x00AF1360, BuildEmitterTemplate @ 0x00AF12A0 (x2),
//          CBankFileAsyncData::IsFinished @ 0x009D54E0, WaitUntilFinished @ 0x009D5B60,
//          CCountedPointer<CParticleEmitter>::operator= @ 0x00AE96E0 (x2; labelled
//          "CCountedPointer<CDiskFileWin32>::operator=", a byte-twin), the data's virtual slot 1 (Destroy).
// Layout: the info's first word is an intrusive pointer to its CEmitterData (a CResource: reference count at +4,
// slot 1 destroys); CEmitterData = CResource (0x1c) + FileData (counted pointer, +0x1c) + EmitterTemplate
// (counted pointer, +0x24) + Owner (+0x2c), as the landed BeginLoading 0x00AF1360.
// Shape: assigning a raw pointer to the intrusive pointer releases the old object (Destroy at the last
// reference, then null) and stores the new one without an extra reference; BeginLoading runs on the new
// object directly. A template that already exists skips the "has the file finished" test.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_CPARTICLEEMITTERINFO_GETEMITTERTEMPLATE
#include "engine/CBankFileAsyncData.h"
#include "engine/NParticleEngine_CParticleEmitterInfo.h"

namespace NParticleEngine {

bool CParticleEmitterInfo::GetEmitterTemplate(CCountedPointer<CParticleEmitter>& out, bool forceLoad)
{
    if (Data.IsNull()) {
        CEmitterData* data = new CEmitterData(*this);
        Data.Reset(data);
        data->BeginLoading();
    }
    if (!Data.IsNull()) {
        if (Data->EmitterTemplate.Data != 0 || (Data->FileData.Data != 0 && Data->FileData->IsFinished())) {
            if (Data->EmitterTemplate.Data == 0)
                Data->BuildEmitterTemplate();
            out = Data->EmitterTemplate;
            return true;
        }
    }
    if (forceLoad) {
        Data->FileData->WaitUntilFinished();
        Data->BuildEmitterTemplate();
        out = Data->EmitterTemplate;
        return true;
    }
    return false;
}
}