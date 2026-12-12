"""Run from the Win16 repository root with python -B build/workers/pilot-simant1/reproduce.py.
Rebuild simant1.c from DOS, compare DOSBox with c2_emu and regenerate RESULTS.json.
No service or compiler cache. Temporary mounted volumes are deleted before scoring.
"""
import sys, re, json
from pathlib import Path
sys.dont_write_bytecode = True
sys.path.insert(0, "tools")
from common import ROOT, fixture, read_json, recipes, sha256
from promote import function_flags, check_source
import ne, mapsym, omf, codegen_diff, library_match, c2_emu, compiler

w = Path("build/workers/pilot-simant1")
dos = Path("D:/Prog/simant_recon")
src = (dos/"src/simulation/surface_ants.c").read_text()
defines = [line for line in (dos/"include/ant_ids.h").read_text().splitlines()
           if line.startswith("#define ANT_") and line.split()[1] in src]
src = ("/* SIMANT1_MODULE, first translation unit. Constants from DOS ant_ids.h. */\n"
       + "\n".join(defines) + "\n" + src.split('#include "ant_ids.h"')[1])
src = src.replace('#include "point.h"', 'struct Point { int x, y; };')
src = src.replace("SillySoundsOptionStorage;", "OptionStates[];")
src = src.replace("SillySoundsOptionStorage", "OptionStates[5]")
near = """HealthB HealthR QueenStorageB QueenStorageR MeColor MapA LifeA
SmoothAlarm FillHolesBN FillHolesRN ColonySmellBN ColonySmellBT ColonySmellRN
ColonySmellRT AlarmHere2 JamScentRN JamScentBN JamScentRT DecTSmell""".split()
near += [n for n in re.findall(r"^(?:void|int) far (\w+)\(.*\)$", src, re.M)
         if n not in ("DoAntSim", "IsItHole", "IsItFood", "DeadAntHere")]
for name in near:
    src = re.sub(r" far " + name + r"\b", " near " + name, src)
src = re.sub(r" far (Alist.|PherMap\w+)\[",
             r' __based(__segname("SIMANT_DATA_GROUP")) \1[', src)
platform_source = src
src = src.replace("    unsigned char type;", "    int type;")
for name in ("DoToNestAnt", "DoForageAnt"):
    h = src.index("void near " + name + "(int index)\n{")
    i = src.index("    tile = LifeA[nx][ny];", h)
    j = src.index("\n}", i)
    src = (src[:h] + src[h:i].replace("    int tile;", "    int tile;\n    int occupant;")
           + src[i:j].replace("tile", "occupant") + src[j:])
locals_only = src

def winner_locals(src):
    src = src.replace("    int threshold;",
                      "    int threshold;\n    int casteA, casteB;\n    int colorA, colorB;")
    src = src.replace("""    levelA = combatLevel[(a & ANT_CASTE_MASK) >> 3];
    levelB = combatLevel[(b & ANT_CASTE_MASK) >> 3];""",
                      """    casteA = (a & ANT_CASTE_MASK) >> 3;
    casteB = (b & ANT_CASTE_MASK) >> 3;
    levelA = combatLevel[casteA];
    levelB = combatLevel[casteB];""")
    src = src.replace("        if (a & ANT_COLONY_RED_BIT) {",
                      "        colorA = a & ANT_COLONY_RED_BIT;\n        if (colorA) {")
    src = src.replace("    if (b & ANT_COLONY_RED_BIT) {",
                      "    colorB = b & ANT_COLONY_RED_BIT;\n    if (colorB) {")
    return src

winner_only = winner_locals(platform_source)
src = winner_locals(locals_only)
assert sha256(src.encode()) == "27e41b0bde02d4b27a1c7d05f1795977ddaba8aad3799124a6fb9c0b0b9d21b6"
(w/"simant1.c").write_bytes(src.encode())

import os, shutil, tempfile, subprocess, time
from common import FormatError

