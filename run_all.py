#!/usr/bin/env python3
"""Compile and run every task, save output.txt (and output.png) in each task folder.

usage:  python run_all.py            all questions
        python run_all.py Q2 Q5      only these
Needs gcc on PATH. Pillow is optional (for output.png and the Q7 plot).
"""
import csv, os, platform, subprocess, sys, textwrap

ROOT = os.path.dirname(os.path.abspath(__file__))
CC = os.environ.get("CC", "gcc")
FLAGS = ["-std=c99", "-Wall", "-Wextra", "-O2"]
EXE = ".exe" if os.name == "nt" else ""
problems = []

try:
    from PIL import Image, ImageDraw, ImageFont
except ImportError:
    Image = None


class Task:
    def __init__(self, qdir, n):
        self.qdir, self.n, self.log = qdir, n, []
        self.label = f"{os.path.basename(qdir)[:2]} task{n:02d}"

    def say(self, text=""):
        self.log.append(text.rstrip("\n"))

    def sh(self, args, expect_fail=False, show=None, quiet=False):
        shown = show or " ".join(args)
        self.say("$ " + shown)
        try:
            p = subprocess.run(args, cwd=self.qdir, capture_output=True,
                               text=True, errors="replace", timeout=600)
            out, code = p.stdout + p.stderr, p.returncode
        except (OSError, subprocess.TimeoutExpired) as e:
            out, code = str(e), -999
        if out.strip() and not quiet:
            self.say(out)
        if not expect_fail and code != 0:
            problems.append(f"{self.label}: exit {code}: {shown}")
        return code, out

    def cc(self, exe, sources, extra=(), flags=None, expect_fail=False, optional=False):
        args = [CC] + (flags or FLAGS) + list(extra) + ["-Icommon"] + sources + ["-o", f"build/{exe}"]
        code, out = self.sh(args, expect_fail=expect_fail or optional)
        if "warning:" in out:
            problems.append(f"{self.label}: compiler warning")
        return code == 0

    def run(self, exe, *args, **kw):
        path = os.path.join(self.qdir, "build", exe + EXE)
        return self.sh([path] + list(args), show=" ".join([f"./build/{exe}"] + list(args)), **kw)

    def go(self, exe, sources, *args, extra=()):
        if self.cc(exe, sources, extra):
            return self.run(exe, *args)[1]
        return ""


def side_by_side(t, a, b):
    la, lb = a.rstrip().split("\n"), b.rstrip().split("\n")
    w = max(map(len, la)) + 2
    t.say("\nSide by side (array | list):")
    for i in range(max(len(la), len(lb))):
        x = la[i] if i < len(la) else ""
        y = lb[i] if i < len(lb) else ""
        t.say(f"{x:<{w}}| {y}")


# ---------------------------------------------------------------- Q1
def q1(t):
    n, m = t.n, ["common/mess.c"]
    src = [f"task{n:02d}/task{n:02d}.c"]
    if n in (1, 2, 3, 9, 10, 11):
        t.go(f"t{n:02d}", src + m)
    elif n in (4, 12):
        t.go(f"t{n:02d}", src)


# ---------------------------------------------------------------- Q2
def q2(t):
    n = t.n
    lib = ["common/queue_array.c", "common/queue_list.c"]
    src = [f"task{n:02d}/task{n:02d}.c"] + lib
    L = ["-DUSE_LIST"]
    if n == 2:
        t.go("t02", src)
    elif n == 3:
        t.go("t03", src, extra=L)
    elif n in (4, 5, 11):
        t.go(f"t{n:02d}a", src)
        t.say()
        t.go(f"t{n:02d}l", src, extra=L)
    elif n == 9:
        a = t.go("t09a", src)
        b = t.go("t09l", src, extra=L)
        side_by_side(t, a, b)
    elif n == 10:
        for cap in (5, 1, 2):
            for tag, ex in (("a", []), ("l", L)):
                t.go(f"t10{tag}{cap}", src, extra=ex + [f"-DCAPACITY={cap}"])
    elif n == 12:
        for tag, ex in (("a", []), ("l", L)):
            t.go(f"t12{tag}", src, extra=ex + ["-DCAPACITY=1000"])


