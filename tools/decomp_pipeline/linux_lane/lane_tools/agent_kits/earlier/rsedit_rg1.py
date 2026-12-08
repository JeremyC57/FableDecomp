import sys
p=sys.argv[1]; s=open(p).read()
rep=[
("// Leaf: ?IsStillValid@CAIStateGroup_MinionGossip@@UAE_NXZ\n",
 "// Leaf: ?IsStillValid@CAIStateGroup_MinionGossip@@MBE_NXZ\n// Naming (agent BEH58 rG1, 2026-12-07): respelt from the made-up ?IsStillValid@CAIStateGroup_MinionGossip@@UAE_NXZ to the PDB\n//   ?IsStillValid@CAIStateGroup_MinionGossip@@MBE_NXZ (Ego_r 0x00931F00 + FableWin 0x02B62330; base ?IsStillValid@CAIStateGroupBase@@UBE_NXZ, Ego_r):\n//   protected const, as the MinionGossip / BanditGossip vftables 0x01288E34 / 0x01288E94 slot 5 bind it. Access and qualifiers only (R522-7):\n//   the two GetTC out-pointers are `mutable` in this row-local model, so the const body writes them as retail does. Bytes unchanged.\n"),
("    virtual bool IsStillValid();                // slot 5  (+0x14)\n","    virtual bool IsStillValid() const;          // slot 5  (+0x14)\n"),
("    CTCGossip* PTCGossip;                       // +0x1c\n    CTCGossip* PTCGossipOther;                  // +0x20\n    virtual bool IsStillValid();\n",
 "    mutable CTCGossip* PTCGossip;               // +0x1c\n    mutable CTCGossip* PTCGossipOther;          // +0x20\nprotected:\n    virtual bool IsStillValid() const;\n"),
("bool CAIStateGroup_MinionGossip::IsStillValid()\n","bool CAIStateGroup_MinionGossip::IsStillValid() const\n"),
]
for a,b in rep:
    assert s.count(a)==1,a; s=s.replace(a,b)
open(p,'w').write(s)
