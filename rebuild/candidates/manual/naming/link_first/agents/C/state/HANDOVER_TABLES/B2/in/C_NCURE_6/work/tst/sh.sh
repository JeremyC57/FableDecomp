# sh.sh ROW..: source without defines, and outside calls
S=SCRATCH; L=$S/lanes/CB3; N=$L/nc6
for r in "$@"; do echo "=== $r"; sed '/^#define\|^#include\|^\/\/ [IRSCNP][a-z]*:\|^ *\/\/  /d' $L/in/C_NCURE_6/src/$r.cpp; sed -n "/^== $r/,/^==/p" $N/tst/ext.txt | sed '1!{/^==/d}' | sed 's/class //g;s/public: //;s/std::allocator</al</g;s/__thiscall //;s/struct //g' | cut -c1-190 | grep -v '^ *$'; done
