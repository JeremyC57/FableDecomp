#include <cassert>
#include <cstdio>

namespace {

enum Event { SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, ClearIncrease,
             OpenFade, CloseFade, UpdateFade, KillDefault, KillIncrease, CreateDefault, CreateIncrease };
struct Box { float left, top, right, bottom; };

struct Fixture {
    Fixture() : alive(true), paused(false), drawing(false), previous(-1), previous_max(-1),
                stamina(30), maximum(60), starting_max(60), opening(false), open(false),
                active(false), default_effect(false), increase_effect(false), segments(3), count(0) {}

    bool alive, paused, drawing;
    long previous, previous_max, stamina, maximum, starting_max;
    bool opening, open, active, default_effect, increase_effect;
    int segments, count;
    Event events[16];
    int sprite_handles[4];
    Box sprites[4];

    void Record(Event event) { events[count++] = event; }
    void Sprite(Event event, int handle, float x, float y, float width, float height) {
        sprite_handles[event] = handle;
        Box& box = sprites[event];
        box.left = x;
        box.top = y;
        box.right = x + width;
        box.bottom = y + height;
        Record(event);
    }

    void Draw() {
        if (!alive)
            return;
        drawing = true;
        if (previous == -1) {
            previous = stamina;
            previous_max = maximum;
        }
        float fraction = (float)stamina / maximum;
        float middle_width = (100.0f - 10.0f) * ((float)maximum / starting_max);
        Sprite(SubmitBackground, 0, 12.0f, 28.0f, 0.0f, 0.0f);
        Sprite(SubmitMiddle, 2, 14.0f, 29.0f, middle_width, 8.0f);
        Sprite(SubmitRight, 3, 14.0f + middle_width, 29.0f, 0.0f, 0.0f);
        Sprite(SubmitFill, 4, 15.0f, 30.0f, (1.0f + middle_width) * fraction, 6.0f);
        if (!paused) {
            if (previous_max != maximum) {
                Record(ClearIncrease);
                segments = 0;
            }
            if (previous < stamina) {
                Record(OpenFade);
                opening = true;
                active = true;
            } else {
                Record(CloseFade);
                opening = false;
            }
            Record(UpdateFade);
            previous = stamina;
            previous_max = maximum;
            if (opening || open) {
                if (default_effect) {
                    Record(KillDefault);
                    default_effect = false;
                }
                if (!increase_effect) {
                    Record(CreateIncrease);
                    increase_effect = true;
                }
            } else if (!active && increase_effect) {
                Record(KillIncrease);
                increase_effect = false;
            }
        }
        if (!default_effect && !increase_effect) {
            Record(CreateDefault);
            default_effect = true;
        }
    }
};

template <unsigned int Count> void Check(Fixture& fixture, const Event (&expected)[Count])
{
    fixture.Draw();
    assert(fixture.count == static_cast<int>(Count));
    for (unsigned int i = 0; i != Count; ++i)
        assert(fixture.events[i] == expected[i]);
}

} // namespace

int main()
{
    const Event sprites[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill};
    const Event paused_default[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, CreateDefault};
    const Event stable[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, CloseFade, UpdateFade};
    const Event first[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, CloseFade, UpdateFade, CreateDefault};
    const Event gained[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, ClearIncrease,
                            OpenFade, UpdateFade, KillDefault, CreateIncrease};
    const Event gained_existing[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, OpenFade, UpdateFade};
    const Event closed[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, CloseFade, UpdateFade,
                             KillIncrease, CreateDefault};
    const Event closed_has_default[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, CloseFade,
                                         UpdateFade, KillIncrease};
    const Event open_has_default[] = {SubmitBackground, SubmitMiddle, SubmitRight, SubmitFill, CloseFade,
                                      UpdateFade, KillDefault};

    Fixture dead;
    dead.alive = false;
    dead.Draw();
    assert(dead.count == 0);
    assert(!dead.drawing && dead.previous == -1);

    Fixture initial;
    Check(initial, first);
    assert(initial.drawing && initial.default_effect && !initial.increase_effect);
    assert(initial.previous == 30 && initial.previous_max == 60 && initial.segments == 3);
    assert(initial.sprite_handles[0] == 0 && initial.sprite_handles[1] == 2);
    assert(initial.sprite_handles[2] == 3 && initial.sprite_handles[3] == 4);
    assert(initial.sprites[SubmitBackground].left == 12.0f && initial.sprites[SubmitBackground].top == 28.0f);
    assert(initial.sprites[SubmitMiddle].right == 104.0f && initial.sprites[SubmitMiddle].bottom == 37.0f);
    assert(initial.sprites[SubmitRight].left == initial.sprites[SubmitMiddle].right);
    assert(initial.sprites[SubmitFill].right == 60.5f && initial.sprites[SubmitFill].bottom == 36.0f);

    Fixture paused;
    paused.paused = true;
    paused.previous = 20;
    paused.previous_max = 50;
    Check(paused, paused_default);
    assert(paused.previous == 20 && paused.previous_max == 50 && paused.segments == 3);
    paused.count = 0;
    Check(paused, sprites);
    paused.count = 0;
    paused.default_effect = false;
    paused.increase_effect = true;
    Check(paused, sprites);
    assert(paused.increase_effect && !paused.default_effect);

    Fixture growth;
    growth.previous = 15;
    growth.previous_max = 50;
    growth.default_effect = true;
    growth.maximum = 120;
    Check(growth, gained);
    assert(growth.segments == 0 && growth.previous_max == 120);
    assert(growth.increase_effect && !growth.default_effect);
    assert(growth.sprites[SubmitRight].left == 194.0f && growth.sprites[SubmitFill].right == 60.25f);
    growth.count = 0;
    growth.stamina = 31;
    Check(growth, gained_existing);

    growth.count = 0;
    growth.stamina = 10;
    Check(growth, stable);
    assert(growth.increase_effect && !growth.default_effect && growth.previous == 10);

    growth.count = 0;
    growth.active = false;
    Check(growth, closed);
    assert(growth.default_effect && !growth.increase_effect);

    growth.count = 0;
    growth.increase_effect = true;
    Check(growth, closed_has_default);

    growth.count = 0;
    growth.increase_effect = true;
    growth.open = true;
    growth.active = true;
    Check(growth, open_has_default);
    assert(growth.increase_effect && !growth.default_effect);

    std::printf("0064ccb3_TEST PASS\n");
    return 0;
}
