#!/usr/bin/env bash
# chain499.sh: the NF499 queued heavy jobs, serially (one heavy job at a time): the VTABLE_UNIT grades, the t1 gate chain, the a2 census.
: ${S:?}; W=$S/w22/agentNF514; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S
python3 tools/vt499.py grade > work/vt/grade.out 2>&1
python3 tools/gen499.py gates t1 > work/g_t1/gates.out 2>&1
python3 tools/gen499.py census a2 > work/g_a2/census.out 2>&1
echo done > work/chain499.done
