import sys; sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools'); import nf
for a in sys.argv[1:]:
    print(a, nf.src_of(a), nf.test_of(a), nf.lock_owner(a))
