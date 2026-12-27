# RagiShark Rust WebSocket サーバ

## セットアップ

Rust のツールチェーン管理には rustup を使います。  
このプロジェクトは [`rust-toolchain.toml`](./rust-toolchain.toml) で `stable` を指定しているため、  
ディレクトリ内で Cargo を実行すると stable ツールチェーンが選択されます。

- **macOS / Linux**: ターミナルで公式インストーラーを実行します。

```bash
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
```

- **Windows**: [rustup.rs](https://rustup.rs/) から `rustup-init.exe` をダウンロードして実行します。

## ビルドと実行

rustup のセットアップ後、リポジトリのルートで実行します。

```bash
cd Server/Rust/RagiSharkServerRust
rustup update stable
cargo build
cargo run
```

`rustup update stable` は stable ツールチェーンを更新します。  
新しい stable を 使いたいときにも実行してください。  
特定の Rust バージョンには固定していません。

起動後、WebSocket サーバは `ws://127.0.0.1:8080` で待ち受けます。
停止するにはターミナルで `Ctrl+C` を押してください。
