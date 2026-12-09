// 00a3c3b0 behaviour test: C3DAnimationBlendState::SetInterpolate (the row's statements on host stand-ins).
// Stand-ins: shared data is a plain struct, MakeOwnCopyOfData counts calls, CreateInterpolate lerps the base value,
// the skeletal morph is a raw pointer. GFGetInterpolatedValue is the one-expression body the row binds.
// Expected values are computed in main from the fixture inputs, not from the body. C++03; VC7.1 /Od.
#include <stdio.h>
#include <vector>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)

class C3DAnimationStateAlpha
{ public:
    unsigned AnimationIndex;
    float AnimationTime;
    float AlphaWeight;
};

static float GFGetInterpolatedValue(float old_value, float new_value, float weight)
{
    return (new_value - old_value) * weight + old_value;
}

struct MorphPointer
{
    const int* value;
    MorphPointer() : value(0) { }
    bool IsNull() const { return value==0; }
};

struct BlendData
{
    float BaseAnimation;
    std::vector<C3DAnimationStateAlpha> CombinationBlends;
    MorphPointer SkeletalMorph;
};

class C3DAnimationBlendState
{
    BlendData state;
public:
    BlendData* Data;
    unsigned copies;
    C3DAnimationBlendState() : Data(&state), copies(0) { state.BaseAnimation=0.0f; }
    void MakeOwnCopyOfData() { ++copies; }
    float PeekBaseAnimation() const { return Data->BaseAnimation; }
    unsigned long GetCombinationBlendCount() const { return Data->CombinationBlends.size(); }
    const C3DAnimationStateAlpha& PeekCombinationBlend(unsigned long index) const
    { return Data->CombinationBlends[index]; }
    static float CreateInterpolate(float x,float y,float ratio) { return GFGetInterpolatedValue(x,y,ratio); }
    void SetInterpolate(const C3DAnimationBlendState&,const C3DAnimationBlendState&,float);
};

// The row body, statement for statement.
void C3DAnimationBlendState::SetInterpolate(const C3DAnimationBlendState& anim1, const C3DAnimationBlendState& anim2, float weight2)
{
    MakeOwnCopyOfData();
    Data->BaseAnimation = CreateInterpolate(anim1.PeekBaseAnimation(), anim2.PeekBaseAnimation(), weight2);
    unsigned long no_blends = anim1.GetCombinationBlendCount();
    Data->CombinationBlends.resize(no_blends, C3DAnimationStateAlpha());
    for (unsigned long c_blend = 0; c_blend < no_blends; c_blend++) {
        C3DAnimationStateAlpha& dest = Data->CombinationBlends[c_blend];
        const C3DAnimationStateAlpha& blend1 = anim1.PeekCombinationBlend(c_blend);
        const C3DAnimationStateAlpha& blend2 = anim2.PeekCombinationBlend(c_blend);
        dest.AnimationIndex = blend1.AnimationIndex;
        dest.AnimationTime = (GFGetInterpolatedValue(blend1.AnimationTime, blend2.AnimationTime, weight2));
        dest.AlphaWeight = (GFGetInterpolatedValue(blend1.AlphaWeight, blend2.AlphaWeight, weight2));
    }
    if (!anim1.Data->SkeletalMorph.IsNull())
        Data->SkeletalMorph = anim1.Data->SkeletalMorph;
}

int main()
{
    int first_morph = 12, old_morph = 8, second_morph = 16;
    for (unsigned count = 0; count < 13; ++count) {
        for (unsigned scenario = 0; scenario < 6; ++scenario) {
            C3DAnimationBlendState first, second, result;
            first.Data->BaseAnimation = 1.0f;
            second.Data->BaseAnimation = 5.0f;
            result.Data->SkeletalMorph.value = &old_morph;
            first.Data->SkeletalMorph.value = scenario < 3 ? 0 : &first_morph;
            second.Data->SkeletalMorph.value = &second_morph;
            result.Data->CombinationBlends.resize((scenario & 1) ? 16 : 0);
            for (unsigned i = 0; i < count; ++i) {
                C3DAnimationStateAlpha a = { i + 1, float(i) - 1.0f, 0.125f * float(i) };
                C3DAnimationStateAlpha b = { i + 21, float(i) + 7.0f, 0.125f * float(i) + 1.0f };
                first.Data->CombinationBlends.push_back(a);
                second.Data->CombinationBlends.push_back(b);
            }
            const float weight = 0.5f * (scenario % 3);
            result.SetInterpolate(first, second, weight);
            CHECK(result.copies == 1 && result.Data->BaseAnimation == 1.0f + 4.0f * weight);
            CHECK(result.Data->CombinationBlends.size() == count);
            CHECK(result.Data->SkeletalMorph.value == (scenario < 3 ? &old_morph : &first_morph));
            for (unsigned i = 0; i < count; ++i) {
                CHECK(result.Data->CombinationBlends[i].AnimationIndex == i + 1);
                CHECK(result.Data->CombinationBlends[i].AnimationTime == float(i) - 1.0f + 8.0f * weight);
                CHECK(result.Data->CombinationBlends[i].AlphaWeight == 0.125f * float(i) + weight);
                CHECK(first.Data->CombinationBlends[i].AnimationIndex == i + 1);
                CHECK(second.Data->CombinationBlends[i].AnimationIndex == i + 21);
            }
        }
    }
    if (g_fail) { printf("00a3c3b0_TEST FAIL\n"); return 1; }
    printf("00a3c3b0_TEST PASS\n");
    return 0;
}