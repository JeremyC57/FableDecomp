# P4A_CIV1 findings (round 23)
- 18 rows spell ??_GCIVCountedPointeeBase@@UAEPAXI@Z but sit in another class's RTTI slot 0. All share one 31-byte body: with empty inline dtors, VC7.1
  drops the derived vftable stores and keeps only the base one.
  - The route is an Option S thin row of the class's constructor row, which emits ??_7 and ??_G once its base ctors are inline.
  - 4 rows are done here.
  - The other 14 classes have no constructor row of their own (their ctors are inlined into factories), or need the CEngineInternalPrimitiveBase
    attached-header port (0x00B8FF00).
