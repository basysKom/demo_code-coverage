#!/usr/bin/env python3
"""Generates the "which binary compiles which source file" diagrams for post.md.

    python3 generate.py    # writes none.svg, instrument-all.svg, baseline-test.svg
"""
from pathlib import Path

SOURCES = ["Circle.cpp", "Rectangle.cpp", "Triangle.cpp", "InputParser.cpp",
           "OutputFormatter.cpp", "ShapeFactory.cpp", "main.cpp"]
ALL_BUT_MAIN = SOURCES[:-1]

# binary -> compiled sources, taken from code/CMakeLists.txt and code/tests/CMakeLists.txt
TESTS = {
    "circle_unittest": ["Circle.cpp"],
    "rectangle_unittest": ["Rectangle.cpp"],
    "triangle_unittest": ["Triangle.cpp"],
    "io_unittest": ["Circle.cpp", "InputParser.cpp", "OutputFormatter.cpp"],
}
APP = ("ShapeCalculator", SOURCES)
BASELINE = ("baseline_unittest", ALL_BUT_MAIN)

# Whether a binary is run by ctest. Only executed binaries produce .gcda files.
RUN_BY_TESTS = set(TESTS) | {BASELINE[0]}

SETUPS = {
    "none": {
        "title": "Only the test binaries are instrumented",
        "binaries": [*TESTS.items(), APP],
        "instrumented": set(TESTS),
    },
    "instrument-all": {
        "title": "Solution 1: the application is instrumented as well",
        "binaries": [*TESTS.items(), APP],
        "instrumented": set(TESTS) | {APP[0]},
    },
    "baseline-test": {
        "title": "Solution 2: a baseline test compiles every source file",
        "binaries": [*TESTS.items(), BASELINE, APP],
        "instrumented": set(TESTS) | {BASELINE[0]},
    },
}

# colors
INK = "#1f2328"
MUTED = "#6e7781"
STATUS = {  # stroke, fill, label
    "covered": ("#1a7f37", "#dafbe1", "100%"),
    "zero": ("#9a6700", "#fff8c5", "0%"),
    "missing": ("#cf222e", "#ffebe9", "not in report"),
}
INSTR = ("#0969da", "#ddf4ff")
PLAIN = ("#8c959f", "#f6f8fa")
EDGE_INSTR = "#0969da"
EDGE_PLAIN = "#c9ced4"

W = 800
ROW = 50
BOX_H = 38
SRC_X, SRC_W = 40, 260
BIN_X, BIN_W = 540, 220
TOP = 76
FONT = "font-family=\"'Noto Sans', 'DejaVu Sans', Helvetica, Arial, sans-serif\""


def status_of(src, binaries, instrumented):
    """covered: compiled into an instrumented binary that a test runs and exercises it.
    zero: has a .gcno, but no test executes its code.
    missing: not compiled into any instrumented binary - no .gcno at all."""
    exercised = {s for name, srcs in binaries if name in TESTS and name in instrumented for s in srcs}
    has_gcno = any(src in srcs for name, srcs in binaries if name in instrumented)
    if src in exercised:
        return "covered"
    return "zero" if has_gcno else "missing"


