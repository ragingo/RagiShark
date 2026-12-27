# RagiShark

ブラウザからTSharkのキャプチャ結果を表示する実験用プロジェクトです。
クライアントはWebSocketでサーバーへ接続し、サーバーはTSharkのパケットデータをリアルタイムに送信します。

## 概要

- クライアント: React 19
- 通信: WebSocket
- パケット取得: TShark
- サーバー実装: C#、C++23、Rust、Swift

## クイックスタート

### 1. サーバー設定

`Server/.env.sample` を `Server/.env` としてコピーし、実装と言語・アドレス・ポートを設定します。

```bash
cp Server/.env.sample Server/.env
```

```dotenv
# CS, CPP, RS, SW
IMPL_LANG=CS
LISTEN_ADDR=127.0.0.1
LISTEN_PORT=8080
```

`run_server.sh` が起動対象として扱う実装は、現在のところC#です。

### 2. クライアント設定

```bash
cp Client/React/.env.sample Client/React/.env
```

```dotenv
WS_SERVER_URL=ws://127.0.0.1:8080
```

### 3. 起動

サーバーとクライアントを別々のターミナルで起動します。

```bash
./run_server.sh
```

```bash
./run_client.sh
```

ブラウザから表示される画面で、インターフェースの選択、キャプチャ開始、一時停止、キャプチャフィルター、クライアント側フィルターなどを操作できます。

## クライアント

### React / TypeScript

- React: 19.3.1
- React DOM: 19.3.1
- TypeScript: 7.1.2（ESLint用にTypeScript 6.0.3相当も併用）
- パッケージマネージャー: pnpm 12.30.1
- Node.js: 26以上

```bash
cd Client/React
pnpm install --frozen-lockfile
pnpm start
```

利用可能なコマンド:

```bash
pnpm start        # 開発サーバーを起動
pnpm build        # 本番ビルド
pnpm lint         # ESLintを実行
pnpm typecheck    # 型チェック
```

## サーバー

### C#

ディレクトリ: [`Server/CSharp/RagiSharkServerCS`](Server/CSharp/RagiSharkServerCS)

- .NET 11
- C#による簡易WebSocketサーバー
- インターフェース一覧、キャプチャ開始・停止・再開、キャプチャフィルター変更に対応
- TSharkを起動し、JSON形式のパケットデータをクライアントへ送信

ビルドと起動:

```bash
cd Server/CSharp/RagiSharkServerCS
dotnet build
dotnet run -- -l 127.0.0.1 -p 8080
```

macOSでは、.NET 11 SDKとWiresharkをインストールしてください。TSharkは次の場所、または`PATH`上から実行します。

```text
/Applications/Wireshark.app/Contents/MacOS/tshark
```

リポジトリルートからは次のコマンドでもビルドできます。

```bash
./build_server.sh
```

### C++23

ディレクトリ: [`Server/Cpp/RagiSharkServerCpp`](Server/Cpp/RagiSharkServerCpp)

- CMake、Ninja
- WindowsおよびmacOS向けのソケット・TShark処理を含む簡易WebSocketサーバー
- WindowsではCMakeのVisual Studioジェネレーター、macOS/LinuxではNinjaを使用

```bash
cd Server/Cpp/RagiSharkServerCpp
./build.sh
./run.sh
```

詳細は[C++サーバーのREADME](Server/Cpp/RagiSharkServerCpp/README.md)を参照してください。

### Rust

ディレクトリ: [`Server/Rust/RagiSharkServerRust`](Server/Rust/RagiSharkServerRust)

- Rust stable
- Cargoによるビルド
- macOS、Linux、Windows向けの簡易WebSocketサーバー実装

```bash
cd Server/Rust/RagiSharkServerRust
rustup update stable
cargo build
cargo run
```

起動後は `ws://127.0.0.1:8080` を待ち受けます。セットアップ方法は[RustサーバーのREADME](Server/Rust/RagiSharkServerRust/README.md)を参照してください。

### Swift

ディレクトリ: [`Server/Swift/RagiSharkServerSwift`](Server/Swift/RagiSharkServerSwift)

- Swiftによる簡易HTTP / WebSocketサーバー実装
- Xcodeプロジェクトを含む
- macOSでのTShark連携を想定