flags = list(function_flags("_DoAntSim")[1])
assert flags == ["/AL","/G2","/Gs","/Oeglw","/NTSIMANT1_MODULE"]
settings = {"profile":flags, "/Ob1":flags+["/Ob1"], "/Ob2":flags+["/Ob2"]}
compiler.verify_lock(read_json(ROOT/"layout/toolchain.json"))
check_source(src, flags)

def dosbox():
    """Private, one-shot equivalent of compiler.py, using the worker INPUT/OUTPUT names."""
    with tempfile.TemporaryDirectory(dir=w.resolve(), prefix="msc-") as tmp:
        folder = Path(tmp)
        assert folder.resolve().parent == w.resolve()
        work = folder/"work"
        work.mkdir()
        shutil.copytree(ROOT/"toolchain/win31/WINDOWS", folder/"host/WINDOWS")
        shutil.copytree(ROOT/"toolchain/msc700", folder/"msc")
        shutil.copyfile(ROOT/"toolchain/CAPCL.COM", work/"CAPCL.COM")
        shutil.copyfile(w/"simant1.c", work/"INPUT.C")
        batch = ["@echo off", r"set PATH=T:\BIN;C:\WINDOWS", "set TMP=W:\\", "set TEMP=W:\\", "W:"]
        for i, options in enumerate(settings.values()):
            batch += ["CAPCL /c /FoOUTPUT.OBJ "+" ".join(options)+f" INPUT.C > JOB{i}.LOG",
                      "if errorlevel 1 goto failed", f"ren OUTPUT.OBJ JOB{i}.OBJ"]
        batch += ["goto success", ":failed", "echo error > FAIL.TXT", "goto end", ":success", "echo ok > DONE.TXT", ":end", "exit"]
        (work/"GO.BAT").write_text("\n".join(batch)+"\n", encoding="ascii")
        conf = f"""[sdl]
output=surface
showmenu=false
[mixer]
nosound=true
[dosbox]
memsize=128
machine=svga_s3
[cpu]
core=normal
cputype=486
cycles=200000
[autoexec]
mount c "{folder/'host'}"
mount t "{folder/'msc'}"
mount w "{work}"
c:
set PATH=C:\\WINDOWS;T:\\BIN
C:\\WINDOWS\\WIN /3 W:\\GO.BAT
exit
"""
        (folder/"RUN.CONF").write_text(conf)
        runner = ROOT/"toolchain/dosbox-x/bin/x64/Release/dosbox-x.exe"
        cmd = [str(runner),"-conf",str(folder/"RUN.CONF"),"-fastlaunch","-nogui","-nomenu","-noconsole"]
        env = {k:v for k,v in os.environ.items() if k.upper() in ("SYSTEMROOT","WINDIR","COMSPEC")}
        env.update(SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy",
                   TMP=tmp, TEMP=tmp, APPDATA=tmp, LOCALAPPDATA=tmp, USERPROFILE=tmp, HOME=tmp)
        p = subprocess.Popen(cmd, cwd=folder, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        try:
            end = time.monotonic()+65
            while p.poll() is None and not (work/"DONE.TXT").exists() and not (work/"FAIL.TXT").exists() and time.monotonic()<end:
                time.sleep(.1)
        finally:
            if p.poll() is None:
                p.kill()
            p.wait()
        logs = [file.read_text(encoding="latin1") for file in sorted(work.glob("JOB*.LOG"))]
        if (not (work/"DONE.TXT").is_file() or (work/"FAIL.TXT").exists()
            or (work/"DONE.TXT").read_bytes().strip()!=b"ok"
            or len(logs)!=len(settings) or any(re.search("warning|error|ignor",log,re.I) for log in logs)):
            raise RuntimeError(f"DOSBox exit {p.returncode}, files {list(work.iterdir())}, logs {logs}")
        print("DOSBox completion", (work/"DONE.TXT").read_bytes(),flush=True)
        return {key:((work/f"JOB{i}.OBJ").read_bytes(),logs[i]) for i,key in enumerate(settings)}

def emulate(source, key):
    # CLFlags knows only catalogue letters. Pass -Ob to C1 as CL would.
    original = c2_emu.CLFlags.c1
    try:
        if key != "profile":
            c2_emu.CLFlags.c1 = lambda *a: original(*a).replace("-Ob 1", "-Ob "+key[-1])
        r = c2_emu.compile_c(source, flags)
    finally:
        c2_emu.CLFlags.c1 = original
    assert r.obj and not any(r.rc.values()), (r.rc, r.messages)
    return r

raw = fixture("SIMANTW.EXE")
n = ne.parse(raw)
s = mapsym.parse(fixture("SIMANTW.SYM"))
ss = s["segments"][5]["symbols"][:32]
assert ss[31]["name"] == "_DoAntSimB" and ss[31]["offset"] == 0x2d4e
imports = library_match.import_symbols(ROOT/"toolchain/sdk300/WLIB/LIBW.LIB")
ad = recipes()
rows = {p["name"]: dict(symbol=p["name"], offset=f"0006:{p['offset']:04X}",
                        span=q["offset"]-p["offset"], admitted=p["name"] in ad,
                        settings={}) for p, q in zip(ss, ss[1:])}
results = dict(source_sha256=sha256(src.encode()), exe_sha256=sha256(raw),
               sym_sha256=s["sha256"], toolchain_lock_sha256=sha256((ROOT/"layout/toolchain.json").read_bytes()),
               scope="Whole-member status. Per-function opcode alignment is diagnostic. See REPORT.md.",
               settings={}, functions=list(rows.values()))
try:
    check_source(src, settings["/Ob2"])
except FormatError as e:
    results["profile_check"] = str(e)
else:
    results["profile_check"] = "passed"

def compare(obj):
    m = omf.parse(obj)
    return m, library_match.compare_member(m, raw, n, s, imports)

for key,(obj,log) in dosbox().items():
    r = emulate((w/"simant1.c").read_bytes(), key)
    assert obj == r.obj, (key,sha256(obj),sha256(r.obj))
    m,c = compare(obj)
    meta = results["settings"][key] = {k:c.get(k) for k in (
        "result", "issues", "literal_equal", "literal_compared", "fixups_equal",
        "fixups_total", "placements")}
    meta.update(flags=settings[key], dosbox_sha256=sha256(obj), dosbox_log=log,
                c2_emu_sha256=sha256(r.obj), passes=r.rc, omf_bytes=len(obj),
                sizes={t["name"]:t["length"] for t in m["segments"] if t["length"]},
                translations=sum(len(t["transformations"]) for t in c.get("contributions", [])))
    print(key, c["result"], meta["dosbox_sha256"], flush=True)
    pubs = {p["name"]:p["offset"] for p in m["publics"]}
    assert pubs.keys() == rows.keys()
    for name, row in rows.items():
        diag = codegen_diff.diagnose(m, raw, n, s, name, c)
        row["size"] = diag["target_bytes"]
        first = next((x for x in diag["aligned_asm"] if "instruction_shape" in x["differences"]), None)
        first_raw = next((x for x in diag["aligned_asm"] if x["differences"]), None)
        row["settings"][key] = dict(
            status=c["result"], exact=diag["exact_match"], offset=pubs[name],
            size=diag["candidate_bytes"], opcodes=[diag["opcode_matches"], diag["opcode_total"]],
            first_difference=None if diag["exact_match"] else first_raw,
            first_shape_difference=first, translations=len(diag["diagnostic_normalizations"]))
    if key == "/Ob2":
        assert not c["issues"] and not c["scaffold_segments"] and not c["helper_stand_in_calls"]
        assert c["literal_equal"] == c["literal_compared"] == 8832
        assert c["fixups_equal"] == c["fixups_total"] == 1285
        assert meta["dosbox_sha256"] == "8bce43c62f79c3e58ed20cd9f2951cfde865a28753707f378921c72c06b1fcd9"
        meta["contributions"] = [dict(segment=t["segment"],ne_segment=t["original_segment"],
            offset=t["original_offset"],length=t["length"],literal_equal=t["literal_equal"],
            fixups=len(t["fixups"])) for t in c["contributions"]]
assert results["settings"]["profile"]["dosbox_sha256"] == results["settings"]["/Ob1"]["dosbox_sha256"]
assert all(a["settings"]["/Ob2"]["exact"] for a in rows.values())

# Separate regressions on the old scaffold sources. These are emulated only.
results["old_sources"] = {}
for path in sorted({ad[name]["source"] for name in rows if name in ad}):
    names = [name for name in rows if name in ad and ad[name]["source"]==path]
    receipt = read_json(ROOT/ad[names[0]]["promotion_evidence"])["receipt"]
    control = results["old_sources"][path] = dict(symbols=names,archived_sha256=receipt["object_identity"]["sha256"])
    bodies = {}
    for key in ("profile","/Ob2"):
        r = emulate((ROOT/path).read_bytes(),key)
        m,c = compare(r.obj)
        control[key] = dict(omf_sha256=sha256(r.obj),status=c["result"],issues=c["issues"])
        if key=="profile":
            assert sha256(r.obj)==control["archived_sha256"]
        else:
            control["changed_bodies"] = {}
        for p in m["publics"]:
            name = p["name"]
            if name not in names:
                continue
            seg=m["segments"][p["segment"]-1]
            start=p["offset"]
            stop=min([q["offset"] for q in m["publics"] if q["segment"]==p["segment"]
                      and q["offset"]>start]+[seg["length"]])
            span=bytes.fromhex(seg["data_hex"])[start:stop]
            if key=="profile":
                bodies[name]=span
            elif span!=bodies[name]:
                diag=codegen_diff.diagnose(m,raw,n,s,name,c)
                control["changed_bodies"][name]=dict(before=diag["target_bytes"],after=diag["candidate_bytes"],
                    opcodes=[diag["opcode_matches"],diag["opcode_total"]],first_shape=diag["first_structural_difference"])


# Hold the ABI fixed and separate the eligibility and local-lifetime tests.
results["emulated_variants"] = {}
for label, text in [("ABI only", platform_source), ("ABI plus GetWinner locals", winner_only),
                    ("ABI plus locals except GetWinner", locals_only)]:
    obj = emulate(text.encode(), "/Ob2").obj
    m,c = compare(obj)
    pubs = {p["name"]:p["offset"] for p in m["publics"]}
    size = next(t["length"] for t in m["segments"] if t["name"]=="SIMANT1_MODULE")
    changes = {}
    for p,q in zip(ss,ss[1:]):
        name = p["name"]
        delta = pubs.get(q["name"],size)-pubs[name]-rows[name]["span"]
        if delta:
            changes[name] = delta
    differences = {}
    for t in c.get("contributions",[]):
        if t["segment"]=="SIMANT1_MODULE":
            for p,q in zip(ss,ss[1:]):
                offsets = [i-p["offset"] for i in t["divergences"] if p["offset"]<=i<q["offset"]]
                if offsets:
                    differences[p["name"]] = offsets
    results["emulated_variants"][label] = dict(sha256=sha256(obj), result=c["result"],
        code_size=size, padded_size_deltas=changes, differing_code_offsets=differences,
        literal_equal=c.get("literal_equal"), fixups_equal=c.get("fixups_equal"))
    print(label, size, c["result"], c.get("literal_equal"), flush=True)

(w/"RESULTS.json").write_text(json.dumps(results,indent=2)+"\n", encoding="ascii", newline="\n")

