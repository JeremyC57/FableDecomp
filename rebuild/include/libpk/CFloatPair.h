#ifndef FABLE_LIBPK_CFLOATPAIR_H
#define FABLE_LIBPK_CFLOATPAIR_H
struct CFloatPair {
    float X, Y;
    float GetX() const;
    float GetY() const;
#ifdef FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
    void SetX(float);
    void SetY(float);
#ifndef FABLE_RETAIL_AMBIENT_INTERPOLATORS_PASS32
    CFloatPair(float first, float second);
#endif
#endif
#ifdef FABLE_RETAIL_AMBIENT_INTERPOLATORS_PASS32
    // Native 00C46290 and 00C462B0, adjacent to the four-corner constructor and interpolator.
    CFloatPair(float first, float second) : X(first), Y(second) {}
    float Interpolate(float fraction) const { return ((Y - X) * fraction) + X; }
#endif
};
#endif
