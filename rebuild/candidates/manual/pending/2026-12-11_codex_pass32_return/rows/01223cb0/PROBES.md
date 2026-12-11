# Opinion-reaction distance initializer

FableWin at 040059D0 loads the source float at 0443168C and stores the result at 04AC7E98. In the PDB the two local data records are COMMENT_ABOUT_HERO_TO_FRIEND_DISTANCE at 0003:41C68C and POINT_CALL_FRIEND_DISTANCE at 0004:087E98. Both have type 0x2447, const float. Ego_r independently gives the same two names at 0002:090308 and 0003:020104 with type 0x276B. In retail the source is folded to 5.0f and the destination is 013BC3AC.

With the two constants alone VC7.1 folds the assignment into static data. Declaring the preceding CCharString REACTION_MANAGER_DEF_INSTANTIATION_NAME in its original translation unit yields the three native generated routines. The 29-byte string initializer at 01223C90 registers the 10-byte destructor at 0122A490. The 11-byte distance initializer at 01223CB0 follows the string initializer in the CRT table. The ordered pair occurs once in the retail image. The compiled PointUpdate reader at 009866C0 still has its full 364-byte body, followed by four INT3 bytes.

The proposed owner is the single PointUpdate compilation unit. The wrappers under respell select its generated entries for comparison. The previous external linkage of POINT_CALL_FRIEND_DISTANCE was inferred from the separately compiled reader. The debug data records and generated reader now support internal linkage. In MSVC COFF this appears as _POINT_CALL_FRIEND_DISTANCE.

The behavior fixture records the value before initialization through the original string constructor, at main, and during the registered string destructor. The /Od test and the separately compiled /O2 observed production declarations both pass. See crt-operands.tsv and crt-proof.txt for the separate uninstrumented production-object check.
