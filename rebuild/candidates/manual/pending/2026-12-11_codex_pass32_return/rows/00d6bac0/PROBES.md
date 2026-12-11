The final production source, shared header decisions, tests and verification are in t1b/00d6bac0/. Files in this rows/ directory are earlier experiments.

FableWin and Ego_r both record NScript::CQ_HangingTreeEvilScript::CHTE_AmbushPoint::Main. Alloc at 00D69D50 supplies its table and slot 1 names Main. In FableWin the only local besides this is TRetVoid _Fail_Val. The retail function returns at 00D6BB7A and the next five bytes are INT3 padding.

The shared-header script reconstruction produced 174 bytes. Retail opens an extra data word and writes zero before the generated polling block. The debug procedure identifies the _Fail_Val return object and no separate named value corresponding to the store. The current code preserves both loop conditions and the named return object.
