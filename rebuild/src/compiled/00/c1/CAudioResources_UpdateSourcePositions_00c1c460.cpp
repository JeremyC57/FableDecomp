// Leaf: ?UpdateSourcePositions@CAudioResources@@QAEXXZ
// Flags: /EHsc /Gr /d2inlT1
// The original object calls C3DVector::Copy at 00C1C5B2.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_BODY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_CODA_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE
#include "libpk/SoundPosition.h"
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"

#define FABLE_SOUND_BUILD_VIEW_MATRIX
#define FABLE_SOUND_TRANSFORM_POINT
#define FABLE_SOUND_MIRROR_POINT
#include "libpk/SoundPositionTransforms.h"

void CAudioResources::UpdateSourcePositions()
{
    if (SourcePositionsEnabled) {
        CSoundEventManager* manager = PManager;
        if (manager->HemisphereMirroringEnabled) {
            C3DVector position = SwapYZ(manager->ListenerPosition);
            C3DVector front = SwapYZ(manager->ListenerFront);
            C3DVector top = SwapYZ(manager->ListenerTop);
            CMatrix3x4 listener_to_world;
            CMatrix3x4 world_to_listener;
            BuildViewMatrix(world_to_listener, &listener_to_world, position, front, top);
            PKCProtectionInstance lock(&g_soundLock);
            for (unsigned long i = 0; ; ++i) {
                unsigned long count = PManager->m_events.Playbacks.m_count;
                if (i >= count)
                    break;
                CCodaPlayback* slot = PManager->m_events.Playbacks.Get(i);
                if (slot->PEvent && slot->PEvent->PPlayingData && slot->m_b3D) {
                    CSoundPosition event_position = slot->PEvent->PositionHolder.GetValue();
                    C3DVector listener_space;
                    C3DVector source = SwapYZ(event_position.Position);
                    if (event_position.Relative)
                        listener_space = TransformHelperPoint(listener_to_world, source);
                    else
                        listener_space = TransformPointThroughMirroredFrame(world_to_listener, listener_to_world, source);
                    CVECTOR coda_position;
                    coda_position = listener_space.Copy();
                    CODA_3DSourceSetPosition(slot->m_pSource, &coda_position);
                }
            }
        }
    }
    CODA_Commit();
}
