// Behaviour test for 0x00CBF6DC: GiveGameInfo(const std::vector<CCharString>&)
// linked with the row's own object; the game script interface is a table of the test's own functions: one question for each text, frames until it is answered or the script stops.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
struct SGame { void** VTable; }; struct SProcess { char Head[5]; char Stopping; };
extern "C" { SGame* g_game; SProcess* g_active; }
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_game")
#pragma comment(linker, "/alternatename:?PActiveProcess@CASuspendableProcess@@1PAV1@A=_g_active")
static void* g_table[400]; static SGame g_interface = { g_table }; static SProcess g_process; static int g_strings; static void* g_movie; static const char* g_texts[4]; static int g_frames, g_question, g_wait, g_stopAt;
extern "C" void* __fastcall MovieCtor(void* self) { g_movie = self; Log("movie"); return self; }
extern "C" void __fastcall MovieDtor(void* self) { CHECK(self == g_movie && g_strings == 0); Log("movie-"); }
extern "C" const char** __fastcall NameCtor(const char** self, int, const char* text, long length) { ++g_strings; CHECK(length == -1); *self = text; return self; }
extern "C" void __fastcall NameDtor(const char** self) { --g_strings; CHECK(*self != 0); *self = 0; }
#pragma comment(linker, "/alternatename:??0CScriptGameResourceObjectMovieBase@@QAE@XZ=@MovieCtor@4")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectMovieBase@@UAE@XZ=@MovieDtor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NameCtor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@NameDtor@4")
extern "C" void __fastcall Unexpected() { printf("unexpected virtual call\n"); exit(1); }
extern "C" void __fastcall Frame(void* self) { CHECK(self == &g_interface && g_strings == 0); Log("frame"); if (++g_frames == g_stopAt) g_process.Stopping = 1; }
extern "C" long __fastcall Answered(void* self) { CHECK(self == &g_interface && g_strings == 0); return g_wait-- > 0 ? -1 : g_question & 1; }                                                // below 0: not yet; 0 and 1 are answers
extern "C" void __fastcall Question(void* self, int, const char* const* text, const char** a, const char** b, const char** c, unsigned long flag)
{
    char line[64]; CHECK(self == &g_interface && text >= g_texts && text < g_texts + 4 && !strcmp(*a, "TEXT_GUI_SKIP") && !**b && !**c && a != b && b != c && (unsigned char)flag == 1 && g_strings == 3);
    sprintf(line, "ask:%s", *text); Log(line); g_wait = 2 - g_question++;
}
extern "C" void __fastcall StartMovie(void* self, int, const char** name, void* movie) { CHECK(self == &g_interface && !**name && movie == g_movie && g_strings == 1); Log("start"); }
extern "C" void __fastcall Pause(void* self, int, unsigned long on) { CHECK(self == &g_interface && g_strings == 0); Log((unsigned char)on ? "pause" : "pause-"); }
extern "C" void __fastcall Function(const void* info);
#pragma comment(linker, "/alternatename:@Function@4=?GiveGameInfo@@YIXABV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z")
static void Run(int count, SProcess* active, int stopAt, const char* log)
{
    struct { const char** Start; const char** Finish; const char** EndOfStorage; } info = { g_texts, g_texts + count, g_texts + 4 };
    g_active = active; g_process.Stopping = 0; g_stopAt = stopAt; g_frames = g_question = g_strings = 0; Function(&info); EXPECT(log); CHECK(g_strings == 0);
}
int main()
{
    for (int i = 0; i < 400; ++i) g_table[i] = (void*)Unexpected; g_table[7] = (void*)Frame; g_table[39] = (void*)Answered; g_table[114] = (void*)Question; g_table[370] = (void*)StartMovie; g_table[379] = (void*)Pause;
    g_game = &g_interface; g_texts[0] = "one"; g_texts[1] = "two"; g_texts[2] = "three"; g_texts[3] = "behind";
    Run(0, 0, 0, "movie start pause pause- movie- ");
    Run(1, 0, 0, "movie start pause frame ask:one frame frame pause- movie- ");                                                                  // two frames until the answer
    Run(3, &g_process, 0, "movie start pause frame ask:one frame frame frame ask:two frame frame ask:three pause- movie- ");
    Run(2, &g_process, 2, "movie start pause frame ask:one frame frame ask:two pause- movie- ");                                                 // stopping: no more waiting, but the texts go on
    printf(g_fails ? "00cbf6dc_TEST FAIL\n" : "00cbf6dc_TEST PASS\n");
    return g_fails ? 1 : 0;
}
