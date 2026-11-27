# 上游 v0.9.0 合并记录

本次将 RainyPixel/wallpaper-engine-kde-plugin 的 `v0.9.0`
（`f470d34ad3cf5d1f6b6b636c700fdd284ca7eeb4`）合并至中文 fork。
合并前 fork 为 `ff4bdb2`（本地版本 `0.8.2`），共同基线为 `97fb7c6`。
上游发布于北京时间 2026-11-28 00:30。

发布说明：<https://github.com/RainyPixel/wallpaper-engine-kde-plugin/releases/tag/v0.9.0>

## 上游变化

- 所有屏幕的壁纸统一静音；关闭后恢复各壁纸原有音频设置。
- 跟随用户明确选择的本地 Wallpaper Engine 配置，暂时不可用时保留上次壁纸。
- 场景的父级变换、层级、视差、着色器翻译和缓存，以及分数缩放的尺寸处理修复。
- 特定 2B 场景的时钟、日期、音频响应和点击播放音效支持；并非通用 SceneScript 支持。
- 更新第三方依赖，新增 FreeType 依赖，最低 CMake 版本为 3.22.1。

## 本地改动处理

| 原有改动 | 上游情况 | 本次决定 |
| --- | --- | --- |
| `80502a3`：简体中文界面 | 上游未提供同等汉化 | 保留所有旧汉化，补齐跟随配置、全局静音和新增状态文案；内部配置键和筛选键不变。 |
| `d9b9e07`：网页本地图片、脚本加载修复 | 上游仍未启用 `localContentCanAccessFileUrls` | 保留显式启用本地资源访问的修复。 |
| `ff4bdb2`：Scene 音频响应 | 上游新增默认输出 monitor、音频驱动属性、默认设备切换、无新帧归零和 std140 数组布局修复 | 采用上游完整场景实现，删除重复的本地 PipeWire 采集和旧 uniform 更新实现。 |
| `ff4bdb2`：Web 音频接口 | 上游仍未实现网页音频采集链路 | 保留 `wallpaperRegisterAudioListener`、128 值帧、按需启停、重载处理和避免 QML 类型递归的命名空间；改为共享上游采集器。 |

Scene 和 Web 使用同一个 `AudioSpectrumMonitor`，通过 libpulse 读取默认输出的
显式 monitor。在 PipeWire 系统中由 pipewire-pulse 提供兼容，不依赖默认输入源。
未编译 libpulse 支持时保留静音 fallback。Web 的帧顺序仍为左声道 64 值、右声道 64 值。

频谱曲线采用上游算法，范围为 0–1；旧版的增益、衰减和 `WP_AUDIO_GAIN` 已随重复采集器移除，
因此部分网页壁纸的视觉灵敏度可能变化。

版本元数据和“关于”页统一为 `0.9.0`，fork 链接保留为 qmf9629 仓库。

## 验证

- CachyOS / Qt 6.12.1 / GCC 16.2.1 下完成 Release 全量构建，启用视频纹理及 libpulse。
- CTest 11/11 组通过，包含场景解析、着色器、视频、配置、跟随配置及音频桥接测试。
- QML 60 项检查通过，覆盖音频订阅时机、暂停/恢复、重载，以及外部本地脚本、图像加载和 canvas 绘制。
- 使用本次编译的真实 QML 插件加载音频对象，确认 128 值帧、有效范围及停止采集行为；3/3 检查通过。
- clang-format 23.1.5 全仓库非第三方 C++ 检查、QML 语法及 JSON 元数据检查通过。
- 五个 Git 子模块均检出上游锁定版本。

本轮未安装或重启 Plasma，也未进行桌面截图/GPU 生命周期测试。
本机默认输出的只读采样为静音，未重新验证真实音乐播放时的视觉灵敏度。
