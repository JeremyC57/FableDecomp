// CDisplayManager::CalculateD3DPresentationInterval(const CPresentationIntervalDesc&) -- the Direct3D interval for a wished VSync count
// Leaf: ?CalculateD3DPresentationInterval@CDisplayManager@@AAEIABVCPresentationIntervalDesc@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BE2D0. Name: FableWin.pdb and Ego_r.pdb.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_CREATEDEVICE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTEXTURE
#include "engine/CDisplayManager.h"
unsigned int CDisplayManager::CalculateD3DPresentationInterval(const CPresentationIntervalDesc& desc)
{
    if (!desc.PresentImmediate) {
        switch (desc.VSyncCount) {
        case 0:
        case 1:
            return 0x00000001;                                   // D3DPRESENT_INTERVAL_ONE
        case 2:
            return 0x00000002;                                   // D3DPRESENT_INTERVAL_TWO
        case 3:
            return 0x00000004;                                   // D3DPRESENT_INTERVAL_THREE
        case 4:
            return 0x00000008;                                   // D3DPRESENT_INTERVAL_FOUR
        }
    }
    return 0x80000000;                                           // D3DPRESENT_INTERVAL_IMMEDIATE
}
