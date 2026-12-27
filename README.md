# RagiShark
Web版WireShark  
WebSocket接続しているクライアントに対し、
TSharkによるキャプチャデータを送信しまくる実験

## クライアント
- React / React DOM: 19.3.1
- TypeScript: 7.1.2（ESLint用にTypeScript 6.0.3も併用）
- パッケージマネージャー: pnpm 12.30.1（Node.js >=26）
  - `cd Client/React`
  - `pnpm install --frozen-lockfile`
  - `pnpm start`
  - リポジトリのルートから `./run_client.sh` を実行するとクライアントが起動します。

## サーバー
- TShark
- C#, .NET 9
  - 簡易(手抜き)WebSocketサーバ実装
    - 独自コマンド受信
    - データ送信
- C++23 (今はWindows専用)
  - 簡易(手抜き)WebSocketサーバ実装
    - データ送信
- Rust
  - 簡易(手抜き)WebSocketサーバ実装
    - データ送信
