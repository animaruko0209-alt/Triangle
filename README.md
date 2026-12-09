# DirectX 11 テクスチャ・点光源・鏡面反射デモ

Visual Studio 2022 / Windows SDK / DirectXTK (NuGet) を使用します。
`Project1.sln` の Debug / x64 をビルドしてください。PNGとModelsフォルダーはビルド先にもコピーされます。
画像とモデルは作業フォルダー、次に実行ファイルのフォルダーから検索します。

- 円柱は底面・上面・側面の頂点を分け、底面と上面に平面UV、側面に周回UVを設定しています。
- `check.png` / `check2.png`、`mask5b.png`、`mask5b_normal.png` を使用します。
- 点光源の拡散反射・鏡面反射を別々に計算し、距離 / 照射範囲によって減衰します。
- 円柱は金色の反射、立方体・直方体は黄色い材質と白い反射、奥の円柱は白い反射です。
- 点光源の `pointLightRange`、`pointLightIntensity`、`pointLightColor` と、材質の
  `specularColor`、`specularPower`、`specularIntensity` は `FileName.cpp` で設定できます。

| 操作 | 動作 |
| --- | --- |
| 左ドラッグ | 原点の周囲で視点を回転 |
| ホイール、I / O | カメラの距離を変更 |
| A / D / W / S | カメラを左右 / 上下に移動 |
| H | カメラを初期位置に戻す |
| 右ドラッグ | 点光源をX / Z方向に移動 |
| J / L | 点光源を左右に移動 |
| K | 点光源を初期位置に戻す |
| 9 / 0 | OBJから読み込んだ立方体 / 球 |
| T | テクスチャ付きサイコロ（dice2.obj、初期表示） |
| U | ZIPのサッカーボール（soccer_ball.obj、通常表示） |
| M | MTL材質付き多面体（platonic_m.obj） |
| P | OBJから読み込んだ多面体（platonic.obj） |
| R | 4体のOBJ衝突デモと通常表示を切り替え |
| Enter | OBJターゲットゲームを開始・やり直す |
| Space | ゲーム中に赤い弾丸モデルを発射 |
| Y / N | リザルト画面で再開 / 終了 |
| Esc | ゲームから通常表示に戻る |
| C | 立方体 (1 × 1 × 1) |
| V / B / N | 直方体 (1 × 2 × 3 / 2 × 3 × 1 / 3 × 1 × 2) |
| 3〜8 | 手前の円柱の角数を変更 |
| 矢印キー | 手前の円柱を移動 |
| 1 / 2 | 手前の円柱を縮小 / 拡大 |
| F / G | 手前の円柱を奥 / 手前に移動 |
| X / Y / Z | 円柱の回転軸を変更 |
| Q | 終了 |

立方体・直方体の位置、回転軸、回転速度は共通です。光源位置は小さな発光マーカーで表示します。
Bは資料に合わせて直方体切り替えに使用し、従来の後退操作はGに移しています。

参考資料: `MkCylinder_Vertex3_new.pdf`、`DirectX11_Diffuse_Specular4.pdf`。

## OBJモデル

`Models/cube.obj`、`Models/sphere.obj` と、ZIP内の `Models/platonic.obj` は添付データをそのまま収録しています。
9 / 0 / Pキーで左側の回転オブジェクトを立方体 / 球 / 多面体のOBJモデルに切り替え、Cで生成した立方体に戻せます。
位置・回転速度・PNG材質は共通です。OBJの元データは保持し、表示時に中心と大きさを揃えます。
多角形の三角形化、UVのV反転、法線の読み込み、接線とUVの向きの計算を行います。
法線がない場合は面法線を生成し、UVがない・重複する場合にも安定した接線を使います。
MTLがないモデルは既存のPNGと鏡面反射を使用します。

