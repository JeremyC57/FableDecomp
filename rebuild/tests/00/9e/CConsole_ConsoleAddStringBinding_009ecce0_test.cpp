// Behaviour test for CConsole::ConsoleAddStringBinding (0x009ECCE0): bindings[args[0]] = args[1], an existing name rebound.
#include <cstdio>
#include <map>
#include <string>
#include <vector>
static void AddStringBinding(std::map<std::string, std::string>& bindings, const std::vector<std::string>& args)
{
    std::string command = args[1];
    std::string name = args[0];
    bindings[name] = command;
}
int main()
{
    std::map<std::string, std::string> b; std::vector<std::string> a(2);
    a[0] = "go"; a[1] = "run a"; AddStringBinding(b, a);
    a[1] = "run b"; AddStringBinding(b, a);
    bool ok = b.size() == 1 && b["go"] == "run b";
    std::printf(ok ? "009ecce0_TEST PASS\n" : "009ecce0_TEST FAIL\n");
    return ok ? 0 : 1;
}