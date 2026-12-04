#ifdef FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#ifndef FABLE_ENGINE_SUBTITLE_DRAW_GLOBALS_H
#define FABLE_ENGINE_SUBTITLE_DRAW_GLOBALS_H
#ifdef FABLE_RETAIL_DRAW_BUTTON_TEXT_PASS29
void FABLE_FASTCALL GFACoordToVCoord(const C2DVector&, C2DVector&);
#endif
#ifdef FABLE_RETAIL_SUBTITLE_DRAW_PREPARE_PASS30
float FABLE_FASTCALL GFVXToAX(float);
float FABLE_FASTCALL GFVYToAY(float);
void FABLE_FASTCALL GFVBoxToABox(const C2DBoxF&,C2DBoxF&);
#endif
class CDisplayManager;
class CRenderManager;
extern CDisplayManager* GPDisplayManager;
extern CRenderManager* GPRenderManager;
extern double VIRTUAL_SCREEN_HEIGHT;
extern double VIRTUAL_SCREEN_WIDTH;
extern bool GLeftAlignText;
void FABLE_FASTCALL WordWrap_SetOption(unsigned int, unsigned int);
#ifdef FABLE_RETAIL_WORDWRAP_NATIVE_WIDE
void FABLE_FASTCALL WordWrap_SetCallback(unsigned int (FABLE_FASTCALL*)(FableWordWrapWideChar), unsigned int (FABLE_FASTCALL*)());
#else
void FABLE_FASTCALL WordWrap_SetCallback(unsigned int (FABLE_FASTCALL*)(unsigned short), unsigned int (FABLE_FASTCALL*)());
#endif
#ifdef FABLE_RETAIL_WORDWRAP_NATIVE_WIDE
const FableWordWrapWideChar* FABLE_FASTCALL WordWrap_FindNextLineW(const FableWordWrapWideChar*, unsigned int, const FableWordWrapWideChar**);
#else
const wchar_t* FABLE_FASTCALL WordWrap_FindNextLineW(const wchar_t*, unsigned int, const wchar_t**);
#endif
#endif
#endif
