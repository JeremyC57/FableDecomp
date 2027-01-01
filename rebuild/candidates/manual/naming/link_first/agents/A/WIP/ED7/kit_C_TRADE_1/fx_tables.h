// The class tables. A place without a stand-in names itself (Trap).
static void* t_Def[24]; static void* t_Manager[48]; static void* t_Observer[4]; static void* t_CComponent[190]; static void* t_CList[190]; static void* t_CViewport[190]; static void* t_CWorld[14];
static void* t_HeroScreen[4]; static void* t_CTCInventoryBaseX[90]; static void* t_Sound[60];
static bool Like(const char* name, const char* whole) { int n = (int)strlen(whole); return !strncmp(name, whole, n) && (!name[n] || name[n] == '#'); }
static void** Table(const char* cls, const char* name) { if (!strcmp(cls, "CManager")) return t_Manager; if (!strcmp(cls, "CBase")) return t_HeroScreen; if (strcmp(cls, "CComponent") && strcmp(cls, "CList")) return 0; return strstr(name, "VIEWPORT") ? t_CViewport : strstr(name, "_LIST") || strstr(name, "List") || Like(name, "UI_TRADING_MENU") ? t_CList : t_CComponent; }
#define DEFTABLE t_Def
