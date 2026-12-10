# Mocktail (LightZirconite edition)

[![Release](https://img.shields.io/github/v/release/LightZirconite/mocktail?include_prereleases&label=release)](https://github.com/LightZirconite/mocktail/releases/tag/continuous)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

Mocktail runs the Android `x86_64` Roblox client on Linux and has experimental
`aarch64` builds for the Android `arm64-v8a` client. It provides the Android
ABI and JNI pieces the client expects, then connects them to SDL3 and Vulkan
or OpenGL on the Linux side.

This is a personal fork of [komaruworld/mocktail](https://github.com/komaruworld/mocktail),
tuned for AMD GPUs and the Steam Deck. On top of the original project it adds:

- **Faster texture loading.** Roblox ships phone-compressed (ETC2/EAC)
  textures that most desktop GPUs cannot read. Mocktail converts them about
  three times faster on the CPU, reuses its upload memory, and on AMD-only
  machines with Mesa (Steam Deck included) lets the GPU decode them instead.
- **A built-in FPS counter**, on by default, in a small corner of the game and
  in the window title. See [Show the frame rate](#show-the-frame-rate).
- **Web pages opened fullscreen** on the same screen as Roblox, with back and
  close buttons.

Mocktail is an independent community project. It is not affiliated with Roblox
Corporation or VinegarHQ and does not distribute the Roblox client.

## How it works

```
Roblox APK -> signature and ABI checks -> Bionic + JNI -> SDL3 + Vulkan/OpenGL
```

The APK is checked before any native code is loaded. It is downloaded on first
launch and is not bundled with Mocktail. The last working copy is kept in case
an update fails.

## Install

Every push to `main` is built by GitHub Actions and published to the
[continuous release](https://github.com/LightZirconite/mocktail/releases/tag/continuous).
Pick the line for your system and paste it into a terminal. Remove any other
Mocktail install first (see [Switching from the original Mocktail](#switching-from-the-original-mocktail)).

**Arch Linux, CachyOS, Manjaro**

```bash
curl -fLo /tmp/mocktail.pkg.tar.zst https://github.com/LightZirconite/mocktail/releases/download/continuous/mocktail-nightly.pkg.tar.zst && sudo pacman -U /tmp/mocktail.pkg.tar.zst
```

**Flatpak** (any distribution, including SteamOS on the Steam Deck)

```bash
curl -fLo /tmp/Mocktail.flatpak https://github.com/LightZirconite/mocktail/releases/download/continuous/Mocktail-x86_64.flatpak && flatpak install --user -y /tmp/Mocktail.flatpak
```

**AppImage** (any distribution, nothing to install, updates itself from this fork)

```bash
mkdir -p ~/Applications && curl -fLo ~/Applications/Mocktail.AppImage https://github.com/LightZirconite/mocktail/releases/download/continuous/mocktail-nightly.AppImage && chmod +x ~/Applications/Mocktail.AppImage && ~/Applications/Mocktail.AppImage
```

**Ubuntu 26.04**

```bash
curl -fLo /tmp/mocktail.deb https://github.com/LightZirconite/mocktail/releases/download/continuous/mocktail-nightly.deb && sudo apt install /tmp/mocktail.deb
```

**Fedora 44**

```bash
curl -fLo /tmp/mocktail.rpm https://github.com/LightZirconite/mocktail/releases/download/continuous/mocktail-nightly.rpm && sudo dnf install /tmp/mocktail.rpm
```

`aarch64` builds are in the same release (`mocktail-nightly-aarch64.AppImage`,
`Mocktail-aarch64.flatpak`). The Flatpak bundle is not signed and does not
update itself: run its line again to update.

On Arch, keep `paru`/`yay` from replacing this build with the AUR package of
the same name:

```bash
sudo sed -i '/^\[options\]/a IgnorePkg = mocktail' /etc/pacman.conf
```

### Switching from the original Mocktail

Flathub, the AUR and the `mocktail.bigrat.space` repositories install the
original project, not this fork. Find what you have, then remove it:

```bash
flatpak list --app | grep -i mocktail; pacman -Q 2>/dev/null | grep -i mocktail
```

```bash
flatpak uninstall space.bigrat.mocktail
```

```bash
sudo pacman -R mocktail-git
```

Replace `mocktail-git` with the package name the first command printed
(`mocktail`, `mocktail-bin` or `mocktail-git`).

Uninstalling the Flatpak keeps your Roblox login and settings, and this fork's
Flatpak uses the same app ID, so it finds them again.

## Show the frame rate

It is on by default. A small `60 FPS` badge appears in the top-right corner of
the game, and the window title reads `Roblox | 60 FPS | max 17 ms`. `max` is
the slowest frame of the last half second: when it jumps, the game stuttered.
The figures are also printed every 10 seconds when Mocktail runs from a
terminal. The in-game badge needs the default `direct-vulkan` backend.

To hide it, set `show_fps: false` under `graphics:` in
`~/.config/mocktail/config.yaml` (Flatpak:
`~/.var/app/space.bigrat.mocktail/config/mocktail/config.yaml`).

As long as you have not edited that file, Mocktail rewrites it when its
defaults change, so it always holds the current ones. Once you edit it,
Mocktail keeps your version.

Roblox caps itself at 60 FPS by default. To follow your screen's refresh rate
instead, add `frame_rate_limit: display` under `graphics:`.

<details>
<summary>Screenshots</summary>

![Roblox home in Mocktail](assets/screenshots/flatpak-home.png)

![Roblox gameplay in Mocktail](assets/screenshots/flatpak-gameplay-tower.png)

![Roblox experience in Mocktail](assets/screenshots/flatpak-gameplay-lobby.png)

</details>


## FFlag overrides

Put a JSON object in `$XDG_CONFIG_HOME/mocktail/fflags.json` (usually
`~/.config/mocktail/fflags.json`). Mocktail applies it on the next launch.

PC profiles use the legacy Charts page by default to avoid the blank screen
caused by `Color3` errors in the newer SDUI page. An explicit
`FFlagLuaAppChartsAppPage` override takes precedence over this default.

```json
{
  "FFlagExample": "True",
  "DFIntExample": "120"
}
```

The prefix is part of the name. Roblox ignores a value sent as `FFlag…` or
`FInt…` when the flag is a dynamic one (`DFFlag…`, `DFInt…`), and the other
way round, without any message.

## FAQ

To see the most Frequently Asked Question go check [FAQ.md](FAQ.md)


## Building

Linux `x86_64` is supported. Linux `aarch64` builds are available, with Roblox
runtime validation still experimental. FreeBSD 15.1 Linuxulator support is
experimental and has been tested with an `x86_64` Fedora 44 userspace. On
FreeBSD, Mocktail runs inside Linuxulator; it is not a native FreeBSD binary.
Building requires CMake 3.20+, Git, pkg-config, LLD, binutils, a C++17
compiler, SDL 3.4+, SDL3_ttf,
Vulkan, EGL, libplacebo, fontconfig, libcurl, OpenSSL, libelf, libyaml, minizip,
Capstone 5, utf8proc, nlohmann/json, GTK4, libadwaita 1.6+, and WebKitGTK 6.0.
Optional: libsecret.

See the [FreeBSD Guide](packaging/freebsd/README.md) for setup and launch instructions.

<details>
<summary>Ubuntu 26.04+</summary>

```bash
sudo apt update
sudo apt install build-essential cmake git ninja-build pkg-config lld \
  libsdl3-dev libsdl3-ttf-dev libcurl4-openssl-dev libssl-dev \
  nlohmann-json3-dev libyaml-dev libelf-dev libminizip-dev \
  libcapstone-dev libgtk-4-dev libadwaita-1-dev libwebkitgtk-6.0-dev libsecret-1-dev \
  libutf8proc-dev libfontconfig1-dev libegl-dev libvulkan-dev \
  libplacebo-dev libpng-dev zlib1g-dev
```
</details>

<details>
<summary>Arch Linux</summary>

```bash
sudo pacman -S --needed base-devel cmake git ninja pkgconf lld sdl3 sdl3_ttf \
  curl openssl nlohmann-json libyaml libelf minizip capstone gtk4 \
  libadwaita libsecret webkitgtk-6.0 libutf8proc fontconfig libglvnd \
  libplacebo vulkan-headers vulkan-icd-loader zlib
```
</details>

<details>
<summary>Fedora 44+</summary>

```bash
sudo dnf install gcc-c++ cmake git ninja-build pkgconf-pkg-config lld \
  SDL3-devel SDL3_ttf-devel libcurl-devel openssl-devel \
  nlohmann-json-devel libyaml-devel elfutils-libelf-devel minizip-ng-compat-devel \
  capstone-devel gtk4-devel libadwaita-devel webkitgtk6.0-devel libsecret-devel \
  utf8proc-devel fontconfig-devel libglvnd-devel vulkan-headers \
  vulkan-loader-devel libplacebo-devel zlib-ng-compat-devel
```
</details>

```bash
git clone --recurse-submodules https://github.com/LightZirconite/mocktail.git
cd mocktail
make build
./build/mocktail
```

## License

[Apache License 2.0](LICENSE). Third-party components keep their own licenses.

## Credits

Mocktail is created by [komaruworld](https://github.com/komaruworld) and its
contributors; see the [original project](https://github.com/komaruworld/mocktail)
and its [Discord](https://discord.gg/rhgpfcmFSD). You can support the original
author with cryptocurrency:

- USDT (TON): `UQCi6Yzcc9cOctoij6n_r1K90-OdVxAT0D_xo2UzGKkQaJDY`
- USDT (TRC20): `TNPMG9Vig2xiuo2r1QqnXRChPH7Vu28Jmx`
