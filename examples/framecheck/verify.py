"""Reproduce CLI checks for the AI-assisted public reference, not learner submissions."""
from pathlib import Path
import subprocess
import tempfile

SOURCE = Path(__file__).resolve().with_name("framecheck.c")


def main():
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        exe = root / "framecheck"
        subprocess.run(["gcc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic",
                        "-fsanitize=undefined", str(SOURCE), "-o", str(exe)], check=True)
        cases = [
            ("good", bytes.fromhex("00 05 41 00 42 FF 00"), 0, "OK 5 2", ""),
            ("zero", bytes.fromhex("00 00"), 0, "OK 0 0", ""),
            ("limit", bytes.fromhex("04 00") + bytes(1024), 0, "OK 1024 1024", ""),
            ("empty", b"", 1, "", "ERR short header"),
            ("short_header", b"\x00", 1, "", "ERR short header"),
            ("short_body", bytes.fromhex("00 03 41 00"), 1, "", "ERR short body"),
            ("extra", bytes.fromhex("00 01 41 00"), 1, "", "ERR trailing data"),
            ("zero_extra", bytes.fromhex("00 00 00"), 1, "", "ERR trailing data"),
            ("too_large", bytes.fromhex("04 01"), 1, "", "ERR length limit"),
            ("missing", None, 1, "", "ERR open file"),
            ("no_args", None, 1, "", "ERR usage: framecheck PATH"),
            ("directory", None, 1, "", "ERR read header"),
        ]
        for name, data, code, out, err in cases:
            path = root / (name + ".bin")
            if data is not None:
                path.write_bytes(data)
            args = [] if name == "no_args" else [str(root if name == "directory" else path)]
            result = subprocess.run([str(exe), *args], capture_output=True, text=True, timeout=5)
            actual = (result.returncode, result.stdout, result.stderr)
            expected = (code, out + "\n" if out else "", err + "\n" if err else "")
            if actual != expected:
                raise AssertionError(f"{name}: {actual!r} != {expected!r}")
            print(f"PASS {name}: {out or err} (exit {code})")
        print(f"{len(cases)}/{len(cases)} PASS")


if __name__ == "__main__":
    main()
