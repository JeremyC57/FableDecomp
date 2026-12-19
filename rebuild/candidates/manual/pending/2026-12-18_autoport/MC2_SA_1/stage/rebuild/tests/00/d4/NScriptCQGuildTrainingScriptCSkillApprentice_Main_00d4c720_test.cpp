// Behaviour test for CQ_GuildTrainingScript::CSkillApprentice::Main (0x00D4C720): the chat line follows GlobalSkillGrade (0 -> EARLY_COMMENT,
// 7 -> APLUS_COMMENT, else NOT_APLUS_COMMENT); talked to while busy -> EARLY, while another guild test runs -> TEST_ALREADY, else HELLO and
// a yes / no question: yes -> TIME_LIMIT_APLUS (below an A+) then TIME_LIMIT, no -> RETURN. On yes the countdown runs until the timer is
// spent or the test is aborted (guild warning, or the hero leaving the archery ring: the ring-out line only the first time); each frame a
// score above the best raises the best (shown on the score counter, the retail quirk) and marks a new best; an unaborted run grades the
// score as the first i in 0..6 with GUI_SkillGrades[i] <= score (6 when none), plays TEST_END, TEST_HIGH on a new best, then APLUS_PRIZE
// (grade 0 below an A+, also clearing the information marker), APLUS (grade 0 at an A+) or TEST_A..F (grades 1..6), and raises
// GlobalSkillGrade to 7 - grade when that is higher.
#include <cstdio>
#include <string>
#include <vector>

static const char* const kLetter[] = { "", "CS_GUILD_DEPARTURE_SKILL_TEST_A", "CS_GUILD_DEPARTURE_SKILL_TEST_B", "CS_GUILD_DEPARTURE_SKILL_TEST_C",
    "CS_GUILD_DEPARTURE_SKILL_TEST_D", "CS_GUILD_DEPARTURE_SKILL_TEST_E", "CS_GUILD_DEPARTURE_SKILL_TEST_F" };

struct Apprentice {
    long skillGrade, best, scoreShown, bestShown; bool busy, otherTest, info, playerNotWarned; float grades[7];
    std::vector<std::string> said, cutscenes;
    Apprentice() : skillGrade(0), best(0), scoreShown(-1), bestShown(-1), busy(false), otherTest(false), info(true), playerNotWarned(true)
    { const float g[7] = { 60, 50, 40, 30, 20, 10, 5 }; for (int i = 0; i < 7; ++i) grades[i] = g[i]; }
    const char* Comment() const
    {
        if (skillGrade == 0) return "TEXT_QST_028_APPRENTICE_SKILL_EARLY_COMMENT";
        if (skillGrade != 7) return "TEXT_QST_028_APPRENTICE_SKILL_NOT_APLUS_COMMENT";
        return "TEXT_QST_028_APPRENTICE_SKILL_APLUS_COMMENT";
    }
    long Grade(long score) const
    {
        long grade = 0;
        for (long i = 0; i < 7; ++i) { grade = i; if (grades[i] <= (float)score) break; }
        return grade;
    }
    // frames: the score after each frame; ringOutAt: frame index the hero leaves the ring (-1 never)
    void Talk(long answer, const std::vector<long>& frames, long ringOutAt)
    {
        if (busy) { said.push_back("EARLY"); return; }
        if (otherTest) { said.push_back("TEST_ALREADY"); return; }
        said.push_back("HELLO");
        if (answer != 1) { said.push_back("RETURN"); return; }
        if (skillGrade != 7) said.push_back("TIME_LIMIT_APLUS");
        said.push_back("TIME_LIMIT");
        bestShown = best;
        bool aborted = false, newBest = false; long score = 0;
        for (size_t f = 0; f < frames.size() && !aborted; ++f) {
            score = frames[f];
            if (score > best) { newBest = true; best = score; scoreShown = best; }
            scoreShown = score;
            if ((long)f == ringOutAt) {
                if (playerNotWarned) { playerNotWarned = false; said.push_back("RING_OUT"); }
                aborted = true;
            }
        }
        if (aborted) return;
        long grade = Grade(score);
        cutscenes.push_back("CS_GUILD_DEPARTURE_SKILL_TEST_END");
        if (newBest) cutscenes.push_back("CS_GUILD_DEPARTURE_SKILL_TEST_HIGH");
        if (grade == 0) {
            if (skillGrade != 7) { cutscenes.push_back("CS_GUILD_DEPARTURE_SKILL_TEST_APLUS_PRIZE"); info = false; }
            else cutscenes.push_back("CS_GUILD_DEPARTURE_SKILL_TEST_APLUS");
        } else cutscenes.push_back(kLetter[grade]);
        if (skillGrade < 7 - grade) skillGrade = 7 - grade;
    }
};

