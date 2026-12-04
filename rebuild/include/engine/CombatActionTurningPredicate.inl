namespace {
bool CTurningAnimCompare::operator()(const CAnimationEntry* a, const CAnimationEntry* b) const
{
    float rotation_a;
    float rotation_b;
    a->GetRotationInAnimation(rotation_a);
    a->GetRotationInAnimation(rotation_b);
    float delta_a = (float)fabs(RotationAngle - rotation_a);
    float delta_b = (float)fabs(RotationAngle - rotation_b);
    if (delta_a < delta_b)
        return true;
    return false;
}

inline float RotationDot(const C2DVector& a, const C2DVector& b)
{
    float dot = a.Y * b.Y;
    dot += a.X * b.X;
    return dot;
}

inline float ClampRotationDot(float value)
{
    return value < -1.0f ? -1.0f : (value > 1.0f ? 1.0f : value);
}

static const float TWO_PI = 6.2831855f;
static const float QUARTER_PI = 0.78539819f;
bool CTurningAnimCompare::operator()(const CAnimationEntry* entry) const
{
    float rotation;
    entry->GetRotationInAnimation(rotation);
    double entryAngle = rotation * (double)TWO_PI;
    C2DVector entryDirection((float)sin(entryAngle), (float)cos(entryAngle));
    double wantedAngle = RotationAngle * (double)TWO_PI;
    C2DVector wantedDirection((float)sin(wantedAngle), (float)cos(wantedAngle));
    float dot = ClampRotationDot(RotationDot(wantedDirection, entryDirection));
    if (dot > cos(static_cast<double>(QUARTER_PI)))
        return true;
    return false;
}
}
