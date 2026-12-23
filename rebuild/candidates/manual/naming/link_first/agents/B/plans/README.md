# Research plans for the original link-breaking lists (B)

Working copy of the researchers' tables, exported by B; later exports replace it. Not a hand-over: a plan lands as a kit in `../kits/`.

- `FINISHED.tsv`: every address whose status changes by a finished plan (plan, whether the name can send a call to the wrong function, status before and after, new name).
- `HOT.tsv`: the open names of the original lists that also stand in `name_risk/CALLS.tsv` or `name_risk/SHARED.tsv`; the last column says whether a finished plan has them.
- `lines/<plan>.tsv`: per row: own name, source, test, every call to change, kind, bindings, moves.
- `PLAN1.tsv` to `PLAN4.tsv`: all open addresses of the lists with the right name and its evidence. `KITS1.md` to `KITS4.md`: one section per plan.
- `PLANS/`: newer plans, one file each.

`<plans>` and `<lane>` stand for folders of B's machine. The source drafts are not here; they come with the kits.
