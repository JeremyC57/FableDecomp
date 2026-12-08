// Behaviour test for 0x009BBCC0 CPersistContext::TransferSubComponentLoadText: every `<name>.<sub>;` command is transferred from its own
// sub-text (defaults on only until the first transfer), blanked out of the cleaned string (newlines kept), and scanning stops at a
// `<name>` not followed by '.'; with no command and defaults never applied, one transfer from empty text with defaults on.
// Self-contained model of the row's logic.
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
struct Comp { bool applied; std::vector<std::string> texts; std::vector<bool> defaults; };
static void Transfer(Comp& c, const std::string& sub, bool use_defaults) { c.texts.push_back(sub); c.defaults.push_back(use_defaults); }
static bool IsIdent(char ch) { return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_'; }
static void TransferSubComponentLoadText(std::string& text, const char* name, Comp& comp)
{
    bool found_something = false;
    size_t name_length = strlen(name);
    size_t pos = 0;
    for (;;) {
        size_t at = text.find(name, pos);
        while (at != std::string::npos && ((at > 0 && IsIdent(text[at - 1])) || IsIdent(text[at + name_length]) ))
            at = text.find(name, at + 1);
        if (at == std::string::npos) break;
        found_something = true;
        size_t sub_text_start = at + name_length, text_start = at, text_end = text_start;
        size_t semi = text.find(';', sub_text_start);
        if (semi != std::string::npos) text_end = semi + 1;
        pos = sub_text_start;
        if (text[pos] != '.') break;
        ++pos;
        size_t until = text.find(';', pos);
        std::string sub = text.substr(pos, until == std::string::npos ? std::string::npos : until + 1 - pos);
        pos = until == std::string::npos ? text.size() : until + 1;
        Transfer(comp, sub, !comp.applied);
        comp.applied = true;
        for (size_t i = text_start; i < text_end; ++i) if (text[i] != '\n') text[i] = ' ';
    }
    if (!found_something && !comp.applied) { Transfer(comp, "", true); comp.applied = true; }
}
static int fails;
static void check(bool c, const char* what) { if (!c) { ++fails; printf("FAIL %s\n", what); } }
int main()
{
    std::string t = "A.x=\n1;\nB.y=2;\nA.z=3;";
    Comp a = { false };
    TransferSubComponentLoadText(t, "A", a);
    check(a.texts.size() == 2 && a.texts[0] == "x=\n1;" && a.texts[1] == "z=3;", "two commands transferred");
    check(a.defaults[0] && !a.defaults[1] && a.applied, "defaults only first time");
    check(t == "    \n  \nB.y=2;\n      ", "commands blanked, newline kept");
    Comp c = { false };
    std::string t2 = "B.y=2;";
    TransferSubComponentLoadText(t2, "C", c);
    check(c.texts.size() == 1 && c.texts[0] == "" && c.defaults[0] && c.applied, "absent: one default transfer");
    Comp d = { true };
    TransferSubComponentLoadText(t2, "C", d);
    check(d.texts.empty(), "absent and already applied: nothing");
    Comp e = { false };
    std::string t3 = "E=1; E.q=2;";
    TransferSubComponentLoadText(t3, "E", e);
    check(e.texts.empty() && !e.applied, "name without '.' stops the scan, no default transfer");
    if (!fails) printf("009bbcc0_TEST PASS\n");
    return fails;
}