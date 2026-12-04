namespace {
class CTurningAnimCompare {
public:
    typedef const CAnimationEntry* argument_type;
    explicit CTurningAnimCompare(float angle) : RotationAngle(angle) {}
    float RotationAngle;
    bool operator()(const CAnimationEntry*, const CAnimationEntry*) const;
    bool operator()(const CAnimationEntry*) const;
};
}