def esc(text):
    return text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def render(key, setup):
    binaries, instrumented = setup["binaries"], setup["instrumented"]
    rows = max(len(SOURCES), len(binaries))
    body_h = rows * ROW
    legend_y = TOP + body_h + 24
    height = legend_y + 64

    src_y = {s: TOP + (body_h - len(SOURCES) * ROW) / 2 + i * ROW for i, s in enumerate(SOURCES)}
    bin_y = {b: TOP + (body_h - len(binaries) * ROW) / 2 + i * ROW for i, (b, _) in enumerate(binaries)}

    out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {height}" '
           f'width="{W}" height="{height}" {FONT}>',
           f'<rect width="{W}" height="{height}" fill="#ffffff"/>',
           f'<text x="{SRC_X}" y="34" font-size="18" font-weight="600" fill="{INK}">{esc(setup["title"])}</text>',
           f'<text x="{SRC_X}" y="60" font-size="12" fill="{MUTED}">source file</text>',
           f'<text x="{BIN_X}" y="60" font-size="12" fill="{MUTED}">binary</text>']

    # edges first, instrumented ones on top
    edges = []
    for name, srcs in binaries:
        inst = name in instrumented
        for s in srcs:
            x1, y1 = SRC_X + SRC_W, src_y[s] + BOX_H / 2
            x2, y2 = BIN_X, bin_y[name] + BOX_H / 2
            mx = (x1 + x2) / 2
            color, width = (EDGE_INSTR, 1.6) if inst else (EDGE_PLAIN, 1.2)
            edges.append((inst, f'<path d="M{x1},{y1} C{mx},{y1} {mx},{y2} {x2},{y2}" '
                                f'fill="none" stroke="{color}" stroke-width="{width}"/>'))
    out += [e for _, e in sorted(edges, key=lambda e: e[0])]

    for s in SOURCES:
        stroke, fill, label = STATUS[status_of(s, binaries, instrumented)]
        y = src_y[s]
        dash = ' stroke-dasharray="5 3"' if label == STATUS["missing"][2] else ""
        out += [f'<rect x="{SRC_X}" y="{y}" width="{SRC_W}" height="{BOX_H}" rx="6" '
                f'fill="{fill}" stroke="{stroke}" stroke-width="1.5"{dash}/>',
                f'<text x="{SRC_X + 12}" y="{y + 24}" font-size="14" fill="{INK}">{s}</text>',
                f'<text x="{SRC_X + SRC_W - 12}" y="{y + 24}" font-size="12" font-weight="600" '
                f'fill="{stroke}" text-anchor="end">{label}</text>']

    for name, _ in binaries:
        inst = name in instrumented
        stroke, fill = INSTR if inst else PLAIN
        y = bin_y[name]
        note = "--coverage" if inst else "not instrumented"
        if name not in RUN_BY_TESTS:
            note += ", not run"
        out += [f'<rect x="{BIN_X}" y="{y}" width="{BIN_W}" height="{BOX_H}" rx="6" '
                f'fill="{fill}" stroke="{stroke}" stroke-width="1.5"/>',
                f'<text x="{BIN_X + 12}" y="{y + 16}" font-size="14" fill="{INK}">{name}</text>',
                f'<text x="{BIN_X + 12}" y="{y + 31}" font-size="11" fill="{MUTED}">{note}</text>']

    # legend
    x = SRC_X
    for key_, text in [("covered", "executed by a test"),
                       ("zero", "in report, 0% executed"),
                       ("missing", "no .gcno — invisible")]:
        stroke, fill, _ = STATUS[key_]
        dash = ' stroke-dasharray="5 3"' if key_ == "missing" else ""
        out += [f'<rect x="{x}" y="{legend_y}" width="16" height="16" rx="3" fill="{fill}" '
                f'stroke="{stroke}" stroke-width="1.5"{dash}/>',
                f'<text x="{x + 24}" y="{legend_y + 13}" font-size="12" fill="{INK}">{text}</text>']
        x += 200
    y2 = legend_y + 30
    out += [f'<line x1="{SRC_X}" y1="{y2 + 8}" x2="{SRC_X + 16}" y2="{y2 + 8}" stroke="{EDGE_INSTR}" stroke-width="2"/>',
            f'<text x="{SRC_X + 24}" y="{y2 + 12}" font-size="12" fill="{INK}">compiled with coverage</text>',
            f'<line x1="{SRC_X + 200}" y1="{y2 + 8}" x2="{SRC_X + 216}" y2="{y2 + 8}" stroke="{EDGE_PLAIN}" stroke-width="2"/>',
            f'<text x="{SRC_X + 224}" y="{y2 + 12}" font-size="12" fill="{INK}">compiled without coverage</text>']

    out.append("</svg>")
    return "\n".join(out) + "\n"


if __name__ == "__main__":
    here = Path(__file__).parent
    for key, setup in SETUPS.items():
        (here / f"{key}.svg").write_text(render(key, setup))
