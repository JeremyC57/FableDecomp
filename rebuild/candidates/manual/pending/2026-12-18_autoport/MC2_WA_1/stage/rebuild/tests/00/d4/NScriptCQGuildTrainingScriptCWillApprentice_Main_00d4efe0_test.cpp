// Behaviour test for CQ_GuildTrainingScript::CWillApprentice::Main (0x00D4EFE0): the chat line follows GlobalWillGrade (0 -> EARLY_COMMENT,
// 7 -> APLUS_COMMENT, else NOT_APLUS_COMMENT); talked to while busy -> EARLY, while another guild test runs -> MULTI_GRADE, else HELLO with
// a yes / no question: yes -> INTRO (+ INTRO_APLUS below an A+), no -> RETURN. On yes the countdown runs until the timer is spent or the
// test is aborted (guild warning, or the hero more than 30 away); an unaborted run grades the will score as the first i in 0..6 with
// GUI_WillGrades[i] <= score (6 when none), plays TEST_END then APLUS_PRIZE (grade 0 below an A+, also clearing the information
// marker), APLUS (grade 0 at an A+) or TEST_A..F (grades 1..6), and raises GlobalWillGrade to 7 - grade when that is higher.
#include <cstdio>
#include <string>
#include <vector>

static const char* const kLetter[] = { "", "CS_GUILD_DEPARTURE_WILL_TEST_A", "CS_GUILD_DEPARTURE_WILL_TEST_B", "CS_GUILD_DEPARTURE_WILL_TEST_C",
    "CS_GUILD_DEPARTURE_WILL_TEST_D", "CS_GUILD_DEPARTURE_WILL_TEST_E", "CS_GUILD_DEPARTURE_WILL_TEST_F" };

struct Apprentice {
    long willGrade; bool busy, otherTest, info; float grades[7];
    std::vector<std::string> said, cutscenes;
    Apprentice() : willGrade(0), busy(false), otherTest(false), info(true)
    { const float g[7] = { 60, 50, 40, 30, 20, 10, 5 }; for (int i = 0; i < 7; ++i) grades[i] = g[i]; }
    const char* Comment() const
    {
        if (willGrade == 0) return "TEXT_QST_028_APPRENTICE_WILL_EARLY_COMMENT";
        if (willGrade != 7) return "TEXT_QST_028_APPRENTICE_WILL_NOT_APLUS_COMMENT";
        return "TEXT_QST_028_APPRENTICE_WILL_APLUS_COMMENT";
    }
    long Grade(long score) const
    {
        long grade = 0;
        for (long i = 0; i < 7; ++i) { grade = i; if (grades[i] <= score) break; }
        return grade;
    }
    void Talk(long answer, long score, bool aborted)
    {
        if (busy) { said.push_back("EARLY"); return; }
        if (otherTest) { said.push_back("MULTI_GRADE"); return; }
        said.push_back("HELLO");
        if (answer != 1) { said.push_back("RETURN"); return; }
        said.push_back("INTRO");
        if (willGrade != 7) said.push_back("INTRO_APLUS");
        if (aborted) return;
        long grade = Grade(score);
        cutscenes.push_back("CS_GUILD_DEPARTURE_WILL_TEST_END");
        if (grade == 0) {
            if (willGrade != 7) { cutscenes.push_back("CS_GUILD_DEPARTURE_WILL_TEST_APLUS_PRIZE"); info = false; }
            else cutscenes.push_back("CS_GUILD_DEPARTURE_WILL_TEST_APLUS");
        } else cutscenes.push_back(kLetter[grade]);
        if (willGrade < 7 - grade) willGrade = 7 - grade;
    }
};

int main()
{
    bool ok = true;
    Apprentice a;
    ok = ok && std::string(a.Comment()) == "TEXT_QST_028_APPRENTICE_WILL_EARLY_COMMENT";
    a.busy = true; a.Talk(1, 0, false); ok = ok && a.said.back() == "EARLY" && a.cutscenes.empty();
    a.busy = false; a.otherTest = true; a.Talk(1, 0, false); ok = ok && a.said.back() == "MULTI_GRADE";
    a.otherTest = false; a.Talk(0, 0, false); ok = ok && a.said.back() == "RETURN" && a.cutscenes.empty();
    a.Talk(1, 99, true); ok = ok && a.said.back() == "INTRO_APLUS" && a.cutscenes.empty() && a.willGrade == 0;
    a.Talk(1, 35, false); ok = ok && a.cutscenes.back() == "CS_GUILD_DEPARTURE_WILL_TEST_C" && a.willGrade == 4;
    ok = ok && std::string(a.Comment()) == "TEXT_QST_028_APPRENTICE_WILL_NOT_APLUS_COMMENT";
    a.Talk(1, 1, false); ok = ok && a.cutscenes.back() == "CS_GUILD_DEPARTURE_WILL_TEST_F" && a.willGrade == 4;
    ok = ok && a.Grade(1) == 6 && a.Grade(5) == 6 && a.Grade(60) == 0;
    a.Talk(1, 70, false); ok = ok && a.cutscenes.back() == "CS_GUILD_DEPARTURE_WILL_TEST_APLUS_PRIZE" && !a.info && a.willGrade == 7;
    a.Talk(1, 70, false); ok = ok && a.said.back() == "INTRO" && a.cutscenes.back() == "CS_GUILD_DEPARTURE_WILL_TEST_APLUS";
    ok = ok && std::string(a.Comment()) == "TEXT_QST_028_APPRENTICE_WILL_APLUS_COMMENT";
    std::printf(ok ? "00d4efe0_TEST PASS\n" : "00d4efe0_TEST FAIL\n");
    return ok ? 0 : 1;
}
