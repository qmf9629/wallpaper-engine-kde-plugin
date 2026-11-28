# v0.9.1

This release gives the Simplified Chinese fork its own Arch package identity:
`wallpaper-engine-kde-plugin-git-zh_cn`. The package is built from this fork,
provides `wallpaper-engine-kde-plugin`, and conflicts with the upstream
`wallpaper-engine-kde-plugin-git` package because both install the same Plasma
wallpaper plugin.

The plugin's reported version is `0.9.1`. This release carries the v0.9.0
Chinese merge and its retained WebEngine local-file access fix. The AUR entry is
a source build recipe in `packaging/aur`; the matching Arch binary is attached
to the [GitHub v0.9.1 release](https://github.com/qmf9629/wallpaper-engine-kde-plugin/releases/tag/v0.9.1).

The uploaded asset is `wallpaper-engine-kde-plugin-git-zh_cn-0.9.1.r769.gd708c8c-1-x86_64.pkg.tar.zst`.
SHA-256: `f85558290c09797f1e20fe152102b2c21e946a3a6ac8cd42aada96d017c088cb`.

The package was built from commit `d708c8c` with all five locked submodules.
`pacman -Qip` confirms the new package name, version, provides/conflicts and
dependencies. A QML smoke test of the packaged native module passed 3/3 checks,
including the 0.9.1 version and 128-value audio API. `ldd -r` found no unresolved
symbols, and the binary has no build-directory path or RPATH/RUNPATH.

The PKGBUILD and `.SRCINFO` are synced to this repository. The new AUR entry
itself still needs an SSH key registered with the AUR account.
