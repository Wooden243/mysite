# data/projects.json — 全文と逐次解説

> **役割:** 表示されるプロジェクト群のデータ。
> **入力:** 編集者が用意するJSON値。
> **出力:** Project配列。
> **設計意図:** 同じデータから一覧と個別ページを生成。

> **SHA-256:** `58efb6abd0d96134f89332d0930d21d96f2e17d31a1f3d6dc443ad4051a9ee1d`（現行ソースとの整合性確認用）

## 1. 実装ソース全文（省略なし）

```json
[
  {
    "id": 1,
    "slug": "ml-algorithms",
    "title": "Machine Learning Algorithms & Experiments",
    "subtitle": "ε-greedyによる多腕バンディットの計算実験",
    "summary": "ε-greedy法をNumPyで実装。学習率・探索率の9条件×各5,000試行を通じて、予算の推移、破産率、良腕選択率を比較。",
    "content": "機械学習アルゴリズムを理論・実装・検証の各面から記録するリポジトリ。現在の公開実装は、有限予算下の10腕バンディットで、Q値を固定学習率で逐次更新するε-greedy法。Pythonの実験コード、pytest、CSV・グラフ、数式の導出、講義グループ発表の分析を整理している。発表時と現行コードは一部条件が異なるため、結果を区別して記録している。",
    "challenge": "探索による情報獲得と、期待損失や破産による試行終了のトレードオフを、予算制約下で評価する。",
    "approach": "NumPyで独立試行をベクトル化。学習率α={0.05, 0.20, 0.80}、探索率ε={0.02, 0.10, 0.40}の9条件に対し、それぞれ5,000試行を実施し、予算期待値・破産率・良腕選択率を集計した。",
    "outcome": "公開コードの9条件ではα=0.05、ε=0.02の平均最終予算25.2536（初期予算20）、破産率9.26%。この設定での計算実験であり、一般的な最適性や独立した研究成果を主張するものではない。深層強化学習は実装していない。",
    "stack": [
      "Python",
      "NumPy",
      "pytest",
      "Monte Carlo"
    ],
    "category": "Machine Learning",
    "year": 2026,
    "date": "2026-10-27",
    "featured": true,
    "source": "https://github.com/Wooden243/ml-algorithms",
    "demo": "",
    "visual": "bandit",
    "highlights": [
      {
        "value": "10",
        "label": "選択肢（腕）"
      },
      {
        "value": "9",
        "label": "α・εの条件数"
      },
      {
        "value": "5,000",
        "label": "条件ごとの試行数"
      }
    ],
    "workflow": [
      {
        "title": "問題設定",
        "detail": "良腕の勝率0.65、残り9腕の勝率0.44。初期予算20から最大100ステップ、予算が0になると終了する。"
      },
      {
        "title": "ε-greedyと価値更新",
        "detail": "探索確率εでランダム選択し、他は推定価値最大の腕を選ぶ。報酬R∈{−1,+1}を観測後、Q ← Q + α(R−Q)で更新する。"
      },
      {
        "title": "シミュレーションと評価",
        "detail": "α∈{0.05, 0.20, 0.80}、ε∈{0.02, 0.10, 0.40}の9条件を比較。予算推移、破産率、良腕選択率を集計する。"
      }
    ],
    "resources": [
      {
        "label": "コードと実行方法",
        "url": "https://github.com/Wooden243/ml-algorithms/tree/main/multi-armed-bandit"
      },
      {
        "label": "理論と数式の導出",
        "url": "https://github.com/Wooden243/ml-algorithms/blob/main/multi-armed-bandit/docs/theory-and-derivations.md"
      },
      {
        "label": "分析レポート",
        "url": "https://github.com/Wooden243/ml-algorithms/blob/main/multi-armed-bandit/docs/presentation-analysis.md"
      },
      {
        "label": "実験結果のCSV",
        "url": "https://github.com/Wooden243/ml-algorithms/blob/main/multi-armed-bandit/results/summary.csv"
      },
      {
        "label": "予算推移のグラフ",
        "url": "https://github.com/Wooden243/ml-algorithms/blob/main/multi-armed-bandit/results/budget_paths_grid.png"
      }
    ]
  },
  {
    "id": 2,
    "slug": "chatbot",
    "title": "ChatBot — Full-Stack Web Application",
    "subtitle": "会話履歴を永続化するAIチャットアプリ",
    "summary": "Next.js・FastAPI・SQLite・OpenAI APIを接続。会話管理・履歴保存・入力検証・エラー処理・自動テストを備えたローカルWebアプリ。",
    "content": "Next.js・React・TypeScriptの画面とFastAPIのREST APIを連携したAIチャットアプリ。会話の新規作成、一覧・切替・削除、過去の会話履歴を含めたOpenAI API送信に対応し、SQLiteに会話とメッセージを保存する。",
    "challenge": "UI、REST API、DB、外部AI APIを接続し、失敗時の履歴整合性と画面の状態を適切に処理する。",
    "approach": "SQLAlchemyでConversationとMessageの1対多モデルを設計し、Pydanticで入力を検証。AI応答が成功した場合だけユーザー文とAI回答を同じトランザクションで保存する。通信エラー等をHTTPステータスへ変換し、pytestとPlaywrightでAPI・E2Eテストを構成した。",
    "outcome": "ローカル単一ユーザー向けの実装。既存の検証記録ではpytest 14件、Playwrightの正常系・キー未設定系のテストに成功。実OpenAI APIへの課金を伴う通信と公開サービスとしての運用は未検証。",
    "stack": [
      "Next.js",
      "React",
      "TypeScript",
      "FastAPI",
      "SQLite",
      "Playwright"
    ],
    "category": "Web Application",
    "year": 2026,
    "date": "2026-09-11",
    "featured": true,
    "source": "https://github.com/Wooden243/chatbot",
    "demo": "",
    "visual": "chatbot",
    "highlights": [
      {
        "value": "UI + API",
        "label": "画面とREST API"
      },
      {
        "value": "SQLite",
        "label": "会話履歴を保存"
      },
      {
        "value": "API / E2E",
        "label": "2種類のテスト"
      }
    ],
    "workflow": [
      {
        "title": "フロントエンド",
        "detail": "Next.js・React・TypeScriptで会話一覧、メッセージ表示、送信フォーム、エラー表示を構成する。"
      },
      {
        "title": "APIとデータモデル",
        "detail": "FastAPI・Pydanticで入力を検証し、SQLAlchemyのConversationとMessageをSQLiteへ永続化する。"
      },
      {
        "title": "AIとの連携",
        "detail": "会話履歴をOpenAI APIへ渡す。成功時だけユーザー文と回答を保存し、失敗時は通信・認証・利用制限などのエラーを扱う。"
      },
      {
        "title": "検証",
        "detail": "pytestでAPIなどのロジックを、Playwrightでブラウザー操作を検証する。実API通信と公開運用は検証対象外。"
      }
    ],
    "resources": [
      {
        "label": "コードとセットアップ",
        "url": "https://github.com/Wooden243/chatbot"
      },
      {
        "label": "テストと検証記録",
        "url": "https://github.com/Wooden243/chatbot/blob/main/docs/VERIFICATION.md"
      },
      {
        "label": "FastAPIの実装",
        "url": "https://github.com/Wooden243/chatbot/blob/main/backend/app/api.py"
      },
      {
        "label": "Reactの実装",
        "url": "https://github.com/Wooden243/chatbot/tree/main/frontend/src"
      }
    ]
  },
  {
    "id": 3,
    "slug": "word-vector-game",
    "title": "言葉で最大化しろ！",
    "subtitle": "300次元の単語ベクトルで遊ぶ日本語ゲーム",
    "summary": "お題に二語を加え、三語のベクトルが原点と作る四面体の体積を競うゲーム。得点の差を3Dで可視化しました。",
    "content": "大学の授業で制作。お題が「猫」なら、「犬・鳥」と「契約・銀河」のどちらが高得点になるか。単語の組み合わせを変えながら、ベクトルの向きと得点の関係を試せます。",
    "challenge": "300次元で計算した得点の根拠を、三語の角度や体積を保ったまま画面で見せるにはどうすればよいか。",
    "approach": "fastTextの日本語ベクトルを単位長にそろえ、修正グラム・シュミット法で三語が張る空間の正規直交基底を構成。各語をこの基底で表し、四面体の体積を求めました。",
    "outcome": "「猫・犬・鳥」は0.1133、「猫・契約・銀河」は0.1586。お題「猫」で漢字語から無作為に二語を選んだ300組の中央値も0.1602と、上限の約96%でした。この条件では高得点同士の差が小さく、得点の見せ方に改善の余地があります。",
    "stack": [
      "Python",
      "fastText",
      "JavaScript",
      "SQLite",
      "線形代数"
    ],
    "category": "Natural Language Processing",
    "year": 2026,
    "date": "2026-12-13",
    "featured": true,
    "source": "https://github.com/Wooden243/word-vector-game",
    "demo": "",
    "visual": "vectors",
    "highlights": [
      {
        "value": "60,000",
        "label": "収録語数"
      },
      {
        "value": "300",
        "label": "単語ベクトルの次元数"
      },
      {
        "value": "1/6",
        "label": "体積の理論上限"
      }
    ],
    "workflow": [
      {
        "title": "単語を照合",
        "detail": "表記をNFKCで正規化し、SQLiteから読み込んだ語彙と照合します。"
      },
      {
        "title": "立体を描画",
        "detail": "三語と原点を3Dで表示。直交時の最大値や同一平面上での体積ゼロなどを単体テストで検証しました。"
      },
      {
        "title": "得点分布を確認",
        "detail": "乱数シードを42に固定し、「猫」「海」「学校」の各300組で得点の差を比較しました。"
      }
    ],
    "resources": [
      {
        "label": "座標変換と体積",
        "url": "https://github.com/Wooden243/word-vector-game/blob/main/geometry.py"
      },
      {
        "label": "単体テスト",
        "url": "https://github.com/Wooden243/word-vector-game/blob/main/test_game.py"
      },
      {
        "label": "実験条件",
        "url": "https://github.com/Wooden243/word-vector-game/blob/main/experiment.py"
      },
      {
        "label": "得点の集計結果",
        "url": "https://github.com/Wooden243/word-vector-game/blob/main/results.txt"
      }
    ]
  },
  {
    "id": 4,
    "slug": "rondomer",
    "title": "Rondomer",
    "subtitle": "例文で学び、意味から探せる英単語帳",
    "summary": "英文の中で単語の意味を考え、訳を見て自己採点。文字列検索と多言語MiniLMを組み合わせ、言い換えからも復習したい語を探せます。",
    "content": "大学の授業で制作した一人用の英語学習アプリです。複数のリストで同じ単語の成績を共有し、途中の問題はリストごとに保存。気になる例文はブックマークして、周回の成績に影響を与えずに復習できます。",
    "challenge": "「顧客」と登録した語を「お客さん」としか思い出せない場合でも、学習した単語や例文を見つけられるようにしたい。",
    "approach": "完全一致、部分一致を優先し、多言語MiniLMの文ベクトルで候補を補います。ONNX RuntimeでCPU推論を行い、計算済みのベクトルは再利用します。",
    "outcome": "試験対策のデモ30語で「顧客」「お客さん」「customer」を検索すると、いずれも先頭は client でした。確認範囲はこの3例で、語彙全体の検索精度は未評価です。",
    "stack": [
      "Flask",
      "SQLite",
      "MiniLM",
      "ONNX Runtime",
      "Python",
      "JavaScript"
    ],
    "category": "Web Application",
    "year": 2026,
    "date": "2026-12-13",
    "featured": true,
    "source": "https://github.com/Wooden243/rondomer",
    "demo": "",
    "visual": "rondomer",
    "highlights": [
      {
        "value": "30語",
        "label": "検索確認用の語彙"
      },
      {
        "value": "日・英",
        "label": "検索に使える言語"
      },
      {
        "value": "CPU",
        "label": "文ベクトルの推論環境"
      }
    ],
    "workflow": [
      {
        "title": "例文を選ぶ",
        "detail": "Tatoebaから例文を取得し、通信に失敗した場合は保存済みの例文を使います。"
      },
      {
        "title": "採点と記録",
        "detail": "参考訳を見て自己採点し、SQLiteに記録。通常版と発表デモは別のデータベースで管理します。"
      },
      {
        "title": "復習する",
        "detail": "保存した単語や例文から、文字列の一致と意味の近さに基づいて各5件まで表示します。"
      }
    ],
    "resources": [
      {
        "label": "学習履歴と出題処理",
        "url": "https://github.com/Wooden243/rondomer/blob/main/app.py"
      },
      {
        "label": "例文取得と翻訳",
        "url": "https://github.com/Wooden243/rondomer/blob/main/services.py"
      },
      {
        "label": "意味検索",
        "url": "https://github.com/Wooden243/rondomer/blob/main/saved_search.py"
      },
      {
        "label": "検索の再現スクリプト",
        "url": "https://github.com/Wooden243/rondomer/blob/main/verify_search.py"
      }
    ]
  },
  {
    "id": 5,
    "slug": "framecheck",
    "title": "FrameCheck — C Systems Programming & Binary Validation",
    "subtitle": "C言語による長さ付きバイナリの検査・境界条件の実装演習",
    "summary": "C11・Linuxで分割コンパイル、バイト集計、2バイトの長さ復元、境界検査、ファイル読み取りを学習。実装演習と再現可能な参考CLIを整理。",
    "content": "長さ付きバイナリ形式を題材とするシステムプログラミングの実装演習。分割コンパイル、配列とポインタ、size_tによる有効長管理、ビッグエンディアンの復元、出力引数、fread・ferror・feofを扱った。公開コードは講義例に基づきAIで再構成した参考CLIであり、本人のWSL上の原本は未収録。",
    "challenge": "外部データの宣言長を信用せず、読み取り可能な範囲、本文の容量、実際の読み取り量を区別する。異常入力を成功と誤報せず、取得したファイル資源を解放する。",
    "approach": "演習で指定範囲内の255の集計、有効長のテスト、上限600バイトのヘッダー判定などを実装・修正。参考CLIは先頭2バイトの宣言長（0〜1024）を復元し、本文不足・余り・I/O失敗を分類する。成功時のみ本文長と0バイト数を表示する。",
    "outcome": "学習記録上、バイト集計・有効長テスト・長さ判定のコード検証を確認。上限600の判定は講師側で全65,536通りの宣言長を検査。公開参考CLIは別途GCCで12条件を再検証し、stdout・stderr・終了値が一致。本文読み取り演習の本人実測・独力習得は未確認。TCP・TLS・wolfSSL APIは対象外。",
    "stack": [
      "C11",
      "Linux",
      "GCC",
      "Binary I/O",
      "Boundary Testing"
    ],
    "category": "Systems Programming",
    "year": 2026,
    "date": "2026-12-14",
    "featured": true,
    "source": "https://github.com/Wooden243/mysite/tree/main/examples/framecheck",
    "demo": "",
    "visual": "generic",
    "highlights": [
      {
        "value": "2 B",
        "label": "参考CLIのヘッダー長"
      },
      {
        "value": "65,536",
        "label": "宣言長の講師側検査（演習）"
      },
      {
        "value": "12/12",
        "label": "公開参考CLIの再検証"
      }
    ],
    "workflow": [
      {
        "title": "バイト列と有効長",
        "detail": "配列、ポインタ、size_tを使い、指定した範囲だけを集計。NULで処理を打ち切らない。"
      },
      {
        "title": "ヘッダーの復元・検査",
        "detail": "先頭2バイトの存在を確認し、シフトとORで長さを復元。上限・容量を検査する。"
      },
      {
        "title": "ファイルの読み取り",
        "detail": "参考CLIではfreadの戻り値とferror・feofで本文不足や余分なデータを区別し、成否にかかわらずfcloseする。"
      },
      {
        "title": "検証と実装範囲",
        "detail": "演習の講師側検証記録と、公開参考CLIの12ケースの再実行を区別。AI支援範囲と未検証事項を記載。"
      }
    ],
    "resources": [
      {
        "label": "成果物の構成・演習範囲",
        "url": "https://github.com/Wooden243/mysite/blob/main/examples/framecheck/README.md"
      },
      {
        "label": "参考CLIのコード（AI再構成）",
        "url": "https://github.com/Wooden243/mysite/blob/main/examples/framecheck/framecheck.c"
      },
      {
        "label": "再現テスト",
        "url": "https://github.com/Wooden243/mysite/blob/main/examples/framecheck/verify.py"
      },
      {
        "label": "検証結果と制約",
        "url": "https://github.com/Wooden243/mysite/blob/main/examples/framecheck/VERIFICATION.md"
      }
    ]
  }
]
```

