#ifndef FABLE_LIBPK_SOUND_POSITION_TRANSFORMS_H
#define FABLE_LIBPK_SOUND_POSITION_TRANSFORMS_H
#include "libpk/SoundPosition.h"

#ifdef FABLE_SOUND_BUILD_VIEW_MATRIX
// 0x00C1BF00: the listener frame: axes right = top x front, top, front as the columns, the translation -axis.position, and its
// inverse.
static void BuildViewMatrix(CMatrix3x4& world_to_listener, CMatrix3x4* listener_to_world, const C3DVector& position,
                            const C3DVector& front, const C3DVector& top)
{
    C3DVector right = top.Cross(front);
    world_to_listener.E32 = 0.0f;
    world_to_listener.E31 = 0.0f;
    world_to_listener.E23 = 0.0f;
    world_to_listener.E21 = 0.0f;
    world_to_listener.E13 = 0.0f;
    world_to_listener.E12 = 0.0f;
    world_to_listener.E43 = 0.0f;
    world_to_listener.E42 = 0.0f;
    world_to_listener.E41 = 0.0f;
    world_to_listener.E11 = 1.0f;
    world_to_listener.E33 = 1.0f;
    world_to_listener.E22 = 1.0f;
    world_to_listener.E11 = right.X; world_to_listener.E12 = top.X; world_to_listener.E13 = front.X;
    world_to_listener.E21 = right.Y; world_to_listener.E22 = top.Y; world_to_listener.E23 = front.Y;
    world_to_listener.E31 = right.Z; world_to_listener.E32 = top.Z; world_to_listener.E33 = front.Z;
    world_to_listener.E41 = -(right.DotProduct(position));
    world_to_listener.E42 = -(top.DotProduct(position));
    world_to_listener.E43 = -(front.DotProduct(position));
    InvertMatrix3x4(listener_to_world, world_to_listener);
}

#endif

#ifdef FABLE_SOUND_TRANSFORM_POINT
// 0x00C1C3F0 (landed): point through a 4x3 matrix.
static C3DVector FABLE_CDECL TransformHelperPoint(const CMatrix3x4& matrix, const C3DVector& point)
{
    C3DVector result;
    result.X = matrix.E31 * point.Z + matrix.E21 * point.Y + matrix.E11 * point.X + matrix.E41;
    result.Y = matrix.E32 * point.Z + matrix.E12 * point.X + matrix.E22 * point.Y + matrix.E42;
    result.Z = matrix.E33 * point.Z + matrix.E13 * point.X + matrix.E23 * point.Y + matrix.E43;
    return result;
}

#endif

#ifdef FABLE_SOUND_MIRROR_POINT
// 0x00C1C330: point through a, depth mirrored to the front (z < 0 -> -z), then through b.
static C3DVector FABLE_CDECL TransformPointThroughMirroredFrame(const CMatrix3x4& a, const CMatrix3x4& b, const C3DVector& point)
{
    float x = a.E31 * point.Z + a.E21 * point.Y + a.E11 * point.X + a.E41;
    float y = a.E32 * point.Z + a.E12 * point.X + a.E22 * point.Y + a.E42;
    float z = a.E33 * point.Z + a.E13 * point.X + a.E23 * point.Y + a.E43;
    if (z < 0.0f)
        z *= -1.0f;
    C3DVector result;
    float rx = b.E21 * y;
    rx += b.E31 * z;
    rx = rx + b.E11 * x + b.E41;
    float ry = b.E22 * y;
    ry += b.E12 * x;
    ry = ry + b.E32 * z + b.E42;
    float rz = b.E23 * y;
    rz += b.E13 * x;
    rz = rz + b.E33 * z + b.E43;
    result.X = rx;
    result.Y = ry;
    result.Z = rz;
    return result;
}
#endif
#endif
