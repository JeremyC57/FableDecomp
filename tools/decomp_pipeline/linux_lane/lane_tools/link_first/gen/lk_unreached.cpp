// The one place where a use goes that no landed row can reach and that cannot be cut out (gen_reach.py, trapped.tsv). Build-only:
// not a function of the game. If the proof was wrong and something does come here, the process stops and says so.
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void*, const char*, const char*, unsigned int);
extern "C" __declspec(dllimport) void __stdcall ExitProcess(unsigned int);

extern "C" void _lk_unreached()
{
    MessageBoxA(0, "The build came to a use that was proven unreachable (gen_reach.py, trapped.tsv). It stops here.", "FableDecomp: __lk_unreached", 0x10);
    ExitProcess(3);
}
