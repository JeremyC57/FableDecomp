// Branch oracle for the combat-multiplier HUD. The companion machine replay calls
// both the optimized production function and the original with the same inputs.
#include <cstdio>
#include <cstddef>
#include <vector>

namespace {
struct Point {
    float x, y;
    Point(float a, float b) : x(a), y(b) {}
    Point Shift(float a, float b) const { return Point(x + a, y + b); }
};

struct Submission {
    unsigned handle, graphic, layer, flags;
    Point position;
    float width, height;
    Submission(unsigned h, unsigned g, unsigned l, unsigned f, const Point& p, float w, float z)
        : handle(h), graphic(g), layer(l), flags(f), position(p), width(w), height(z) {}
};

struct Observation {
    std::vector<Submission> sprites;
    unsigned clears, color, clock_background, component_queries, text;
    float text_scale, angle_start, angle_end;
    bool drawing;
    Point text_position;
    Observation() : clears(0), color(0), clock_background(0), component_queries(0), text(0),
        text_scale(0), angle_start(0), angle_end(0), drawing(false), text_position(0,0) {}
    void Sprite(unsigned graphic, unsigned layer, unsigned flags, const Point& position,
                float width = 0.0f, float height = 0.0f) {
        sprites.push_back(Submission(static_cast<unsigned>(sprites.size()), graphic, layer, flags,
                                     position, width, height));
    }
};

void RunHud(bool alive, bool has_experience, long multiplier, float complete, unsigned locks,
            unsigned frame_height, Observation& out) {
    ++out.clears;
    if (!alive) return;
    ++out.component_queries;
    if (!has_experience || !(complete > 0.0001f || multiplier > 1)) return;
    out.drawing = true;
    Point position(16,20);
    unsigned layer = 75;
    for (unsigned i = 0; i < locks; ++i) {
        out.Sprite(100 + (i < 3 ? i : 3), layer, 0, position);
        position = position.Shift(2,4);
        if (--layer <= 71) layer = 75;
    }
    out.Sprite(100 + locks, 69, 0, position.Shift(6,7));
    out.text = static_cast<unsigned>(multiplier);
    out.text_position = position.Shift(1,2).Shift(3,-1);
    out.text_scale = 0.85f;
    out.color = 0x7dffffffu;
    out.clock_background = 0x7d000000u;
    out.angle_start = complete;
    out.angle_end = complete;
    out.Sprite(208, 70, 2, position.Shift(5,8));
    out.Sprite(210, 68, 0, position.Shift(11,12));
    const Point middle = position.Shift(13,14);
    const float width = 12.0f + 5.0f;
    out.Sprite(211, 71, 2, middle, width, static_cast<float>(frame_height));
    out.Sprite(212, 71, 2, middle.Shift(width, 0));
}

bool Check(bool alive, bool has_component, unsigned lock_count, long value, float portion,
           unsigned height) {
    Observation o;
    RunHud(alive, has_component, value, portion, lock_count, height, o);
    if (o.clears != 1 || o.component_queries != (alive ? 1u : 0u)) return false;
    const bool active = alive && has_component && (value > 1 || portion > 0.0001f);
    if (o.drawing != active) return false;
    if (!active) return o.sprites.empty() && o.text == 0;
    if (o.sprites.size() != lock_count + 5 || o.text != static_cast<unsigned>(value)) return false;
    const float x = 16.0f + 2.0f * lock_count, y = 20.0f + 4.0f * lock_count;
    if (o.text_position.x != x + 4 || o.text_position.y != y + 1 || o.text_scale != 0.85f ||
        o.color != 0x7dffffffu || o.clock_background != 0x7d000000u ||
        o.angle_start != portion || o.angle_end != portion) return false;
    for (unsigned i = 0; i != o.sprites.size(); ++i) {
        const Submission& s = o.sprites[i];
        if (s.handle != i) return false;
        if (i < lock_count) {
            if (s.graphic != 100u + (i > 3 ? 3 : i) || s.layer != 75u - i % 4 ||
                s.position.x != 16 + i * 2 || s.position.y != 20 + i * 4 || s.flags) return false;
        } else {
            const unsigned j = i - lock_count;
            const unsigned graphic[] = {100 + lock_count, 208, 210, 211, 212};
            const unsigned layers[] = {69,70,68,71,71}, flags[] = {0,2,0,2,2};
            const int dx[] = {6,5,11,13,30}, dy[] = {7,8,12,14,14};
            if (s.graphic != graphic[j] || s.layer != layers[j] || s.flags != flags[j] ||
                s.position.x != x + dx[j] || s.position.y != y + dy[j]) return false;
            if (j == 3 && (s.width != 17.0f || s.height != static_cast<float>(height))) return false;
        }
    }
    return true;
}
}

int main() {
    const float portions[] = {-0.25f, 0.0f, 0.0001f, 0.5f};
    const unsigned heights[] = {7u, 0x80000000u};
    for (unsigned alive = 0; alive != 2; ++alive)
        for (unsigned component = 0; component != 2; ++component)
            for (unsigned locks = 0; locks != 9; ++locks)
                for (long multiplier = 1; multiplier != 4; ++multiplier)
                    for (unsigned h = 0; h != 2; ++h)
                        for (unsigned i = 0; i != 4; ++i)
                            if (!Check(alive != 0, component != 0, locks, multiplier, portions[i], heights[h]))
                                return 1;
    std::puts("0064822a_TEST PASS");
    return 0;
}
