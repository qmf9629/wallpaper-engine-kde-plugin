# v0.9.3

## 中文

修复 Wallpaper Engine 更新后，部分场景壁纸粒子特效无法正常显示的问题，例如飘雪和枫叶落下。

新版粒子着色器使用了插件此前未识别的类型转换宏与条件编译 include；这些情况现在可以正确解析和编译。场景渲染器没有可供软粒子混合使用的深度纹理，因此会为这类材质关闭软混合，避免粒子着色器编译失败。同时上传粒子近端淡出平面参数，避免几何着色器粒子被完全淡出。

保留简体中文界面、网页本地资源访问修复、时钟比例修复和音频响应强度设置。Arch 包仍只在个人仓库发布，未提交到 AUR。

## English

Fixes scene particle effects that stopped rendering after a Wallpaper Engine update, including falling snow and leaves.

The shader parser now handles the conversion and sampler macros and conditional includes used by newer particle shaders. Since the scene renderer does not expose a sampleable depth texture for soft-particle blending, those materials now disable that feature instead of failing shader compilation. The renderer also uploads the particle near-fade plane uniform so geometry-shader particles do not become fully transparent.

The Simplified Chinese interface, WebEngine local-resource fix, clock scaling fix, and audio response strength setting are retained. The Arch package is published only in this personal repository and is not submitted to the AUR.

## Install

Arch x86_64 asset: `wallpaper-engine-kde-plugin-git-zh_cn-0.9.3-1-x86_64.pkg.tar.zst`.
Download the package and `SHA256SUMS` from the [GitHub v0.9.3 release](https://github.com/qmf9629/wallpaper-engine-kde-plugin/releases/tag/v0.9.3), then run:

```sh
sha256sum -c SHA256SUMS
sudo pacman -U ./wallpaper-engine-kde-plugin-git-zh_cn-0.9.3-1-x86_64.pkg.tar.zst
systemctl --user restart plasma-plasmashell.service
```

## Validation

- Clean release build completed.
- All four `backend_scene` CTest suites passed, including regressions for updated particle shader parsing, unavailable depth textures, and the particle near-fade uniform.
- Plasma loaded the Hu Tao scene without shader compilation errors.
