# NextControl（AERONEXT カスタム QGroundControl）

本家 `custom-example` をベースに、AERONEXT のブランドに合わせたカスタムビルドです。

- アプリ名: `NextControl`（`cmake/CustomOverrides.cmake`）
- 配色: AERONEXT コーポレートサイトの配色（`src/CustomPlugin.cc` の `paletteOverride`）

## ビルド

フォルダ名を `custom` にリネームする必要はありません。

### Docker（Linux / AppImage）

```bash
bash custom-aeronext/deploy/docker/build-linux.sh          # Release
bash custom-aeronext/deploy/docker/build-linux.sh Debug
```

成果物はリポジトリ直下の `build/` に出力されます。

### ローカル

```bash
cmake --preset Linux -DQGC_CUSTOM_DIR=custom-aeronext
cmake --build build
```

ベースにした本家サンプルの詳細は `custom-example/README.md` と
[QGC Dev Guide](https://docs.qgroundcontrol.com/master/en/qgc-dev-guide/custom_build/custom_build.html) を参照してください。
