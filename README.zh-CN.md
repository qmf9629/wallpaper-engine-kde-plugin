# Wallpaper Engine KDE 插件（Plasma 6 中文版）

[English](README.md) | [简体中文](README.zh-CN.md)

将 Steam 的 [Wallpaper Engine](https://store.steampowered.com/app/431960/Wallpaper_Engine) 壁纸集成到 KDE Plasma 桌面设置中，支持场景、网页和视频壁纸。

本仓库是保留简体中文界面及本地兼容性修复的个人分支。上游项目为 [RainyPixel/wallpaper-engine-kde-plugin](https://github.com/RainyPixel/wallpaper-engine-kde-plugin)。

## v0.9.3 更新

- 修复 Wallpaper Engine 更新后场景壁纸中的粒子特效无法编译或完全透明的问题，包括飘雪、落叶等效果。
- 保留 v0.9.2 的时钟比例修复、音频响应强度、简体中文界面及网页本地资源访问修复。

详细记录见 [v0.9.3 发布说明](docs/release-0.9.3.md)。

## v0.9.2 更新

- 修复场景文字、时钟明显偏小的问题：按场景的 300 DPI 字号约定生成文字，再由桌面缩放处理实际显示尺寸。
- 新增“音频响应强度”，统一调整所有屏幕上场景和网页壁纸的频谱高度，不改变播放音量。
- 保留现有汉化、网页本地资源访问修复、Steam 库自动检测和多屏支持。

详细记录见 [v0.9.2 发布说明](docs/release-0.9.2.md)。

## 安装

### Arch Linux：个人二进制包

从本仓库的 [Releases](https://github.com/qmf9629/wallpaper-engine-kde-plugin/releases) 下载 v0.9.3 x86_64 包：

```sh
curl -LO https://github.com/qmf9629/wallpaper-engine-kde-plugin/releases/download/v0.9.3/wallpaper-engine-kde-plugin-git-zh_cn-0.9.3-1-x86_64.pkg.tar.zst
sudo pacman -U ./wallpaper-engine-kde-plugin-git-zh_cn-0.9.3-1-x86_64.pkg.tar.zst
systemctl --user restart plasma-plasmashell.service
```

包名为 `wallpaper-engine-kde-plugin-git-zh_cn`，会替换安装相同插件文件的上游 `wallpaper-engine-kde-plugin-git` 包。发布页同时提供 `SHA256SUMS` 用于核对下载。

[`packaging/aur/`](packaging/aur/) 中的 PKGBUILD 仅供个人构建，**没有提交到 AUR**。如需自行构建，可进入该目录执行 `makepkg -si`；它会从本分支拉取源码及子模块，生成带提交编号的开发版包。

### 从源码构建

需要 KDE Plasma 6、Qt 6.7 或更新版本、CMake 3.22.1 或更新版本、C++20 编译器及 Vulkan 1.1 驱动。场景壁纸需要本地 Wallpaper Engine 安装目录中的资源。

Arch Linux 依赖：

```sh
sudo pacman -S extra-cmake-modules libplasma gst-libav ninja \
base-devel mpv qt6-declarative qt6-webchannel vulkan-headers cmake lz4 \
freetype2 libpulse
```

Fedora 依赖：

```sh
# 启用 RPM Fusion
sudo dnf install -y \
    https://mirrors.rpmfusion.org/free/fedora/rpmfusion-free-release-$(rpm -E %fedora).noarch.rpm \
    https://mirrors.rpmfusion.org/nonfree/fedora/rpmfusion-nonfree-release-$(rpm -E %fedora).noarch.rpm
sudo dnf swap -y ffmpeg-free ffmpeg --allowerasing
sudo dnf install -y ffmpeg-devel --allowerasing
sudo dnf install vulkan-headers plasma-workspace-devel kf6-plasma-devel \
    kf6-kcoreaddons-devel kf6-kconfig-devel kf6-kpackage-devel gstreamer1-libav \
    lz4-devel mpv-libs-devel qt6-qtbase-private-devel libplasma-devel \
    qt6-qtwebchannel-devel cmake extra-cmake-modules \
    freetype-devel pulseaudio-libs-devel
```

编译和安装：

```sh
git clone https://github.com/qmf9629/wallpaper-engine-kde-plugin.git
cd wallpaper-engine-kde-plugin
git submodule update --init --force --recursive
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
systemctl --user restart plasma-plasmashell.service
```

Fedora 的 RPM 构建方法见英文文档的 [Build RPM package](README.md#build-rpm-package-fedora)。Bazzite / rpm-ostree 系统应在对应 Fedora 版本的 toolbox 或 distrobox 内编译，再在宿主机安装 RPM；安装后可能需要重启。

## 启用壁纸

1. 在 Steam 中安装 Wallpaper Engine，并订阅所需创意工坊壁纸。
2. 右键桌面，打开“配置桌面和壁纸”。
3. 将壁纸类型切换为“Wallpaper Engine 动态壁纸”。
4. 在列表中选择壁纸，点击“应用”。

插件会自动检测 Steam 库，包括 Flatpak、Snap 及其他磁盘上的库，并合并展示壁纸。若未检测到，可用壁纸页的文件夹按钮手动指定包含 `steamapps` 的 Steam 库目录。

如果曾手动安装到 `~/.local/share/plasma/wallpapers/com.github.catsout.wallpaperEngineKde`，请先备份并移走旧副本，避免它优先于系统包加载、与原生模块版本不匹配。

## 音频响应与多屏设置

### 频谱柱跳动太低

进入插件的“设置”，找到“音频响应强度”，尝试设为 **3.0**，点击“应用”。

- 范围为 0–10，默认 1.0 为原始强度，3.0 为三倍，0 关闭频谱响应。
- 对所有屏幕的场景和网页壁纸生效，无需开启“所有屏幕使用相同壁纸”。
- 只调整频谱数值；播放音量保持原样。静音信号仍为零，放大后的数值限制在 0–1。
- 设置保存在 `~/.config/wekde/global.json` 的 `AudioResponseGain` 字段中。

音频响应通过 PulseAudio 或 PipeWire-Pulse 捕获**默认播放设备的监听源**，不会使用默认麦克风。编译时需要 `libpulse`。若没有频谱，请先检查音乐是否输出到默认设备，以及壁纸是否被“暂停播放”规则暂停。网页壁纸只有在注册音频监听且正在播放时才会请求采集。

“所有壁纸静音”控制所有屏幕的壁纸声音；关闭后恢复各壁纸原有的音量和静音设置。

### 多屏共享与跨屏显示

- “所有屏幕使用相同壁纸”共享壁纸选择和随机切换设置。
- “跨屏显示”让各屏幕显示完整桌面壁纸的对应部分；配合相同的壁纸和显示模式获得连续画面。
- “跨屏镜像场景”可让兼容场景共用渲染结果，降低显存与渲染开销；需要鼠标交互的场景可能跳过镜像。
- “跟随 Wallpaper Engine”可选择检测到的配置，应用后跟随其中已保存、且在本地 Steam 库中可用的壁纸。选择“关闭”恢复手动选择与随机切换。

## 支持情况

| 壁纸类型 | 支持情况 |
| --- | --- |
| 场景（2D） | Vulkan 1.1 渲染，支持场景内置字体、音频响应着色器及 FFmpeg 视频纹理 |
| 网页 | 支持基础网页 API、本地资源及 `wallpaperRegisterAudioListener`；部分 WebGL 内容可能不兼容 |
| 视频 | 默认使用 QtMultimedia / GStreamer，也可使用编译进插件的 MPV 后端 |

网页音频回调提供 128 个数值，前 64 个为左声道、后 64 个为右声道。场景和网页共享同一个默认输出监听实例。

部分场景脚本有专用原生实现，例如创意工坊 `2927820378` 的时钟、日期、音频响应和声音按钮。其他脚本文字层可能被跳过，其他脚本属性使用作者保存的默认值。

场景中的视频纹理需要构建时启用 FFmpeg。无法解码或未编译此支持时，该图层显示透明占位，其他图层继续渲染；普通视频壁纸不受影响。

[`hyprland/`](hyprland/README.md) 提供独立的 Hyprland / Omarchy 网页壁纸宿主，需要单独构建，目前仅支持网页壁纸。

## 验证与排查

配置时加入 `-DBUILD_TESTS=ON`，构建后运行：

```sh
ctest --test-dir build --output-on-failure
```

QML 测试还需要 Qt Quick Test、Quick Controls / Layouts 和 Kirigami 运行时模块。

如需验证真实桌面采集和响应增益，额外启用 `-DWEKDE_AUDIO_TESTS=ON`，在默认输出上播放音乐后执行：

```sh
ctest --test-dir build -L audio --output-on-failure
```

GPU 测试需额外启用 `-DWEKDE_GPU_TESTS=ON`，在具备 OpenGL / Vulkan 的桌面会话内运行。它们使用本地合成场景，无需 Steam 资源。

查看 Plasma 日志：

```sh
journalctl --user -u plasma-plasmashell.service -f
```

已知限制：部分场景可能导致 Plasma 崩溃；可备份并移除 `~/.config/plasma-org.kde.plasma.desktop-appletsrc` 中的 `WallpaperSource` 行后重启 Plasma。桌面长按进入编辑模式的操作仍存在问题，暂不支持锁屏壁纸。

## 卸载

Arch 包安装：

```sh
sudo pacman -R wallpaper-engine-kde-plugin-git-zh_cn
```

源码安装：按 `build/install_manifest.txt` 移除安装文件，并用 `kpackagetool6 -t Plasma/Wallpaper -r com.github.catsout.wallpaperEngineKde` 移除壁纸包。

## 致谢

感谢上游维护者、[RePKG](https://github.com/notscuffed/repkg) 及本项目使用的所有开源库。