int main()
{
    bool ok = true;
    Apprentice a;
    std::vector<long> none, low, mid, top;
    low.push_back(1); mid.push_back(20); mid.push_back(35); top.push_back(70);
    ok = ok && std::string(a.Comment()) == "TEXT_QST_028_APPRENTICE_SKILL_EARLY_COMMENT";
    a.busy = true; a.Talk(1, mid, -1); ok = ok && a.said.back() == "EARLY" && a.cutscenes.empty();
    a.busy = false; a.otherTest = true; a.Talk(1, mid, -1); ok = ok && a.said.back() == "TEST_ALREADY";
    a.otherTest = false; a.Talk(0, mid, -1); ok = ok && a.said.back() == "RETURN" && a.cutscenes.empty();
    a.Talk(1, mid, 0); ok = ok && a.said.back() == "RING_OUT" && a.cutscenes.empty() && a.skillGrade == 0 && a.best == 20;
    a.Talk(1, mid, 1); ok = ok && a.said.back() == "TIME_LIMIT" && a.cutscenes.empty() && a.best == 35;   // warned only once
    a.best = 0; a.Talk(1, mid, -1);
    ok = ok && a.cutscenes.size() == 3 && a.cutscenes[1] == "CS_GUILD_DEPARTURE_SKILL_TEST_HIGH" && a.cutscenes.back() == "CS_GUILD_DEPARTURE_SKILL_TEST_C" && a.skillGrade == 4;
    ok = ok && std::string(a.Comment()) == "TEXT_QST_028_APPRENTICE_SKILL_NOT_APLUS_COMMENT";
    a.Talk(1, low, -1); ok = ok && a.cutscenes.back() == "CS_GUILD_DEPARTURE_SKILL_TEST_F" && a.cutscenes[a.cutscenes.size() - 2] == "CS_GUILD_DEPARTURE_SKILL_TEST_END" && a.skillGrade == 4;
    ok = ok && a.Grade(1) == 6 && a.Grade(5) == 6 && a.Grade(60) == 0;
    a.Talk(1, top, -1); ok = ok && a.cutscenes.back() == "CS_GUILD_DEPARTURE_SKILL_TEST_APLUS_PRIZE" && !a.info && a.skillGrade == 7 && a.best == 70;
    a.Talk(1, top, -1); ok = ok && a.said.back() == "TIME_LIMIT" && a.said[a.said.size() - 2] == "HELLO" && a.cutscenes.back() == "CS_GUILD_DEPARTURE_SKILL_TEST_APLUS";
    ok = ok && a.cutscenes[a.cutscenes.size() - 2] == "CS_GUILD_DEPARTURE_SKILL_TEST_END";   // no new best at 70 again
    ok = ok && std::string(a.Comment()) == "TEXT_QST_028_APPRENTICE_SKILL_APLUS_COMMENT";
    std::printf(ok ? "00d4c720_TEST PASS\n" : "00d4c720_TEST FAIL\n");
    return ok ? 0 : 1;
}
