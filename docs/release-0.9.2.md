# v0.9.2

## 中文

- 修复场景文字与时钟偏小：文字字号按 300 DPI 场景约定换算，继续使用 Qt 已有的桌面缩放。“胡桃”壁纸的 32 点时钟现在接近作者保存的 415 像素宽度。
- 新增设置“音频响应强度”，范围 0–10，默认 1.0。柱子跳动高度偏低时可设为 3.0；场景和网页壁纸共享增益，不改变播放音量，无需启用共享壁纸模式。
- 新增独立的 [中文 README](../README.zh-CN.md)，并与默认英文 README 互链。
- 保留中文界面及此前合并中的兼容性修复。Arch 包仍仅在个人仓库发布，没有提交到 AUR。

音频响应强度是可调设置；本版没有把此前短暂未显示频谱的现象归因于已确认的采集故障。

## English

Scene text now uses the 300-DPI point-size convention before Qt applies desktop
scaling. This fixes undersized clocks and other text layers, including the Hu Tao
wallpaper (Workshop 2887590637).

A new **Audio response strength** setting adjusts the shared scene/web spectrum
gain, independently of playback volume. The default is 1.0; try 3.0 for bars that
barely move. Values remain in the 0–1 range, and silent input remains zero. The
setting applies across screens even with shared wallpaper mode disabled.

The default English README links to a separate Simplified Chinese README.
The Arch package remains a personal build, not an AUR submission.

## Install

Arch x86_64 asset: `wallpaper-engine-kde-plugin-git-zh_cn-0.9.2-1-x86_64.pkg.tar.zst`.
Download the package and `SHA256SUMS` from this release, then run:

```sh
sha256sum -c SHA256SUMS
sudo pacman -U ./wallpaper-engine-kde-plugin-git-zh_cn-0.9.2-1-x86_64.pkg.tar.zst
systemctl --user restart plasma-plasmashell.service
```

This package replaces `wallpaper-engine-kde-plugin-git` if installed. Existing
wallpaper selections and settings are retained. Source builds are available
through `packaging/aur/PKGBUILD` and use a Git-derived package version.

## Validation

- Release build succeeded with libpulse audio monitoring and FFmpeg video textures.
- CTest: 12/12 groups passed, including an opt-in test of actual music capture,
  shared stereo gain, clipping and zero gain.
- The native QML settings check passed 3/3 checks: the control accepts gain
  changes, persisted configuration updates reach the live monitor, and changing
  gain from zero to three and back produces live music and then zero frames.
- The text-size regression covers 12-, 32- and 64-point sizes; the Hu Tao
  scene was also rendered on the local GPU at 100% and 175% desktop scaling.
