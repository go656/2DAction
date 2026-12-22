# 2DAction

C++とSDL2で作った、小さな2Dアクションゲームです。足場を跳んで進み、右端のゴールに着くとクリアです。穴に落ちるとスタートに戻ります。

## 操作

- 左右移動：カーソルキー左右、または A / D
- ジャンプ：スペース、カーソルキー上、または W
- 再開：R
- 終了：Esc

## 実装していること

- SDL_Rendererによる描画とゲームループ
- キーボード入力、重力、ジャンプ
- 文字列で書いたタイルマップ
- 横方向と縦方向を分けた衝突判定
- プレイヤーを追う横スクロールカメラ
- 落下時の再開とゴール判定

## ビルド

SDL2とCMakeが必要です。Windowsでvcpkgを使う場合は、たとえば次のようにビルドできます。

```bat
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build build --config Release
build\Release\sdl2_action.exe
```

SDL2が通常の検索パスにある環境では、ツールチェーンファイルの指定は不要です。