依存ライブラリは公式の [tinyobjloader](https://github.com/tinyobjloader/tinyobjloader) から取得済みです。
`third_party/tinyobjloader` にヘッダー、MITライセンス、取得コミットを同梱しています。
再ダウンロードせずビルドできます。モデルの *.obj はGitで追跡できるよう除外設定を調整しています。
参考資料: `objLoader.pdf`、今回添付の `DirectX11_OBJ_Reader.pdf`（`DirectX11_OBJ_Reader_old.pdf` は旧版）。
資料のOBJ読み込み・接線計算を既存ローダーと照合し、現在の描画処理に統合しています。

## MTL材質付きOBJ

Mキーで今回添付の `Models/platonic_m.obj` を表示します。OBJとMTLは添付データをそのまま収録しています。
OBJの `mtllib` をモデルと同じフォルダーから解決し、`usemtl` ごとに連続する三角形をまとめて描画します。
MTLの `Kd`（拡散色）、`Ks`（鏡面反射色）、`Ns`（光沢度）、`d`（出力アルファ）を反映します。
アルファブレンドは行わないため、半透明表示には対応していません。
MTLのない面は従来の材質に戻り、欠損MTLはデバッグ出力で警告します。
MTL材質の面には材質別のカラー画像・法線マップ・マスクを使用します。
添付MTLが参照する `mask6_diffuse.png` と `mask6_normal.png` はZIPに含まれていません。
画像が読み込めない場合は既定画像とMTLの色を使います。この材質の `Kd` は黒のため、その面は反射以外が黒く表示されます。
ビルド時にはOBJ・MTL・PNGをサブフォルダー構成ごと実行ファイル側のModelsフォルダーにコピーします。
参考資料: 今回添付の `DirectX11_OBJ_Reader_M.pdf` の材質読み込み・材質別描画処理。

## 材質別テクスチャとサイコロ

`DirectX11_OBJ_ReaderM2A.pdf` と `Models.zip` の追加内容を統合しました。
初期表示は `Models/dice2.obj` で、Tキーで再選択できます。M / P / 9 / 0 / C等の切り替えも使用できます。
サイコロのOBJ・MTLと `Models/textures/` の5枚の画像を元データのまま収録しています。

- `map_Kd` と `bump` を読み込み、材質バッチごとにカラー画像・法線マップ・マスクを切り替えます。
- 画像はMTLと同じフォルダー、次にその `textures/` フォルダーから検索します。
- カラー画像の読み込みに成功した材質は白い係数で画像色を優先し、MTLの不透明度は保持します。
- 未指定・欠損画像は `diffuse_default.png` / `normal_default.png` / `mask_default.png` を使用します。欠損ファイルはデバッグ出力に記録します。
- マスク画像は `FileName.cpp` の `objMaskTexture` で設定できます。初期値は添付の `mask_default.png` です。
- 実際に面に割り当てられた材質の画像だけを読み込みます。サイコロが使う `phong5SG` は `dice2.png` と `dice2_normal.png` を参照します。
- GPU定数バッファには数値のみを転送し、画像リソースはCPU側で保持・解放します。

## OBJ衝突デモ

Rキーで材質付き多面体、サイコロ、サッカーボール、小さな赤い弾丸モデルの4体が自動で動く衝突デモに切り替えます。もう一度Rキーを押すと通常表示に戻ります。
`DirectX11_OBJ_Collision4.pdf` を参考に、4体それぞれに初期位置と速度を設定し、全6組の衝突を判定します。

- 4体は画面内の異なる領域から開始し、各モデルの初速はランダムな方向で毎秒5〜8単位です。
- 判定は描画と同じモデル正規化・拡大縮小・回転・移動を適用した頂点のワールドAABBを使用します。
- OBJ同士は最小侵入軸で押し戻し、近づいている場合だけ同質量の速度を交換します。
- 壁では位置を補正して法線方向の速度を反射します。
- 更新は最大1/120秒のサブステップに分割し、長い停止後の時間は0.05秒に制限します。
- AABBの近似判定なので、回転したモデルの見た目の隙間でも接触する場合があります。
- 資料中の `platonic2.obj` には、既存の `platonic_m.obj` を使用します。
- サッカーボールは `football3.png` と `football3_normal.png` を参照します。元のカラー画像がない場合は、モデルのUVに合わせた黒い五角形と白い六角形の画像を使います。元の画像は `Models` または `Models/textures` に置くと読み込まれます。

## OBJターゲットゲーム

`DirectX11_OBJ_Bullet4.pdf` に合わせたゲームです。Enterキーでラウンドを開始し、もう一度押すと進行中でも最初からやり直せます。Escキーで通常表示に戻ります。

- 材質付き多面体、サイコロ、サッカーボールの3体が標的です。各標的はランダムな方向へ毎秒2〜8単位の初速で動き、壁で反射します。
- 初期値はスコア0、HP100、残弾10です。Spaceキーで現在のカメラ位置から場の中心へ赤い弾丸モデルを発射し、HPを10、残弾を1減らします。10発目も発射でき、HPまたは残弾が0の状態で再びSpaceを押すとゲームオーバーです。
- 弾丸モデルは場に入った後も移動し、壁で反射します。1回の発射で複数の標的に当てられます。当たった標的は消え、以降の衝突判定から外れます。
- 命中した標的1体につき10点。画面左上にHP・スコア・残弾を表示し、HPアイコンは50未満で黄色、20未満で赤に切り替わります。HUDと結果画面は `Sprite` クラスが描画します。`Assets/impact28.spritefont` があれば優先し、既定では同梱の `Meiryo.spritefont` を使います。
- 命中地点から、添付の `Models/particle3.obj` と `Models/particle3.mtl` を使った金色の破片が25個飛び散ります。破片は元の寸法の0.2倍で、重力で落下しながら毎秒10、20、30ラジアンで各軸を回転し、1秒後に消えます。
- 3体目に命中すると破片の演出に切り替わり、最後の命中から2秒後に `GAME CLEAR` を表示します。ゲームオーバー時はすぐに結果を表示します。どちらの結果画面でも、Yで初期状態から再開し、Nでアプリを終了します。
- ゲーム中も、左ドラッグやホイールなど、上の表にあるカメラ操作を使えます。

破片モデルとクリア演出の参考資料は [DirectX11_OBJ_Bullet4.pdf](docs/DirectX11_OBJ_Bullet4.pdf) です。スプライト描画は [Sprite_h.pdf](docs/Sprite_h.pdf) と [Sprite_cpp.pdf](docs/Sprite_cpp.pdf) を参照してください。前版の資料は [DirectX11_OBJ_Bullet3.pdf](docs/DirectX11_OBJ_Bullet3.pdf) です。

## ZIPのサッカーボールと参考資料

通常表示でUキーを押すと、`Models/soccer_ball.obj` が表示されます。ZIPに `s_ball.png` が含まれていないため、モデルのUVに合わせた黒い五角形と白い六角形の画像を使います。元の `s_ball.png` と `s_ball_normal.png` は `Models` または `Models/textures` に置くと読み込まれます。

- [DirectX_OBJ_Collision2.pdf](docs/DirectX_OBJ_Collision2.pdf)
- [DirectX11_OBJ_Collision3.pdf](docs/DirectX11_OBJ_Collision3.pdf)
- [DirectX11_OBJ_Collision4.pdf](docs/DirectX11_OBJ_Collision4.pdf)
