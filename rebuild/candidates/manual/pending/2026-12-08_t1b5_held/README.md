# T1B5 held row and requests (2026-12-08)

Held: 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction (AGENT_HELD.tsv). Its six callees are global PDB classes
(`??0CCreatureAction_PlayerInteractionGreet@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z` ...), not CWorld anonymous-namespace symbols.

## Ruling (coordinator)
- **R-T1B5-1: granted to account A.** The six engine/CCreatureAction_{PlayerInteractionGreet,Insult,Threaten,Bribe,Flirt,
  TavernGameMasterInteraction}.h are shared headers landed by account A (nf330), not account B's; no B claim names them. The next tier-1b
  agent takes them into its header set for the add-only declaration opt-in (AGENT_HEADER_REQUESTS.tsv; ctor always, virtual dtor only if
  the type records show it user-declared) and ports the five landed `?DestroyMembers@CCreatureAction_00628fX0` selves to their FableWin
  dtor spellings `??1CCreatureAction_PlayerInteraction*@@UAE@XZ` / `??1CCreatureAction_TavernGameMasterInteraction@@UAE@XZ` (one PDB,
  noted; AGENT_NAME_FIXES.tsv) as one unit with 0x0062A180. Queue: `PRIORITY t1b6`.
