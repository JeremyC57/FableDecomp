import sys; sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523/tools'); import nf
for a in sys.argv[1:]:
    print(a, nf.src_of(a), nf.test_of(a), nf.lock_owner(a))
