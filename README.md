# C++ Task Manager

C++で作成したコンソール用タスク管理アプリケーションです。

## 機能
- タスクの追加・一覧表示・完了・削除
- ファイルへの自動保存・読み込み（`tasks.txt`）

## 動作環境・ビルド方法

### 必要な環境
- C++11 以降に対応したコンパイラ（`g++` など）

### ビルドと実行方法
```bash
# コンパイル
g++ task_manager.cpp -o task_manager.exe

# 実行 (Windows)
.\task_manager.exe