## 2. 上から順番の行・ブロック解説

以下のL番号は上記実装の**実際の物理行番号**と対応する。説明は複数行で一つの役割を成す処理をひとまとまりにしている。

### L1–L17

```json
[
  {
    "id": 1,
    "slug": "foodie-finder",
    "title": "FoodieFinder",
    "subtitle": "A calmer way to explore nearby places",
    "summary": "A restaurant discovery interface with helpful filters and an uncluttered mobile layout.",
    "content": "FoodieFinder is a fictional demonstration project that explores how a restaurant discovery experience could be structured. Users can scan location cards, refine a result list, and compare a few useful details. The goal of the design exercise is to practice clear information hierarchy, stateful controls, and a mobile-first browsing flow.",
    "challenge": "Help users narrow a long list of places without losing the context of their search.",
    "approach": "Separate the filter state from visual presentation and prioritize readable result cards.",
    "outcome": "A frontend concept that demonstrates filter-driven UI and responsive layouts. This is sample work, not a deployed commercial product.",
    "stack": ["HTML", "CSS", "JavaScript"],
    "category": "Web App",
    "year": 2026,
    "date": "2026-04-10",
    "featured": true,
    "source": "",
```

- `import`/`from`は外部モジュールの定義をこのファイルから利用する宣言。読み込みと名前の衝突を制御する。
- `slug`はリンク先で対象プロジェクトを選択するための安定したURL識別子。
- `featured`がtrueの項目はホームのおすすめ候補になる。

