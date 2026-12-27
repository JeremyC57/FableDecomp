// NScript::CQ_TraderEscortScript::CDarkwoodTrader::`scalar deleting destructor'(unsigned int flags) -- the out-of-line implicit ~CDarkwoodTrader 0x00E01710, then free the entity when bit 0 is set
// Leaf: ??_GCDarkwoodTrader@CQ_TraderEscortScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E016F0, 30 bytes: push esi; mov esi,ecx; call ~CDarkwoodTrader 0x00E01710; test byte [esp+8],1; je;
//   push esi; call operator delete 0x00BFE9BC; add esp,4; mov eax,esi; pop esi; ret 4.
// Identity (two sources): slot 0 of the RTTI-less entity vtable 0x012DF424, the vtable the landed ctor 0x00E01670
//   (??0CDarkwoodTrader@CQ_TraderEscortScript@NScript@@...) stores and whose slot 2 is the landed ?Init@CDarkwoodTrader@... 0x00E04BD0;
//   Ego_r.pdb ??_GCDarkwoodTrader@CQ_TraderEscortScript@NScript@@UAEPAXI@Z (0x00E43E80, right after ??1 0x00E43DF0; FableWin.pdb has the
//   /Od ??_E and ??1). Its only callee is the landed ??1CDarkwoodTrader@CQ_TraderEscortScript@NScript@@UAE@XZ 0x00E01710.
//   Name-fix NF163 (q4053): was a free __fastcall CLandscapeBackgroundPatch_vector_deleting_destructor stand-in calling
//   @CLandscapeBackgroundPatch_dtor_00e01710@4 (catalog CVtable_012df424).
// Class: engine/CQ_TraderEscortScript.h (shared header: nested class CDarkwoodTrader, ParentClass reference; opt-in
//   FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_CTOR declares the PDB ctor). Only the ??_G is graded; CTimer::~CTimer is expanded
//   inline (engine/CTimer.h wave-8 practice: interface slot 88 DeregisterTimer through pDSTGame), as in the landed ~CDarkwoodTrader 0x00E01710.
// TU: VC7.1 writes the function beside the class table; the file of 0x00E01670 emits both and is included with no code of its own.
#include "../src/compiled/00/e0/NScriptCQTraderEscortScriptCDarkwoodTrader_CDarkwoodTrader_00e01670.cpp"
