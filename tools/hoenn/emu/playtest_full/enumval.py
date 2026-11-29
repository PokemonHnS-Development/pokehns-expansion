import subprocess, re, os
ROOT = "/home/user/hoenn-and-seek"
_cache = {}
def ev(*names):
    need = sorted({n for n in names if n not in _cache})
    if need:
        san = {re.sub(r"\W", "_", n): n for n in need}
        src = '#include "global.h"\n' + \
              "".join(f"const int v_{re.sub(r"\W","_",n)} = {n};\n" for n in need)
        open("/tmp/claude-0/en/x.c", "w").write(src)
        out = subprocess.run(["arm-none-eabi-gcc", "-S", "-o", "-", "-iquote", "include", "-DMODERN=1", "-DTESTING=0", "-DPOKEMON_HNS",
                              "-std=gnu17", "-mthumb", "-mabi=apcs-gnu", "/tmp/claude-0/en/x.c"], cwd=ROOT, capture_output=True, text=True)
        if out.returncode: raise RuntimeError(out.stderr[-2000:])
        cur = None
        for l in out.stdout.splitlines():
            m = re.match(r"^v_(\w+):", l)
            if m: cur = m.group(1); continue
            m = re.match(r"\s+\.word\s+(-?\d+)", l)
            if cur and m: _cache[san[cur]] = int(m.group(1)); cur = None
    for n in need: _cache.setdefault(n, 0)
    return [_cache[n] for n in names]