### L18–L34

```json
    "demo": "",
    "visual": "finder"
  },
  {
    "id": 2,
    "slug": "budget-master",
    "title": "BudgetMaster",
    "subtitle": "Bring your budget into focus",
    "summary": "A personal finance dashboard concept with simple charts and straightforward categories.",
    "content": "BudgetMaster is a fictional user-interface case study. The concept turns a set of transactions into useful summaries so that a person can see where a budget is going. It illustrates the difference between raw data, computed metrics, and the visual layer used to present them.",
    "challenge": "Make financial numbers accessible without overwhelming a first-time visitor.",
    "approach": "Use a restrained visual hierarchy, category labels, and lightweight data transformation functions.",
    "outcome": "A prototype design demonstrating understandable data presentation; no real accounts or financial data are connected.",
    "stack": ["JavaScript", "JSON", "CSS"],
    "category": "Data UI",
    "year": 2026,
    "date": "2026-02-16",
```

- `slug`はリンク先で対象プロジェクトを選択するための安定したURL識別子。

### L35–L51

```json
    "featured": true,
    "source": "",
    "demo": "",
    "visual": "budget"
  },
  {
    "id": 3,
    "slug": "fit-track",
    "title": "FitTrack",
    "subtitle": "Small improvements, clearly measured",
    "summary": "A workout log interface that makes progress entries easy to scan and maintain.",
    "content": "FitTrack is a fictional product exercise based on a simple idea: recording regular activity should take less effort than the activity itself. The mock product uses lists, summary cards, and straightforward interactions, with particular attention to keyboard navigation and compact mobile layouts.",
    "challenge": "Represent repeated activity in a format that is quick to understand.",
    "approach": "Make recent logs and the next action prominent, with clear empty and loading states.",
    "outcome": "A UI concept illustrating interaction design and accessible information grouping.",
    "stack": ["HTML", "CSS", "Accessibility"],
    "category": "Web App",
```