# ---------------------------------------------------------------- Q3
def q3(t):
    n = t.n
    editor = ["task03/main.c", "common/stack.c"]
    if n == 1:
        t.go("t01", ["task01/task01.c"])
    elif n in (2, 9):
        t.go(f"t{n:02d}", editor)
    elif n == 3:
        t.go("t03", editor)
        t.say("\nbad.c must be rejected by the compiler:")
        code, _ = t.sh([CC] + FLAGS + ["-Icommon", "-c", "task03/bad.c", "-o", "build/bad.o"],
                       expect_fail=True)
        if code == 0:
            problems.append("Q3 task03: bad.c compiled but should not")
    elif n == 4:
        base = [CC] + FLAGS + ["-Icommon", "-c"]
        t.sh(base + ["common/stack.c", "-o", "build/stack.o"])
        t.sh(base + ["task03/main.c", "-o", "build/main.o"])
        t.sh([CC, "build/stack.o", "build/main.o", "-o", "build/editor"])
        t.run("editor")
    elif n == 10:
        asan = ["-g", "-fsanitize=address"]
        if t.cc("t10ok", editor, asan, optional=True):
            code, out = t.run("t10ok")
            t.say(f"[exit code {code}: {'no leaks reported' if code == 0 else 'check report'}]\n")
            t.say("Now without st_destroy:")
            if t.cc("t10leak", editor, asan + ["-DNO_DESTROY"], optional=True):
                code, out = t.run("t10leak", expect_fail=True)
                t.say(f"[exit code {code}]")
        else:
            t.say("AddressSanitizer is not available with this compiler; use Linux or WSL.")
    elif n == 11:
        t.go("t11", ["task11/task11.c"])
    elif n == 12:
        a = t.go("t12array", editor)
        b = t.go("t12list", ["task03/main.c", "task12/stack_list.c"])
        for name, data in (("array.txt", a), ("list.txt", b)):
            with open(os.path.join(t.qdir, "build", name), "w") as f:
                f.write(data)
        same = a == b and a != ""
        t.say("$ diff build/array.txt build/list.txt")
        t.say("(no differences: outputs are identical)" if same else "OUTPUTS DIFFER")
        if not same:
            problems.append("Q3 task12: outputs differ")


# ---------------------------------------------------------------- Q4, Q5
def q4(t):
    n = t.n
    if n in (1, 2, 3, 4, 9, 10, 11, 12):
        t.go(f"t{n:02d}", [f"task{n:02d}/task{n:02d}.c"])


def q5(t):
    q4(t)


# ---------------------------------------------------------------- Q6
def q6(t):
    n = t.n
    src = [f"task{n:02d}/task{n:02d}.c"]
    if n in (1, 2, 3, 4, 9, 10, 12):
        t.go(f"t{n:02d}", src)
    elif n == 7:
        if t.cc("t07", src, flags=["-std=c99", "-Wall", "-Wextra", "-O0"]):
            t.run("t07")
    elif n == 11:
        rows = []
        for opt in ("-O0", "-O2"):
            exe = "t11" + opt[1:]
            if not t.cc(exe, src, flags=["-std=c99", "-Wall", "-Wextra", opt]):
                continue
            for kind in ("plain", "tail"):
                for size in (10000, 100000, 500000, 1000000):
                    code, out = t.run(exe, kind, str(size), expect_fail=True, quiet=True)
                    res = "ok" if code == 0 else f"CRASH (exit {code})"
                    t.say(out if code == 0 else res)
                    rows.append((opt, kind, size, res))
        t.say(f"\n{'Flags':6} {'Function':9} {'n':>9}  Result")
        for r in rows:
            t.say(f"{r[0]:6} {r[1]:9} {r[2]:>9}  {r[3]}")


