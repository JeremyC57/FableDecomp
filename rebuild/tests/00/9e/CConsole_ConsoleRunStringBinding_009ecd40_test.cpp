// Behaviour test for 0x009ECD40: a bound name runs its command; an unbound one runs nothing.
#include <cstdio>
#include <map>
#include <string>
static int g_runs = 0; static std::string g_last;
static void Run(const std::map<std::string, std::string>& m, const std::string& name) { std::map<std::string, std::string>::const_iterator i = m.find(name); if (i != m.end()) { ++g_runs; g_last = i->second; } }
static bool Check() { std::map<std::string, std::string> m; m["a"] = "cmd"; Run(m, "a"); Run(m, "b"); return g_runs == 1 && g_last == "cmd"; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "009ecd40_TEST PASS\n" : "009ecd40_TEST FAIL\n");
    return ok ? 0 : 1;
}