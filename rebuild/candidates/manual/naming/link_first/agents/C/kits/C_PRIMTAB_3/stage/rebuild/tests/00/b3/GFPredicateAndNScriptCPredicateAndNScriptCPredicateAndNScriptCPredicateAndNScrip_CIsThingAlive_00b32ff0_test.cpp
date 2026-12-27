// CEnginePrimitiveRenderer::AddRepeatedZSprite 0x00B32FF0: the call goes to the manager at +0x298, with the description, and its handle comes back
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_ADDREPEATEDZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_CLASS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include <stdio.h>
#include <string.h>
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}

static const void* g_manager;
static const void* g_desc;
static int g_calls;
static unsigned long g_object[64];                   // stands for the primitive that the handle holds; its count at +4 stays above one

CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedZSprites::AddRepeatedZSprite(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc)
{
    g_manager = this; g_desc = &desc; ++g_calls;
    CEnginePrimitiveHandle handle;
    void* object = g_object;
    memcpy((unsigned char*)&handle + 4, &object, sizeof(object));   // Data
    return handle;
}

int main()
{
    static unsigned char renderer[0x1000], manager[0x100], desc[0x100];
    void* m = manager; g_object[1] = 100;
    memcpy(renderer + 0x298, &m, sizeof(m));
    CEnginePrimitiveHandle handle = ((CEnginePrimitiveRenderer*)renderer)->AddRepeatedZSprite(*(const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc*)desc);
    void* held; memcpy(&held, (unsigned char*)&handle + 4, sizeof(held));
    bool ok = g_calls == 1 && g_manager == manager && g_desc == desc && held == g_object;
    if (ok) { printf("PARITY_OK_B32FF0\n"); return 0; }
    printf("FAIL calls=%d\n", g_calls);
    return 1;
}
