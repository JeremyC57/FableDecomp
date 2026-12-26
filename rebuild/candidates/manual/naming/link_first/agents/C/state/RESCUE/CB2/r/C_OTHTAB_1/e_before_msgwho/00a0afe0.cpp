// CRenderManagerCore::CRenderManagerCore(CDisplayManager& displayManager, unsigned long initFlags) -- the render state base, then no texture is selected
// Leaf: ??0CRenderManagerCore@@QAE@AAVCDisplayManager@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0AFE0. The constructor and the destructor stand next to each other in retail and in both PDBs. The constructor expands CSystemFont's
//   (0x00A0A8F0) for the member at +0x3A4C, so this file holds that one too; the rows 0x00A0A8F0, 0x00A0B060 and 0x00A0B590 (the deleting destructor) only include it.
// Class tables 0x0129C9A4 (CRenderManagerCore, 1 slot) and 0x0129C998 (CSystemFont, 2 slots). CSystemFont's destructor is made by the compiler.
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_SYSTEMFONT
#define FABLE_RETAIL_CRENDERMANAGERCORE_SCREENPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT
#include "engine/CRenderManagerCore.h"

CSystemFont::CSystemFont()                                // 0x00A0A8F0
{
}

CRenderManagerCore::CRenderManagerCore(CDisplayManager& displayManager, unsigned long initFlags)
    : CRenderStateManager(initFlags)
    , DisplayManager(&displayManager)
{
    for (long i = 0; i < 8; ++i)
        CurrentlySelectedTextures[i] = 0;
}

CRenderManagerCore::~CRenderManagerCore()                 // 0x00A0B060
{
    if (SystemFont.IsValid())
        SystemFont.Uninitialise();
}
