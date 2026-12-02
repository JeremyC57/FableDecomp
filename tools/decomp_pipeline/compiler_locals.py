"""VC7.1's static _$E1/ _$E2 names are local to a translation unit.

A registered dynamic initializer and atexit destructor share one externally
bound datum. Accept that local identity only after proving both complete
function bodies and every relocation in the same COFF object.
"""
import csv
import functools
from pathlib import Path

INIT, DTOR = "_$E1", "_$E2"

@functools.lru_cache(maxsize=8)
def _records(root):
    path = Path(root) / "rebuild/oracles/compiler_local_pairs.tsv"
    rows = {}
    if not path.exists():
        return rows
    with path.open(encoding="utf-8") as file:
        for row in csv.DictReader(file, delimiter="\t"):
            for key in ("initializer", "destructor"):
                addr = int(row[key], 16)
                if addr in rows:
                    raise ValueError("duplicate compiler-local address in " + str(path))
                rows[addr] = row
    return rows

def declaration(root, address, symbol):
    if symbol not in (INIT, DTOR):
        return None
    record = _records(root).get(int(address, 16))
    key = "initializer" if symbol == INIT else "destructor"
    return record if record and record[key].lower() == address.lower() else None

def pdb_name(record, symbol):
    role = "dynamic initializer" if symbol == INIT else "dynamic atexit destructor"
    return "`" + role + " for '" + record["object"] + "''"

@functools.lru_cache(maxsize=8)
def _oracles(root):
    addresses = set(_records(root))
    rows = {}
    path = Path(root) / "rebuild/oracles/auto-re-candidates.tsv"
    with path.open(encoding="utf-8-sig") as file:
        next(file)
        for line in file:
            addr, name, length, encoded = line.rstrip().split("\t", 3)
            address = int(addr, 16)
            if address in addresses:
                body = bytes.fromhex(encoded)
                if len(body) != int(length) or address in rows:
                    raise ValueError("invalid compiler-local oracle at " + addr)
                rows[address] = (name, body)
    return rows

def prove(root, obj, record):
    """Return an explanation on failure or None for an exact physical pair."""
    import reloc_identity as ri
    sections, symbols = ri.coff_read(obj, relocation_types=True)
    targets = {INIT: int(record["initializer"], 16), DTOR: int(record["destructor"], 16)}
    by_name = {}
    for name in targets:
        matches = [(index, s) for index, s in symbols.items() if s["name"] == name]
        if len(matches) != 1:
            return "missing or ambiguous " + name
        index, symbol = matches[0]
        if symbol["cls"] != 3 or symbol["type"] != 0x20 or not 0 < symbol["sec"] <= len(sections):
            return "expected a static COFF function for " + name
        section = sections[symbol["sec"] - 1]
        if not section["chars"] & 0x20:
            return "non-code section for " + name
        by_name[name] = (index, symbol, section)
    registration = [(s, o) for s in sections if s["name"] == ".CRT$XCU"
                    for o, index in s["relocs"].items() if index == by_name[INIT][0]]
    if len(registration) != 1 or registration[0][0]["reloc_types"][registration[0][1]] != 6:
        return "initializer lacks exactly one CRT registration"
    storage = record["storage"]
    expected = {INIT: {DTOR, "_atexit"}, DTOR: {storage, record["release"]}}
    bindings = ri.bindings_table(root)
    for name, address in targets.items():
        oracle = _oracles(root).get(address)
        if not oracle or oracle[0] != pdb_name(record, name):
            return "missing independently named oracle for " + name
        _, symbol, section = by_name[name]
        start = symbol["value"]
        next_functions = [s["value"] for s in symbols.values() if s["sec"] == symbol["sec"]
                          and s["type"] == 0x20 and s["value"] > start]
        end = min(next_functions + [len(section["data"])])
        built = section["data"][start:end]
        retail = oracle[1]
        if len(built) != len(retail) or not built:
            return "wrong extent for " + name
        masked = bytearray(built)
        seen = set()
        for offset, index in section["relocs"].items():
            if not start <= offset < end:
                continue
            pos = offset - start
            kind = section["reloc_types"][offset]
            dest = symbols.get(index, {})
            operand = dest.get("name", "")
            if pos + 4 > len(built) or built[pos:pos + 4] != b"\0"*4:
                return "invalid relocation extent or nonzero addend in " + name
            if operand not in expected[name] or operand in seen:
                return "unexpected relocation in " + name
            seen.add(operand)
            relative = operand in ("_atexit", record["release"])
            if kind != (0x14 if relative else 6):
                return "wrong COFF relocation kind for " + operand
            target = ri.retail_target(address, pos, "REL32" if relative else "DIR32", retail, built)
            if operand == DTOR:
                if index != by_name[DTOR][0] or target != targets[DTOR]:
                    return "wrong physical destructor target"
            else:
                if operand == storage:
                    if dest["cls"] != 2 or not 0 < dest["sec"] <= len(sections):
                        return "storage is not defined in this object"
                    if not sections[dest["sec"] - 1]["chars"] & (0x40 | 0x80):
                        return "storage is not data"
                elif dest["cls"] != 2 or dest["sec"] != 0 or dest["type"] != 0x20:
                    return "expected an external function for " + operand
                if bindings.get(operand, (None,))[0] != target:
                    return "unbound or wrong physical target for " + operand
            masked[pos:pos + 4] = retail[pos:pos + 4]
        if seen != expected[name] or masked != retail:
            return "body or relocation set differs for " + name
    return None
