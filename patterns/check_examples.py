#!/usr/bin/env python3
"""Compile and run the independent C++17 examples in a temporary folder."""
from __future__ import annotations

import shutil
import subprocess
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent


def main() -> None:
    compiler = shutil.which("g++")
    if compiler is None:
        raise SystemExit("g++ が見つかりません。Qt Creatorのキット/コンパイラを確認してください。")
    files = sorted(HERE.glob("[0-9][0-9]_*.cpp"))
    if not files:
        raise SystemExit("サンプルがありません。")
    with tempfile.TemporaryDirectory(prefix="cpp_exam_patterns_") as tmp:
        for source in files:
            binary = Path(tmp) / source.stem
            build = subprocess.run([compiler, "-std=c++17", "-Wall", "-Wextra", "-pedantic",
                                    str(source), "-o", str(binary)], text=True, capture_output=True)
            if build.returncode:
                raise SystemExit(f"{source.name}: コンパイル失敗\n{build.stderr}")
            run = subprocess.run([str(binary)], text=True, capture_output=True)
            if run.returncode:
                raise SystemExit(f"{source.name}: 実行失敗\n{run.stderr}")
            print(run.stdout.strip())
    print(f"{len(files)}例すべて成功")


if __name__ == "__main__":
    main()