- `slug`はリンク先で対象プロジェクトを選択するための安定したURL識別子。
- `featured`がtrueの項目はホームのおすすめ候補になる。

### L52–L68

```json
    "year": 2025,
    "date": "2025-11-25",
    "featured": true,
    "source": "",
    "demo": "",
    "visual": "fitness"
  },
  {
    "id": 4,
    "slug": "code-collab",
    "title": "CodeCollab",
    "subtitle": "A shared space for better code reviews",
    "summary": "A collaborative review dashboard concept with comments, diff summaries, and status cues.",
    "content": "CodeCollab is a fictional interface study of peer review workflows. It demonstrates how related pieces of information can be grouped so a reader can move between changed files, comments, and review status without losing context.",
    "challenge": "Keep complex review information understandable across screen sizes.",
    "approach": "Use separate panels, semantic status labels, and an adaptive layout.",
    "outcome": "A static design study for team workflows, with no actual code-hosting integration.",
```

- `slug`はリンク先で対象プロジェクトを選択するための安定したURL識別子。
- `featured`がtrueの項目はホームのおすすめ候補になる。

### L69–L85

```json
    "stack": ["UI Design", "JavaScript", "CSS"],
    "category": "Developer Tools",
    "year": 2025,
    "date": "2025-08-03",
    "featured": false,
    "source": "",
    "demo": "",
    "visual": "collab"
  },
  {
    "id": 5,
    "slug": "travel-planner",
    "title": "TravelPlanner",
    "subtitle": "A useful overview for your next trip",
    "summary": "A trip-planning concept with organized destinations, notes, and a simple itinerary.",
    "content": "TravelPlanner is a fictional case study showing how a compact itinerary could be organized as structured data. The concept focuses on a readable timeline, basic metadata, and flexible cards that work well on a small screen.",
    "challenge": "Show destination details and a multi-stop plan without clutter.",
```

