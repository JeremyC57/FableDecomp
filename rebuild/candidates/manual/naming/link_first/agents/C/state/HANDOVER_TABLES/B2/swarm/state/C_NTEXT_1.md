# C_NTEXT_1 (lane 3): preparation, in work. Work folder lanes/CB3/nx1, input lanes/CB3/in/C_NTEXT_1. Head 4c8d6bf941, 29 December
- ALL 105 texts lie in nx1/v (made by alloc.py b1..b9.py; hdr.py writes the headers into nx1/mv/inc/engine). Every one EQUAL in a single trial. Only 3 local classes left (no shared header has them: CTCSoundAtmosphere, CTCSoundAtmosphereVillage, CThingFilter_InArea).
- Trial of one row: nx1/runv.sh ROW (X=show for a diff); switch tries: nx1/try.sh ROW. fin.py = sizes and PDB names in the head comments (from nm.tsv, v1.log)
- Next: src, hdr, tables, chkkit, tests (nx1/tests*.py), README, header diffs in swarm/hdr/C_NTEXT_1
