---
trigger: always_on
---

# Workspace Rules — 42 C++ Module 09 (STL)

## Project Snapshot
- Goal: Module 09 の ex00〜ex02 を、subjectの仕様とC++98制約を満たして実装・検証する。
- Priority: 仕様準拠 > コンパイル通過 > 出力一致 > 計算量/設計の妥当性。
- Learning mode: ユーザーの理解を優先。まず要件整理→方針→最小実装→テストの順で進める。

## Fixed Constraints (must follow)
### Language / Compiler
- C++98準拠。`c++ -Wall -Wextra -Werror -std=c++98` で通ること。:contentReference[oaicite:2]{index=2}
- 外部ライブラリ禁止（C++11以降 / Boost禁止）。:contentReference[oaicite:3]{index=3}

### Allowed / Forbidden
- 禁止関数: `*printf()`, `*alloc()`, `free()`（使用で0点）。:contentReference[oaicite:4]{index=4}
- `using namespace <ns>` と `friend` は、subjectに明示がない限り禁止（-42）。:contentReference[oaicite:5]{index=5}
- ヘッダにテンプレ以外の実装を書くのは禁止（0点）。:contentReference[oaicite:6]{index=6}
- 各ヘッダは単独インクルードでコンパイルできるよう依存includeし、include guards必須。:contentReference[oaicite:7]{index=7}

### STL / Containers (Module 09 specific)
- このモジュールは **標準コンテナの利用が必須**。手実装で避けない。:contentReference[oaicite:8]{index=8}
- **1つのexerciseで使ったコンテナは、以降のexerciseで再使用禁止**。  
  → ex00で使ったコンテナはex01/ex02で使わない。:contentReference[oaicite:9]{index=9}
- ex00, ex01 は **最低1種類のコンテナを使用**。
- ex02 は **最低2種類の異なるコンテナを使用**。:contentReference[oaicite:10]{index=10}
- コンテナ選定は最初に固定してから実装すること（後で使い回し事故を防ぐ）。

### Design Requirements
- Module 02〜09は O.C.F（Orthodox Canonical Form）必須（例外がない限り）。:contentReference[oaicite:11]{index=11}
- `new` を使う場合はリーク厳禁・所有権明確化。

## Exercise-specific Requirements

### ex00 — Bitcoin Exchange
Turn-in: `ex00/ Makefile main.cpp BitcoinExchange.{cpp,hpp}`
- Program name: `btc`
- 引数として入力ファイル1つを受け取る。
- 入力各行の形式は `YYYY-MM-DD | value`。
- valueは 0〜1000 の正の数（整数またはfloat）。
- 付属CSV（ビットコイン価格DB）を読み込み、入力のdateに対応するレートで `value * rate` を出力。
- 入力dateがDBに無い場合は **DB内の“直前（同日未満で最も近い）の日付”** を使う。
- 不正入力は行ごとにエラーメッセージを出してスキップ。
- **このexで使うコンテナ例（推奨）**: `std::map` 等の連想コンテナで date→rate を保持。  
  ※このコンテナはex01/ex02で再使用禁止。

### ex01 — Reverse Polish Notation
Turn-in: `ex01/ Makefile main.cpp RPN.{cpp,hpp}`
- Program name: `RPN`
- 引数としてRPN式（スペース区切り）を1つ受け取る。
- 数字トークンは 0〜9 の一桁のみ（結果はこの範囲に限らない）。
- 演算子 `+ - * /` に対応。
- 括弧・小数は扱わない。不正なら `Error` をstderrに出す。
- **必ずコンテナを1つ使う。**
- **このexで使うコンテナ例（推奨）**: `std::stack<int>` または `std::vector<int>` で評価スタックを実装。  
  ※ex00で使ったコンテナは使わないこと。

### ex02 — PmergeMe
Turn-in: `ex02/ Makefile main.cpp PmergeMe.{cpp,hpp}`
- Program name: `PmergeMe`
- 引数として正の整数列を受け取りソートする。
- **Ford–Johnson（merge-insert sort / merge insertion）アルゴリズムで実装することが明示必須。**
- エラー時はstderrに `Error`。
- **最低2種類の異なるコンテナを使用し、両方でソート＆時間計測する。**
- 3000個以上の整数を扱えること。
- 出力要件:
  1) `Before:` に未ソート列
  2) `After:` にソート後列
  3) コンテナ1で処理した所要時間
  4) コンテナ2で処理した所要時間  
  ※時間表示のフォーマットは自由だが、差が見える精度にする。:contentReference[oaicite:12]{index=12}
- **同じ実装を無理に汎化せず、各コンテナごとに実装するのが推奨**（subjectの助言）。:contentReference[oaicite:13]{index=13}
- **このexで使うコンテナ例（典型）**: `std::vector<int>` と `std::deque<int>` の2本立て。  
  ※ex00/ex01で使ったコンテナは再使用禁止。
- 仕様上、重複値の扱いは任意（受理/エラーどちらでもよい）。:contentReference[oaicite:14]{index=14}
- 比較回数や境界のバグで閾値超えが起きやすいので、ランダムケース反復テストを重視。:contentReference[oaicite:15]{index=15}

## Container Planning (must decide up-front)
- ex00で使うコンテナ: （例）`std::map<std::string, double>`
- ex01で使うコンテナ: （例）`std::stack<int>`
- ex02で使うコンテナ: （例）`std::vector<int>` と `std::deque<int>`
- **上記3exでコンテナ型が被っていないことを最初にチェックしてから実装開始。**

## Agent Behavior (how Antigravity should help)
- まずsubjectの要件を10行以内で再確認 → 方針 → 実装 → テストの順に出す。
- STL必須・コンテナ使い回し禁止の監視を最優先。
- 大きなリファクタは別提案にし、まず“通る最小差分”で完成させる。
- ユーザーのコードがある場合:
  1) 仕様OK/NGを明言
  2) NGなら最小修正案
  3) 防衛で聞かれるポイント（例：アルゴ選定理由）を短く添える。

## Commands / Validation
- Build: `make`
- Rebuild: `make re`
- 必須チェック:
  - `-Wall -Wextra -Werror -std=c++98` で全exが通る
  - 禁止関数／using namespace／friend／外部libなし
  - コンテナ再使用なし
  - ex00: 直前日付参照＆エラー行スキップOK
  - ex01: トークン不正・スタック不足・0除算などでError
  - ex02: Ford–Johnsonで正しくソート、3000件OK、2コンテナ時間表示OK

## Definition of Done
- subjectの全必須制約に準拠。
- STLコンテナの使い分けが守れている。
- ex02のアルゴと時間計測について口頭防衛できる。
