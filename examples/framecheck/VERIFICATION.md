# 検証結果 — 公開参考CLI

2026-12-14、AIで講義例から再構成した公開参考コードを講師環境のDebian GCC 14.2.0-19でビルド・実行。本人のWSL環境の実習答案の検証ではない。

```bash
python3 verify.py
```

ビルド設定: C11, -Wall, -Wextra, -Werror, -pedantic, -fsanitize=undefined。全条件について標準出力・標準エラー・終了値を期待値と厳密に比較した。

```text
PASS good: OK 5 2 (exit 0)
PASS zero: OK 0 0 (exit 0)
PASS limit: OK 1024 1024 (exit 0)
PASS empty: ERR short header (exit 1)
PASS short_header: ERR short header (exit 1)
PASS short_body: ERR short body (exit 1)
PASS extra: ERR trailing data (exit 1)
PASS zero_extra: ERR trailing data (exit 1)
PASS too_large: ERR length limit (exit 1)
PASS missing: ERR open file (exit 1)
PASS no_args: ERR usage: framecheck PATH (exit 1)
PASS directory: ERR read header (exit 1)
12/12 PASS
```

- [参考コード](framecheck.c) SHA-256: def29de1bed6870788d13e8f1a5e4f1cab28bc62e14df8d3a8e6b8be1c1e18a4
- [再現スクリプト](verify.py) SHA-256: 04ace311490302d53ff0f077318975f2c88f680da693a9d75c11809adebc5e8e

実行された条件で警告・UBSan診断はなかった。ディレクトリを開いた際の読み取りエラーの確認はLinuxでの結果。本文途中や末尾の実I/O障害、fclose失敗、stdoutへの書き込み障害は未再現。全入力への安全性を保証しない。学習時の個別演習（上限600の全65,536通り等）の確認は [README](README.md) に別記し、ここでの12条件に合算しない。