- `slug`はリンク先で対象プロジェクトを選択するための安定したURL識別子。
- `featured`がtrueの項目はホームのおすすめ候補になる。

### L86–L97

```json
    "approach": "Store itinerary data separately from page markup and render it through reusable components.",
    "outcome": "A sample interface intended for demonstration, not a live booking service.",
    "stack": ["JSON", "JavaScript", "Responsive CSS"],
    "category": "Data UI",
    "year": 2025,
    "date": "2025-05-14",
    "featured": false,
    "source": "",
    "demo": "",
    "visual": "travel"
  }
]
```

- `import`/`from`は外部モジュールの定義をこのファイルから利用する宣言。読み込みと名前の衝突を制御する。
- `featured`がtrueの項目はホームのおすすめ候補になる。

## 3. 主要な設計ポイントを深く理解する

### `id`/`slug`

内部識別とURL識別を分離。idは正の安全な整数、slugは重複しない小文字英数字とハイフン。

### `title`/`summary`/`content`

カード用タイトル・短い説明・詳細ページの本文を分離している。

### `challenge`/`approach`/`outcome`

問題・取り組み方・結果を独立した節にするためのフィールド。

### `category`/`stack`

カテゴリはフィルタ条件、stackは検索対象とタグ表示に使う。

### `featured`/`date`

ホームに表示するかどうかをfeaturedで指定し、dateで並べ替えを行う。

### `source`/`demo`/`visual`

空のURLはボタンに出さない。visualはCSSモックテーマ用。公開コードに基づく実装・検証内容を記述する。

## 4. 入力から出力まで追跡する例

`search.value = "NumPy"`, `activeCategory = "All"`なら、現在の2件からml-algorithmsの1件を取り出す。検索文字列を空にすると2件に戻る。

## 5. 自己確認ポイント

- このファイルは「表示されるプロジェクト群のデータ」を担当し、どこから読み込まれるか。
- 重要な入力値の型・経路と、成功時に返す値またはDOM変化を説明できるか。
- エラー・入力なし・不正な値が来た場合の処理が分かるか。
- 同じ機能を別ファイルへ移すときに、依存関係も更新する必要があることを理解したか。
- 原本を変更したら本教材の全文とSHA-256も更新すべきことを理解したか。

