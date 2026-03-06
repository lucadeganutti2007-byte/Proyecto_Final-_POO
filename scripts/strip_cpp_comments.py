from pathlib import Path


EXCLUDE_DIRS = {"debug.w32", "release.w32", "dist_test2", "installer", ".git", ".vs", "build", "dist"}
EXTS = {".cpp", ".h"}


def strip_comments(text: str) -> str:
    out = []
    i = 0
    n = len(text)
    state = "normal"

    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ""

        if state == "normal":
            if ch == "/" and nxt == "/":
                state = "line_comment"
                i += 2
                continue
            if ch == "/" and nxt == "*":
                state = "block_comment"
                i += 2
                continue
            if ch == '"':
                state = "string"
                out.append(ch)
                i += 1
                continue
            if ch == "'":
                state = "char"
                out.append(ch)
                i += 1
                continue
            out.append(ch)
            i += 1
            continue

        if state == "string":
            out.append(ch)
            if ch == "\\" and i + 1 < n:
                out.append(text[i + 1])
                i += 2
                continue
            if ch == '"':
                state = "normal"
            i += 1
            continue

        if state == "char":
            out.append(ch)
            if ch == "\\" and i + 1 < n:
                out.append(text[i + 1])
                i += 2
                continue
            if ch == "'":
                state = "normal"
            i += 1
            continue

        if state == "line_comment":
            if ch == "\n":
                out.append("\n")
                state = "normal"
            i += 1
            continue

        if state == "block_comment":
            if ch == "\n":
                out.append("\n")
                i += 1
                continue
            if ch == "*" and nxt == "/":
                state = "normal"
                i += 2
                continue
            i += 1
            continue

    return "".join(out)


def should_process(path: Path) -> bool:
    if path.suffix.lower() not in EXTS:
        return False
    return not any(part in EXCLUDE_DIRS for part in path.parts)


def main() -> None:
    root = Path.cwd()
    changed = []
    for path in sorted(root.rglob("*")):
        if not path.is_file() or not should_process(path):
            continue
        original = path.read_text(encoding="utf-8", errors="ignore")
        stripped = strip_comments(original)
        if stripped != original:
            path.write_text(stripped, encoding="utf-8")
            changed.append(path)

    print(f"Archivos modificados: {len(changed)}")
    for p in changed:
        print(p)


if __name__ == "__main__":
    main()
