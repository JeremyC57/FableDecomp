# TREEITER_1: 26 members of _Rb_tree instances (iterator ++ / --, insert_unique(v), _M_insert) under their own names
Replaces the old TREEITER_1, TREEITER_2 and TREE_SCOREBOARD. Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
Every draft is one explicit instantiation of the shared stlport/fable_map.h, written out in full (no typedef: a typedef over a private nested type gives C2248).
## A. 11 homes that block the link (all have the shared old self ?Increment@ / ?Decrement@CRetailTreeIterator@@). Do these first
- -- : 006e6650 map<long,CScriptConversation>; 00835010 set<void*>; 00a20fe0 map<long,CNavigatorAStar::CAStarState>; 00a7e730 map<const CANavQuadTreeNode*,long>; 00be0310 map<long,CEngineStaticMapFileBlockManager::CFileBlock>; 006c3090 map<CCharString,CCountedPointer<C3DSkeletalMorphTarget> >; 006f00f0 map<CCharString,CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&,CThingCreatureBase&)>; 006da140 map<long,CDefString> const_iterator; 005662b0 the scoreboard map.
- ++ : 006856c0 map<EOpinionDeedType,bool> const_iterator; 00565d50 the scoreboard map (map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity,vector<pair<float,CWideString> > >).
- Form: landed 0050df80 (--), 00ad0a30 (++; also a _Const_traits instance). The bytes are per iterator, not per value type, so a failure can only come from the header set.
- The type evidence per row is the Identity line of its draft (all from Ego_r layouts and the only retail callers, read). const_iterator of 006da140 and 006856c0: inferred from const access in every caller.
## B. 8 homes with a made-up or half-right name (own self already, so they do not block; do them in the same kit when the draft matches)
- insert_unique(v), form of landed 005e91c0: 006e6f70, 00835560, 00a221b0, 00ad4480, 00a2dd90, 00b2f130, 0056a170. The old sheet had a wrong tail in the name of 006e6f70 (pair<const long,unsigned long>); rows.tsv has the right one.
- operator[]: 0056a680, form of landed 005698a0, vector copy constructor declared only (retail calls 00566cd0).
- Fallbacks. 00b2f130: keep the text; give its _Rb_tree_iterator the second parameter _Nonconst_traits<Value> and declare operator-- there instead of _M_decrement. 0056a680: keep the text; key -> CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, value -> vector<pair<float,CWideString>,allocator<..> >, five-parameter tree. Any other: leave the row, nothing depends on it.
## C. 7 _M_insert rows, words only (own self already, not blocking; no byte moves)
- QAE -> AAE (`private:`): 006e6ea0, 00835270, 0056a0a0.
- Iterator gets its _Nonconst_traits parameter: 00a21d90, 00a2dc90, 00b2f060, 00be0b20 (landed 00be0bf0 and 00b2f240 bind that form, read).
## Callers
- No caller needs an edit. They bind the right name already, or a private stand-in that A's alias table resolves by address ("alias, leave" in rows.tsv). That includes 006e61a0, 00833ba0 and 00a787d0, which older sheets planned as ports.
- No class-table slot names any of the 26.
## Settled, do not decide again
- _M_insert stays declared only in the insert_unique drafts (no FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY there).
- Explicit instantiation of a shared-header template is outside rule 3. The trees are independent of each other.
## Claims
- All 26 are claimed by B (six of them since bc8ee7efb0); none is held by A.

CHECKED AT 5af3fec296
STATUS: READY TO TRY (compile the 11 of part A first, then B, then C)