# ---------------------------------------------------------------- Q7
def plot_q7(qdir):
    if Image is None:
        return
    with open(os.path.join(qdir, "task10", "times.csv")) as f:
        rows = [(int(r["n"]), float(r["insertion_ms"]), float(r["selection_ms"]))
                for r in csv.DictReader(f)]
    W, H, L, B = 900, 560, 90, 70
    img = Image.new("RGB", (W, H), "white")
    d = ImageDraw.Draw(img)
    font = load_font(16)
    xmax, ymax = rows[-1][0], max(max(r[1:]) for r in rows) * 1.1 or 1
    X = lambda n: L + (W - L - 30) * n / xmax
    Y = lambda v: H - B - (H - B - 40) * v / ymax
    d.line([(L, 30), (L, H - B), (W - 20, H - B)], fill="black", width=2)
    for i in range(6):
        v = ymax * i / 5
        d.line([(L - 5, Y(v)), (L, Y(v))], fill="black")
        d.text((10, Y(v) - 9), f"{v:.0f}", fill="black", font=font)
    for r in rows:
        d.line([(X(r[0]), H - B), (X(r[0]), H - B + 5)], fill="black")
        d.text((X(r[0]) - 22, H - B + 10), str(r[0]), fill="black", font=font)
    for col, colour, name, ly in ((1, "#1f5fbf", "Insertion sort", 40), (2, "#c0392b", "Selection sort", 66)):
        pts = [(X(r[0]), Y(r[col])) for r in rows]
        d.line(pts, fill=colour, width=3)
        for x, y in pts:
            d.ellipse([x - 5, y - 5, x + 5, y + 5], fill=colour)
        d.rectangle([L + 30, ly, L + 50, ly + 14], fill=colour)
        d.text((L + 60, ly - 2), name, fill="black", font=font)
    d.text((W // 2 - 40, H - 30), "n (elements)", fill="black", font=font)
    d.text((10, 8), "Time (ms)", fill="black", font=font)
    img.save(os.path.join(qdir, "task10", "plot.png"))


def q7(t):
    n = t.n
    if n in (1, 2, 3, 4, 9, 10, 11, 12):
        t.go(f"t{n:02d}", [f"task{n:02d}/task{n:02d}.c"])
        if n == 10:
            plot_q7(t.qdir)


# ---------------------------------------------------------------- output
def load_font(size):
    for p in ("DejaVuSansMono.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
              "consola.ttf", "Menlo.ttc"):
        try:
            return ImageFont.truetype(p, size)
        except OSError:
            pass
    return ImageFont.load_default()


def render(text, path, title):
    """Picture of the captured text. It is labelled as such: not a screen capture."""
    if Image is None:
        return
    lines = []
    for ln in text.split("\n"):
        lines += textwrap.wrap(ln, 130, drop_whitespace=False, replace_whitespace=False) or [""]
    if len(lines) > 150:
        lines = lines[:110] + ["... (see output.txt) ..."] + lines[-35:]
    font = load_font(15)
    w = max(700, int(max(font.getlength(s) for s in lines + [title]) + 40))
    img = Image.new("RGB", (w, 20 * len(lines) + 60), (24, 26, 30))
    d = ImageDraw.Draw(img)
    d.text((20, 10), title, fill=(240, 200, 90), font=font)
    for i, s in enumerate(lines):
        d.text((20, 40 + 20 * i), s, fill=(225, 228, 232), font=font)
    img.save(path)


QUESTIONS = {
    "Q1_mess_billing": q1, "Q2_token_queue": q2, "Q3_undo_stack": q3,
    "Q4_smart_campus": q4, "Q5_arrays": q5, "Q6_recursion": q6, "Q7_performance": q7,
}


def main():
    wanted = [a.upper() for a in sys.argv[1:]]
    try:
        version = subprocess.run([CC, "--version"], capture_output=True, text=True).stdout.split("\n")[0]
    except OSError:
        sys.exit("gcc not found. Install GCC (MinGW-w64 on Windows) and add it to PATH.")
    env = f"Compiler: {version}\nOS: {platform.platform()}\nFlags: {' '.join(FLAGS)} (exceptions shown in each task's commands)\n"
    with open(os.path.join(ROOT, "environment.txt"), "w") as f:
        f.write(env)
    for name, fn in QUESTIONS.items():
        if wanted and name[:2] not in wanted:
            continue
        qdir = os.path.join(ROOT, name)
        os.makedirs(os.path.join(qdir, "build"), exist_ok=True)
        for n in range(1, 13):
            t = Task(qdir, n)
            fn(t)
            if not t.log:
                continue
            text = "\n".join(t.log) + "\n"
            folder = os.path.join(qdir, f"task{n:02d}")
            with open(os.path.join(folder, "output.txt"), "w") as f:
                f.write(text)
            render(text, os.path.join(folder, "output.png"),
                   f"{name} / task{n:02d} - rendered from output.txt")
            print("done", name, f"task{n:02d}", flush=True)
    print("\nPROBLEMS:\n  " + "\n  ".join(problems) if problems else "\nAll tasks built with no warnings and ran as expected.")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
