// CVolumeTexture::Uninitialise() -- lets go of the volume texture and clears the object; the last user first waits until the device is done with the texture
// Leaf: ?Uninitialise@CVolumeTexture@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A68060, 85 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: GFGetSystemManager 0x009A4EC0, CRenderManagerCore::WaitWhileResourceIsBusy 0x00A0AA70 (empty in the release build), CVolumeTexture::ReleaseTexture 0x00A67F60.
// Shape: AddRef and Release read the reference count; the system manager is held in a local before the texture is loaded.
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
#define FABLE_RETAIL_CVOLUMETEXTURE_UNINITIALISE
#include "engine/Direct3D9Types.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/Direct3DVolumeTexture9.h"
#include "engine/CVolumeTexture.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"

void CVolumeTexture::Uninitialise()
{
    if (PD3DVolumeTexture) {
        PD3DVolumeTexture->AddRef();
        if (PD3DVolumeTexture->Release() == 1) {
            CSystemManager* system = GFGetSystemManager();
            system->GetDisplayManager()->GetRenderManager().WaitWhileResourceIsBusy(PD3DVolumeTexture, 1.0f);
        }
        ReleaseTexture();
        PData = 0;
        PD3DVolumeTexture = 0;
        ByteLength = 0;
    }
}
