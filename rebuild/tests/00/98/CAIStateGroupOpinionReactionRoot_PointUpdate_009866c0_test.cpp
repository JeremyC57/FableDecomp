// Behaviour test for CAIStateGroup_OpinionReactionRoot::PointUpdate @ 0x009866C0: face, search a friend in a box of half-size
// (long)POINT_CALL_FRIEND_DISTANCE, pick the animation by the search result, speak, then perform it.
#include <cstdio>
#include <cstring>
struct Root { bool faceOk; bool friendNearby; int speak; int act; const char* anim; long box[4]; int steps;
  bool Update(float x, float y, float dist) {
    if (!faceOk) return false;
    long cx = (long)x, cy = (long)y, h = (long)dist; box[0] = cx - h; box[1] = cy - h; box[2] = cx + h; box[3] = cy + h;
    anim = friendNearby ? "ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND" : "ST_OPINION_NEUTRAL_POINT_AT";
    steps++; if (speak != 2) return false;
    steps++; return act == 2; } };
int main()
{
    Root a = { true, true, 2, 2, 0, {0}, 0 }, b = { true, false, 2, 1, 0, {0}, 0 }, c = { true, true, 1, 2, 0, {0}, 0 }, d = { false, true, 2, 2, 0, {0}, 0 };
    bool ra = a.Update(10.7f, -3.2f, 5.0f), rb = b.Update(0, 0, 5.0f), rc = c.Update(0, 0, 5.0f), rd = d.Update(0, 0, 5.0f);
    bool ok = ra && a.box[0] == 5 && a.box[1] == -8 && a.box[2] == 15 && a.box[3] == 2 && std::strstr(a.anim, "CALLING_FRIEND") && !rb &&
              std::strcmp(b.anim, "ST_OPINION_NEUTRAL_POINT_AT") == 0 && b.steps == 2 && !rc && c.steps == 1 && !rd && d.steps == 0;
    if (!ok) { std::printf("009866c0_TEST FAIL\n"); return 1; }
    std::printf("009866c0_TEST PASS\n");
    return 0;
}