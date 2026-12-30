// NGraphicAppearance::CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const -- notes for this frame whether one of the drawn primitives was seen
// Leaf: ?UpdateRenderedLastFrameFlag@CTCGraphicAppearance@NGraphicAppearance@@IBEXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004BC620, 69 bytes.
// Callees: CWorld::GetFrame 0x0049D870, CEnginePersistentPrimitiveBase::WasRendered (slot 4).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_WASRENDERED
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CPrimitive.h"
#include "engine/CWorld.h"

namespace NGraphicAppearance {

void CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const
{
    FrameUpdatedWasRenderedFlag = CWorld::GetFrame();
    if (PrimitivesDrawn) {
        for (std::list<CPrimitive>::const_iterator it = Primitives.begin(); it != Primitives.end(); ++it) {
            if ((*it).PrimitiveHandle.WasRendered()) {
                RenderedLastFrame = true;
                return;
            }
        }
    }
    RenderedLastFrame = false;
}

}
