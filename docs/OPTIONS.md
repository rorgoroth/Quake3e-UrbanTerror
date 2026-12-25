# Options reference

Every console setting (cvar) and command in the engine source, grouped by what it does.

This covers the engine only. Settings that belong only to the Urban Terror game modules (most `cg_`, `ui_` and `g_` settings, team, gear and radio commands) are not part of this repository and are not listed.

## Contents

- [How to use this page](#how-to-use-this-page)
- [Client](#client)
  - [Player identity](#player-identity)
  - [Connection and network play](#connection-and-network-play)
  - [Downloads](#downloads)
  - [Console and on-screen text](#console-and-on-screen-text)
  - [Demos and video capture](#demos-and-video-capture)
- [Input](#input)
  - [Mouse](#mouse)
  - [Keyboard, movement and window hotkeys](#keyboard-movement-and-window-hotkeys)
- [Sound](#sound)
  - [General](#general)
  - [dmaHD 3D mixer](#dmahd-3d-mixer)
  - [Audio backend](#audio-backend)
- [Video and rendering](#video-and-rendering)
  - [Renderer and window](#renderer-and-window)
  - [Framebuffer and resolution](#framebuffer-and-resolution)
  - [Brightness and colour](#brightness-and-colour)
  - [Textures and geometry](#textures-and-geometry)
  - [Effects](#effects)
  - [Bloom](#bloom)
  - [Stereo and 3D glasses](#stereo-and-3d-glasses)
  - [Compatibility and OpenGL extensions](#compatibility-and-opengl-extensions)
- [Server](#server)
  - [Identity and access](#identity-and-access)
  - [Game rules](#game-rules)
  - [Bandwidth, timing and protection](#bandwidth-timing-and-protection)
  - [Downloads, names and filtering](#downloads-names-and-filtering)
  - [Bots](#bots)
- [Engine and system](#engine-and-system)
  - [Performance and memory](#performance-and-memory)
  - [Files and folders](#files-and-folders)
  - [Network](#network)
  - [Logging, startup and terminal](#logging-startup-and-terminal)
- [Developer and debugging](#developer-and-debugging)
  - [Timing and simulation](#timing-and-simulation)
  - [Client and network diagnostics](#client-and-network-diagnostics)
  - [Collision](#collision)
  - [Renderer diagnostics](#renderer-diagnostics)
- [Read-only and internal](#read-only-and-internal)
- [Commands](#commands)
  - [Connecting and browsing](#connecting-and-browsing)
  - [Chat and in-game](#chat-and-in-game)
  - [Movement and actions](#movement-and-actions)
  - [Console, config and scripting](#console-config-and-scripting)
  - [Demos, capture and media](#demos-capture-and-media)
  - [Downloads](#downloads-1)
  - [Restarts and information](#restarts-and-information)
  - [Server administration](#server-administration)
  - [Files and diagnostics](#files-and-diagnostics)
- [Command line options](#command-line-options)
- [Not available in current builds](#not-available-in-current-builds)

## How to use this page

Type these in the console, with or without a leading `\`.

| To | Type |
|----|------|
| Show a value | `name` |
| Change a value | `name value` |
| Change and save to the config | `seta name value` |
| Restore the default | `reset name` |
| Search settings or commands | `cvarlist s_*` or `cmdlist *ban*` |
| Set on the command line | `+set name value` (for example `+set dedicated 2`) |
| Run a command at startup | `+command` (for example `+map ut4_casa`) |

### Flags

| Flag | Meaning |
|------|---------|
| S | Saved to the config file |
| L | Latched: the change waits for a restart (`vid_restart`, `snd_restart`, `in_restart`, `net_restart`, a map load or a full restart, depending on the setting) |
| C | Cheat protected: needs cheats enabled (`devmap`) |
| R | Read only |
| X | Startup only: set it on the command line |
| D | Needs `developer 1` |
| I | Published in the server info or system info |
| U | Sent to the server as part of your userinfo |

A dash in the default column means empty.

## Client

### Player identity

Sent to the server when you connect or change them.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `name` | `UnnamedPlayer` | SU | Player name. |
| `password` | – | U | Password for joining a private server. |
| `rate` | `25000` | SU | Maximum bandwidth you ask the server for, in bytes per second. |
| `snaps` | `40` | SU | Number of snapshots per second you ask the server for. |
| `model` | `sarge` | SU | Player model. |
| `headmodel` | `sarge` | SU | Head model. |
| `team_model` | `sarge` | SU | Player model in team games. |
| `team_headmodel` | `sarge` | SU | Head model in team games. |
| `color1` | `4` | SU | Primary effect colour. |
| `color2` | `5` | SU | Secondary effect colour. |
| `handicap` | `100` | SU | Health handicap. |
| `sex` | `male` | SU | Player sex, used by the game for sounds and messages. |
| `cg_predictItems` | `1` | SU | Predict item pickups on the client. |
| `cl_anonymous` | `0` | SU | Anonymous flag sent with your userinfo. |
| `cl_guid` | generated | RU | Generated player identifier. |
| `cl_guidServerUniq` | `1` | S | Make `cl_guid` different for each server. |
| `authc` | `0` | U | Authentication state sent to the server (builds with `USE_AUTH`). |
| `authl` | – | U | Authentication login sent to the server (builds with `USE_AUTH`). |

### Connection and network play

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cl_maxpackets` | `125` | S | Packets sent to the server per second. Cannot exceed `com_maxfps`. |
| `cl_packetdup` | `1` | S | How many earlier commands to repeat in each packet, to cope with packet loss. |
| `cl_timeNudge` | `0` |  | Shift interpolation timing in milliseconds: trades smoothness against responsiveness. |
| `cl_autoNudge` | `0` |  | `0` use `cl_timeNudge`; above `0`, use that factor of your median average ping as the time nudge. |
| `cl_lanForcePackets` | `1` | S | On a LAN, send a packet every frame and ignore `cl_maxpackets`. |
| `cl_timeout` | `200` |  | Seconds without data from the server before disconnecting. |
| `cl_maxPing` | `800` | S | Highest ping allowed for a server in the browser. |
| `cl_serverStatusResendTime` | `750` |  | Milliseconds before resending an unanswered server status request. |
| `rconPassword` | – |  | Password used by `rcon`. On a server, the password `rcon` must match. |
| `rconAddress` | – |  | Server to send `rcon` to when you are not connected to it. |
| `cl_reconnectArgs` | – | S | Last server address, used by `reconnect`. |

### Downloads

See [Fast client-initiated downloads](../README.md#fast-client-initiated-downloads).

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cl_allowDownload` | `1` | R | Download bitmask: `1` enabled, `2` no HTTP/FTP, `4` no UDP. Read only in this fork. |
| `cl_mapAutoDownload` | `0` | S | Fetch missing maps automatically (by calling `dlmap`) when playing or watching a demo. |
| `cl_dlURL` | `http://urt.li/q3ut4/%1.pk3` | S | Download address. `%1` is replaced by the file or map name. |
| `cl_dlDirectory` | `0` | S | Where downloads are saved: `0` the current game folder's `download`, `1` `q3ut4/download`. |
| `cl_cURLLib` | per platform |  | cURL library file to load (builds that load cURL at runtime). |

### Console and on-screen text

| Setting | Default | Flags | Description |
|---|---|---|---|
| `con_scale` | `1` | S | Console font size. |
| `con_size` | `100` | S | Console height as a percentage of the normal half screen. |
| `con_timestamp` | `1` | S | Prefix console lines with the time. |
| `con_notifytime` | `3` |  | Seconds that messages stay on screen. |
| `con_autoclear` | `1` | S | Clear the input line when the console closes. |
| `scr_conspeed` | `3` |  | Console open and close speed. |
| `cl_conColor` | – |  | Console background colour as `R G B A` (0–255). Use `seta` to keep it. |
| `cl_conXOffset` | `0` |  | Horizontal offset of on-screen messages. |
| `cl_consoleKeys` | `~ ` 0x7e 0x60` | S | Space separated keys or characters that open the console (SDL builds). |
| `cl_noprint` | `0` |  | Stop printing information to the console. |
| `cl_motd` | `1` |  | Show the message of the day. |
| `cl_motdString` | – | R | Message of the day received from the master server. |

### Demos and video capture

See [Demos](../README.md#demos) and [ffmpeg capture](../README.md#redirect-captured-video-to-ffmpeg-input-pipe).

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cl_autoRecordDemo` | `0` | S | Start recording automatically when you join a game. |
| `cl_drawRecording` | `1` | S | Recording indicator: `0` hidden, `1` demo name and size, `2` size only. |
| `cl_aviFrameRate` | `25` | S | Frame rate for video capture. |
| `cl_aviMotionJpeg` | `1` | S | Use the Motion JPEG codec for `video` (AVI) output. |
| `cl_aviPipeFormat` | see below | S | ffmpeg encoder arguments used by `video-pipe`. |
| `cl_forceavidemo` | `0` |  | Capture demo playback as a sequence of TGA screenshots. |
| `r_aviMotionJpegQuality` | `90` | S | JPEG quality for Motion JPEG capture (0–100). |
| `r_screenshotJpegQuality` | `90` | S | JPEG quality for `screenshotJPEG` (0–100). |
| `timedemo` | `0` |  | Play demos as fast as possible and report frames per second. |

`cl_aviPipeFormat` defaults to:

```
-preset medium -crf 23 -c:v libx264 -flags +cgop -pix_fmt yuvj420p -bf 2 -c:a aac -strict -2 -b:a 160k -movflags faststart
```

## Input

### Mouse

| Setting | Default | Flags | Description |
|---|---|---|---|
| `sensitivity` | `5` | S | Mouse sensitivity. |
| `in_mouse` | `1` | SL | Mouse input: `0` off, `1` on (raw or relative mode), `-1` alternative mode (Win32 mouse, or SDL without relative mode). The X11 build has only `0` and `1`. |
| `in_nograb` | `0` | S | Do not capture the mouse, which can help when streaming. |
| `m_pitch` | `0.022` | S | Vertical mouse scale. A negative value inverts the axis. |
| `m_yaw` | `0.022` | S | Horizontal mouse scale. |
| `m_forward` | `0.25` | S | Forward movement per mouse step when mouse-look is off. |
| `m_side` | `0.25` | S | Strafe movement per mouse step when strafing with the mouse. |
| `m_filter` | `0` | S | Smooth mouse input. |
| `cl_freelook` | `1` | S | Look up and down with the mouse. |
| `cl_mouseAccel` | `0` | S | Mouse acceleration amount. `0` disables it. |
| `cl_mouseAccelStyle` | `0` | S | Acceleration style: `0` classic, `1` offset based. |
| `cl_mouseAccelOffset` | `5` | S | With style `1`, the mouse movement at which sensitivity is doubled by acceleration. |
| `cl_showMouseRate` | `0` |  | Print mouse rate and acceleration details. |
| `in_logitechbug` | `0` | S | Workaround for a Logitech driver bug (Win32 builds). |
| `in_dgamouse` | `1` | S | DGA mouse support (X11 builds). |
| `in_subframe` | `1` | S | Sub-frame X11 event timing (X11 builds). |

### Keyboard, movement and window hotkeys

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cl_run` | `1` | S | Always run. |
| `cl_yawspeed` | `140` | S | Turning speed with `+left` and `+right`. |
| `cl_pitchspeed` | `140` | S | Looking speed with `+lookup` and `+lookdown`. |
| `cl_anglespeedkey` | `1.5` |  | Multiplier for keyboard turning while `+speed` is held. |
| `in_forceCharset` | `1` | S | Keyboard layout handling: `0` off, `1` translate non-ASCII characters, `2` force US layout. |
| `in_shiftedKeys` | `0` | S | Apply modifiers to keys such as numbers and comma outside the console (X11 builds). |
| `in_keyboardDebug` | `0` | S | Print keyboard debug information (SDL builds). |
| `in_minimize` | – | SL | Hotkey to minimise or restore the window, for example `ctrl+z`. Apply with `in_restart` (Win32 builds). |
| `cg_autoswitch` | `1` | S | Switch weapon automatically on pickup. Created by the engine for the game. |

## Sound

Apply latched settings with `snd_restart`.

### General

| Setting | Default | Flags | Description |
|---|---|---|---|
| `s_volume` | `0.8` | S | Master volume. |
| `s_musicVolume` | `0.25` | S | Music volume. |
| `s_initsound` | `1` |  | Start the sound system. |
| `s_muteWhenUnfocused` | `1` | S | Mute while the window is not focused. |
| `s_muteWhenMinimized` | `1` | S | Mute while the window is minimised. |
| `s_doppler` | `1` | S | Doppler effect on moving projectiles. |
| `s_khz` | `22` | SL | Sampling rate in kHz: 8, 11, 22, 44 or 48. |
| `s_mixAhead` | `0.2` | S | Seconds of audio mixed in advance. Raise it if sound stutters. |
| `s_mixOffset` | `0` | SD | Extra offset applied to sound mixing. |
| `com_soundMegs` | `8` | SL | Memory for loaded sounds, in MB. |

### dmaHD 3D mixer

| Setting | Default | Flags | Description |
|---|---|---|---|
| `dmaHD_enable` | `1` | S | `1` use dmaHD, `0` use the standard mixer. |
| `dmaHD_mixer` | `10` | S | `10` HD full 3D, `11` HD planar 3D, `20` dmaEX2, `21` dmaEX2 without reverb, `30` dmaEX. |
| `dmaHD_interpolation` | `3` | S | Resampling: `0` none, `1` linear, `2` cubic, `3` Hermite. |
| `dmaEX_StereoSeparation` | `0.9` | S | Stereo separation, `0.1` to `2.0`. |

### Audio backend

Which of these exist depends on the platform and build.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `s_driver` | wasapi or dsound | SL | Windows (Win32 builds): `wasapi` or `dsound`. |
| `s_device` | `default` | SL | Linux non-SDL builds: ALSA output device. Run `aplay -L` to list devices. |
| `s_sdlBits` | `16` | SL | SDL builds: bits per sample, 8 or 16. |
| `s_sdlChannels` | `2` | SL | SDL builds: `1` mono, `2` stereo. |
| `s_sdlDevSamps` | `0` | SL | SDL builds: device buffer size in samples. `0` chooses automatically. |
| `s_sdlMixSamps` | `0` | SL | SDL builds: mixer buffer size in samples. |
| `s_sdlCapture` | `1` | SL | SDL builds: enable audio capture. |
| `sndbits` | `16` | SL | Non-SDL, non-Linux Unix builds: bits per sample. |
| `sndspeed` | `0` | SL | Non-SDL, non-Linux Unix builds: sample rate. `0` chooses automatically. |
| `sndchannels` | `2` | SL | Non-SDL, non-Linux Unix builds: number of channels. |
| `snddevice` | `/dev/dsp` | SL | Non-SDL, non-Linux Unix builds: audio device path. |

## Video and rendering

Apply latched settings with `vid_restart`. **GL** marks OpenGL-only settings and **VK** marks Vulkan-only settings. Everything else applies to both.

### Renderer and window

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cl_renderer` | `vulkan` | SL | Renderer to load, such as `opengl` or `vulkan` (builds with loadable renderers only). |
| `r_fullscreen` | `1` | SL | `1` fullscreen, `0` windowed. |
| `r_mode` | `-2` | SL | Video mode: `-2` desktop resolution, `-1` custom size, `0` and up a mode from `modelist`. |
| `r_modeFullscreen` | `-2` | SL | Mode used in fullscreen. Empty means use `r_mode`. |
| `r_customWidth` | `1600` | SL | Width for `r_mode -1`. |
| `r_customHeight` | `1024` | SL | Height for `r_mode -1`. |
| `r_customPixelAspect` | `1` | SL | Pixel aspect ratio for `r_mode -1`. |
| `r_noborder` | `0` | SL | Borderless window. With the console open, hold Alt to drag it. |
| `vid_xpos` | `3` | S | Window X position. |
| `vid_ypos` | `22` | S | Window Y position. |
| `r_displayRefresh` | `0` | L | Fullscreen refresh rate. `0` keeps the current rate. |
| `r_swapInterval` | `0` | SL | Vertical sync: `0` off, `1` on. |
| `r_colorbits` | `0` | SL | Colour depth. `0` uses the desktop setting. |
| `r_depthbits` | `0` | SL | Depth buffer precision. `0` is automatic. |
| `r_stencilbits` | `8` | SL | Stencil buffer bits. Stencil shadows need 8. |
| `r_stereoEnabled` | `0` | SL | Stereo output for shutter glasses. |
| `r_allowSoftwareGL` | `0` | L | Allow the operating system's software OpenGL driver. |
| `r_glDriver` | per platform | SL | OpenGL library to load. |
| `r_maskMinidriver` | `0` | L | Treat a mini driver as a normal driver (Win32 builds). |
| `r_device` | `-1` | SL | **VK** GPU to use: `-1` first discrete, `-2` first integrated, `0` and up a specific device. |
| `r_presentBits` | `24` | SL | **VK** Colour bits of the presentation surface. Needs `r_fbo 1`. |

### Framebuffer and resolution

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_fbo` | `0` | SL | Offscreen rendering. Needed for HDR, bloom, anti-aliasing, greyscale and custom render sizes. OpenGL needs version 3.0 or later. |
| `r_hdr` | `0` | SL | Framebuffer format: `-1` 4-bit (testing), `0` 8-bit, `1` 16-bit (less colour banding, may be slower). |
| `r_renderScale` | `0` | SL | Custom render size: `0` off; `1` nearest, stretched; `2` nearest, keep aspect; `3` linear, stretched; `4` linear, keep aspect. |
| `r_renderWidth` | `800` | SL | Render width when `r_renderScale` is above 0. |
| `r_renderHeight` | `600` | SL | Render height when `r_renderScale` is above 0. |
| `r_ext_multisample` | GL=0 (0–8), VK=0 (0–64) | SL | Multisample anti-aliasing: `0`, `2`, `4`, `6` or `8` samples. Needs `r_fbo 1`. |
| `r_ext_supersample` | `0` | SL | Supersample anti-aliasing. Needs `r_fbo 1`. |
| `r_dither` | `0` | S | **VK** Ordered dithering. Needs `r_fbo 1`. |

### Brightness and colour

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_gamma` | `1` | S | Gamma correction. |
| `r_intensity` | `1` | SL | Texture brightness multiplier. |
| `r_overBrightBits` | `1` | SL | Overall overbright level. |
| `r_mapOverBrightBits` | `2` | SL | Overbright level baked into lightmaps and map data. |
| `r_ignorehwgamma` | `0` | SL | Do not use hardware gamma. |
| `r_greyscale` | `0` | S | Desaturate the whole frame. Needs `r_fbo 1`. |
| `r_mapGreyScale` | `0` | SL | Desaturate world textures only. Negative values desaturate lightmaps only. |

### Textures and geometry

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_picmip` | `0` | SL | Reduce texture resolution: higher is lower quality. |
| `r_nomip` | `0` | SL | Apply `r_picmip` to world textures only. |
| `r_neatsky` | `0` | SL | Keep skies at full quality. |
| `r_textureMode` | `GL_LINEAR_MIPMAP_NEAREST` | S | Texture filtering, such as `GL_NEAREST` or `GL_LINEAR_MIPMAP_LINEAR`. |
| `r_texturebits` | `0` | SL | Bits per texture. `0` is automatic. |
| `r_roundImagesDown` | `1` | SL | Round texture sizes down rather than up. |
| `r_simpleMipMaps` | `1` | SL | `1` fast mipmaps, `0` better filtered mipmaps. |
| `r_detailtextures` | `1` | SL | Draw detail texture stages. |
| `r_defaultImage` | – | SL | Replacement for missing textures: a file name or `#rgb` / `#rrggbb`. |
| `r_subdivisions` | `1` | SL | Curve subdivision: higher means less geometry. |
| `r_lodCurveError` | `250` | S | Level of detail for curves: higher keeps more detail at distance. |
| `r_lodbias` | `-2` | S | Model detail: `-2` highest to `2` lowest. |
| `r_lodscale` | `5` | C | Scale for model level-of-detail distance. |
| `r_vbo` | GL=0, VK=1 | SL | Keep static map geometry in GPU memory. Uses 15–30 MB more hunk memory. |
| `r_mergeLightmaps` | `1` | SL | Combine small lightmaps into atlases. |
| `r_vertexLight` | `0` | SL | Vertex lighting instead of lightmaps. Faster, can look wrong. |
| `r_maxpolys` | `8192` | L | Maximum polygons in a scene. |
| `r_maxpolyverts` | `32768` | L | Maximum polygon vertices in a scene. |

### Effects

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_dynamiclight` | `1` | S | Dynamic lights. |
| `r_dlightMode` | `1` | S | `0` classic, `1` per-pixel, `2` per-pixel including MD3 models. The game module can restrict this to `1` or `2`. |
| `r_dlightScale` | `0.5` | S | Dynamic light radius. |
| `r_dlightIntensity` | `1.0` | S | Dynamic light strength. |
| `r_dlightSaturation` | `1` | S | Colour saturation of dynamic lights. |
| `r_dlightBacks` | `1` | S | Light back faces (classic dynamic lights only). |
| `r_dlightSpecPower` | `8` | S | **GL** Specular strength from dynamic lights. |
| `r_dlightSpecColor` | `-0.25` | S | **GL** Specular colour: at or below 0 tints by the texture, above 0 uses a constant colour. |
| `r_flares` | `0` | SL | Light coronas. |
| `r_flareSize` | `40` | S | Flare size. |
| `r_flareFade` | `10` | C | Distance over which flares fade. |
| `r_flareCoeff` | `150` | C | Flare intensity falloff. |
| `cg_shadows` | `1` |  | Shadow mode, set by the game. |
| `r_drawSun` | `0` | S | Draw the sun shader in the sky. |
| `r_fastsky` | `0` | S | Flat colour sky. |
| `r_teleporterFlash` | `1` | S | White rather than black screen while teleporting. |
| `r_marksOnTriangleMeshes` | `0` | S | Impact marks on models. |
| `r_noportals` | `0` |  | `0` portals and mirrors, `1` no portals, `2` neither. |
| `r_inGameVideo` | `1` | S | Play videos on in-game surfaces. |
| `r_railWidth` | `16` | S | Railgun trail radius. |
| `r_railCoreWidth` | `6` | S | Railgun core ring size. |
| `r_railSegmentLength` | `32` | S | Railgun trail segment length. |

### Bloom

Needs `r_fbo 1`. See [High-Quality Bloom](../README.md#high-quality-bloom).

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_bloom` | `0` | SL | Bloom: `0` off, `1` on. **GL** also accepts `2`, which includes the HUD. |
| `r_bloom_threshold` | `0.6` | S | Brightness at which a colour blooms. |
| `r_bloom_threshold_mode` | `0` | S | `0` any channel, `1` average of channels, `2` luminance. |
| `r_bloom_intensity` | `0.5` | S | Final blend strength. |
| `r_bloom_modulate` | `0` | S | `0` unchanged, `1` colour squared, `2` colour times luminance. |
| `r_bloom_passes` | `5` | SL | **GL** Number of blur levels blended. |
| `r_bloom_blend_base` | `1` | S | **GL** First blur level used; higher gives more haze. |
| `r_bloom_filter_size` | `6` | S | **GL** Blur filter size. |
| `r_bloom_reflection` | `0` | S | **GL** Lens reflection strength. Negative shows the reflection only. |

### Stereo and 3D glasses

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_anaglyphMode` | `0` | S | **GL** `0` off, `1` red-cyan, `2` red-blue, `3` red-green, `4` green-magenta. |
| `r_stereoSeparation` | `64` | S | Eye separation (`r_zproj` divided by this value). |
| `r_zproj` | `64` | S | Projection distance. |
| `cg_viewsize` | `100` | S | Legacy view size setting, created for the game. |
| `cg_stereoSeparation` | `0` | R | Legacy stereo setting, read only. |

### Compatibility and OpenGL extensions

The `r_ext_` names are shared with Vulkan where the setting still has a meaning there.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_allowExtensions` | `1` | SLD | Use available OpenGL extensions. |
| `r_ext_compressed_textures` | `0` | SLD | Texture compression. |
| `r_ext_multitexture` | `1` | SLD | Hardware multitexturing. |
| `r_ext_compiled_vertex_array` | `1` | SLD | Compiled vertex arrays. |
| `r_ext_texture_env_add` | `1` | SLD | Additive multitexture blending. |
| `r_ext_texture_filter_anisotropic` | `1` | SL | Anisotropic filtering. |
| `r_ext_max_anisotropy` | `8` | SL | Maximum anisotropy level. |
| `r_ignoreGLErrors` | `1` | S | Ignore OpenGL errors. |
| `r_finish` | `0` | S | Wait for the GPU after each frame. |
| `r_facePlaneCull` | `1` | S | Cull surfaces facing away from the view. |

## Server

See [docs/filter.txt](filter.txt) for filter rules.

### Identity and access

| Setting | Default | Flags | Description |
|---|---|---|---|
| `sv_hostname` | `noname` | SI | Server name. |
| `sv_keywords` | – | I | Keywords reported in server info. |
| `sv_maxclients` | `8` | LI | Maximum players. |
| `sv_privateClients` | `0` | I | Slots reserved for players with the private password. |
| `sv_privatePassword` | – |  | Password for the reserved slots. |
| `sv_maxclientsPerIP` | `3` | S | Maximum connections from one IP address. |
| `dedicated` | `0` | LX | `0` listen server, `1` unlisted dedicated, `2` public dedicated. The dedicated binary allows only `1` or `2`, set at startup. |
| `sv_master1` | `master.urbanterror.info` | X | Master server 1. |
| `sv_master2` | `master2.urbanterror.info` | X | Master server 2. |
| `sv_master3` | `master3.urbanterror.info` | X | Master server 3. |
| `sv_master4` | – | S | Extra master server slot. |
| `sv_master5` | – | S | Extra master server slot. |
| `sv_authServerIP` | – | R | Authentication server address (builds with `USE_AUTH`). |
| `sv_auth_engine` | `1` | R | Authentication support version (builds with `USE_AUTH`). |

### Game rules

The engine creates these; the game module decides what they do.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `g_gametype` | `0` | LIU | Game type. |
| `fraglimit` | `20` | I | Score limit. |
| `timelimit` | `0` | I | Time limit in minutes. |
| `dmflags` | `0` | I | Game flags bitmask. |
| `sv_nofallDamage` | `0` | S | Turn off fall damage. |
| `sv_infiniteStamina` | `0` | S | Players never run out of stamina. |
| `sv_gotoMsgBigtext` | `0` | S | Show `teleport` notices as centre-screen text. |
| `sv_levelTimeReset` | `0` | S | Reset level time on each new map. |
| `sv_pure` | `1` | LI | Clients may only use data from the server's pk3 files. |
| `nextmap` | – |  | Command run when the current match ends. |

### Bandwidth, timing and protection

| Setting | Default | Flags | Description |
|---|---|---|---|
| `sv_fps` | `20` |  | Server frames per second. |
| `sv_minRate` | `0` | SI | Lowest client `rate` allowed. `0` is no limit. |
| `sv_maxRate` | `0` | SI | Highest client `rate` allowed. `0` is no limit. |
| `sv_lanForceRate` | `1` | S | Give LAN clients the maximum rate. |
| `sv_dlRate` | `100` | SI | Bandwidth for UDP downloads in KB/s. `0` is no limit. |
| `sv_floodProtect` | `1` | SI | Rate limit client commands. |
| `sv_timeout` | `200` |  | Seconds of silence before a client is dropped. |
| `sv_zombietime` | `2` |  | Seconds a disconnected slot is held to absorb late messages. |
| `sv_reconnectlimit` | `3` |  | Minimum seconds before a client can reconnect. |

### Downloads, names and filtering

| Setting | Default | Flags | Description |
|---|---|---|---|
| `sv_allowDownload` | `1` | I | Let clients download files. |
| `sv_dlURL` | `urt.li` | SI | Web address clients download from. |
| `sv_filter` | `filter.txt` | S | Filter rules file. Empty disables filtering. |
| `sv_clientTLD` | `0` | S | Show players' countries. Needs `ip4db.dat`, see [Country lookup](../README.md#country-lookup). |
| `sv_sayprefix` | `Console:` | S | Prefix for console `say` messages. |
| `sv_tellprefix` | `Console_Tell:` | S | Prefix for console `tell` messages. |

### Bots

`bot_enable` turns bot support on. The rest are mostly for bot and map development.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `bot_enable` | `1` | L | Enable bots. |
| `bot_minplayers` | `0` |  | Minimum players, filled with bots. |
| `bot_nochat` | `0` |  | Stop bots chatting. |
| `bot_fastchat` | `0` |  | Bots chat without typing delay. |
| `bot_challenge` | `0` |  | Harder bots. |
| `bot_rocketjump` | `1` |  | Let bots rocket jump. |
| `bot_grapple` | `0` |  | Let bots use the grapple. |
| `bot_thinktime` | `100` |  | Milliseconds between bot decisions. |
| `bot_pause` | `0` | C | Pause bot thinking. |
| `bot_report` | `0` | C | Full bot report in CTF. |
| `bot_developer` | `0` | C | Bot developer mode. |
| `bot_debug` | `0` | C | Bot debugging. |
| `bot_maxdebugpolys` | `2` |  | Maximum debug polygons. |
| `bot_groundonly` | `1` |  | Debug view shows ground faces only. |
| `bot_reachability` | `0` |  | Debug view shows reachabilities. |
| `bot_highlightarea` | `0` |  | Highlight a navigation area. |
| `bot_visualizejumppads` | `0` | C | Show jump pad paths. |
| `bot_testsolid` | `0` | C | Test for solid areas. |
| `bot_testclusters` | `0` | C | Test navigation clusters. |
| `bot_testichat` | `0` |  | Test initial chats. |
| `bot_testrchat` | `0` |  | Test reply chats. |
| `bot_reloadcharacters` | `0` |  | Reload bot characters each time. |
| `bot_forceclustering` | `0` |  | Recalculate navigation clusters. |
| `bot_forcereachability` | `0` |  | Recalculate reachability. |
| `bot_forcewrite` | `0` |  | Rewrite the AAS navigation file. |
| `bot_aasoptimize` | `0` |  | Optimise the AAS file. |
| `bot_saveroutingcache` | `0` |  | Save the routing cache. |
| `bot_interbreedchar` | – | C | Character used for interbreeding. |
| `bot_interbreedbots` | `10` | C | Number of bots used for interbreeding. |
| `bot_interbreedcycle` | `20` | C | Interbreeding cycle length. |
| `bot_interbreedwrite` | – | C | File to write interbred bots to. |

## Engine and system

### Performance and memory

| Setting | Default | Flags | Description |
|---|---|---|---|
| `com_maxfps` | `125` |  | Frame rate limit. `0` is no limit. |
| `com_maxfpsUnfocused` | `60` | S | Frame rate limit while the window is not focused. |
| `com_yieldCPU` | `1` | S | Milliseconds to sleep between frames to reduce CPU load. |
| `com_affinityMask` | – | S | CPU cores to run on: `A` all, `P` performance, `E` efficiency, or a `0x` mask; `+` and `-` add or remove. |
| `com_hunkMegs` | 128 (dedicated 56) | SL | Main game memory in MB. |
| `com_zoneMegs` | `25` | SL | Small allocation memory in MB. |
| `vm_game` | `2` | S | Game module: `0` native library, `1` interpreted QVM, `2` compiled QVM. |
| `vm_cgame` | `2` | S | Client game module: same values. |
| `vm_ui` | `2` | S | Menu module: same values. |
| `vm_rtChecks` | `15` | X | Runtime checks in compiled QVMs: `1` program stack, `2` opcode stack, `4` jumps, `8` data access. |

### Files and folders

| Setting | Default | Flags | Description |
|---|---|---|---|
| `fs_basepath` | detected | X | Game installation folder. |
| `fs_homepath` | detected | X | Folder for configs and downloads. |
| `fs_basegame` | `q3ut4` | X | Base game folders. |
| `fs_game` | – | XI | Mod folder to load. |
| `fs_apppath` | detected | X | Application bundle path (macOS). |
| `fs_steampath` | detected | X | Detected Steam installation. |
| `fs_gogpath` | detected | X | Detected GOG installation. |
| `fs_excludeReference` | – | SL | Pak files to leave out of the download list, as `folder/pakname`. |
| `fs_copyfiles` | `0` | X | Copy files as they are loaded. |
| `fs_debug` | `0` |  | Print file access details. |

### Network

Apply with `net_restart`.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `net_enabled` | `3` | SL | Bitmask: `1` IPv4, `2` IPv6, `4` prefer IPv6, `8` no IPv6 multicast. |
| `net_ip` | `0.0.0.0` | L | IPv4 address to bind. |
| `net_port` | `27960` | L | IPv4 port. |
| `net_ip6` | `::` | L | IPv6 address to bind. |
| `net_port6` | `27960` | L | IPv6 port. |
| `net_mcast6addr` | `ff04::696f:7175:616b:6533` | SL | IPv6 multicast address for LAN server search. |
| `net_mcast6iface` | `0` | SL | IPv6 interface for LAN server search. |
| `net_socksEnabled` | `0` | SL | Use a SOCKS5 proxy. |
| `net_socksServer` | – | SL | SOCKS server address. |
| `net_socksPort` | `1080` | SL | SOCKS port. |
| `net_socksUsername` | – | SL | SOCKS user name. |
| `net_socksPassword` | – | SL | SOCKS password. |
| `net_qport` | random | X | Internal port number that tells apart players behind one NAT. |
| `protocol` | `68` |  | Network protocol version. A `-compat` suffix gives OpenArena compatibility. |

### Logging, startup and terminal

| Setting | Default | Flags | Description |
|---|---|---|---|
| `logfile` | `0` |  | Console log: `0` off, `1` new file, buffered, `2` new file, synced, `3` append, buffered, `4` append, synced. |
| `developer` | `0` |  | Print extra information and unlock developer commands. |
| `journal` | `0` | X | Record events to a journal or replay them: `0` off, `1` record, `2` replay. |
| `com_introplayed` | `0` | S | The intro video has been played. |
| `com_skipIdLogo` | `0` | S | Skip the id logo video. |
| `activeAction` | – |  | Command run on the first frame of the next game, then cleared. |
| `viewlog` | `0` |  | Show the console window (Windows). |
| `ttycon` | `1` |  | Interactive terminal console (Linux and macOS). |
| `ttycon_ansicolor` | `0` | S | Show game colours in the terminal. |

## Developer and debugging

### Timing and simulation

| Setting | Default | Flags | Description |
|---|---|---|---|
| `timescale` | `1` | CI | Game speed: below 1 is slower, above 1 faster. |
| `fixedtime` | `0` | C | Force a fixed number of milliseconds per frame. |
| `com_speeds` | `0` |  | Print frame timing. |
| `com_showtrace` | `0` | C | Print collision trace counts. |
| `com_cameraMode` | `0` | C | Camera mode. |
| `com_noErrorInterrupt` | `0` |  | Skip the debugger break on errors (Windows debug builds). |
| `com_buildScript` | `0` |  | Load all game assets. |
| `cl_packetdelay` | `0` | C | Simulate client latency. |
| `sv_packetdelay` | `0` | C | Simulate server latency. |
| `net_dropsim` | – |  | Simulate dropped packets. |
| `sv_padPackets` | `0` | D | Pad network packets. |

### Client and network diagnostics

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cl_shownet` | `0` |  | Print network message details. |
| `cl_showSend` | `0` |  | Print outgoing packets. |
| `cl_showTimeDelta` | `0` |  | Print server time differences. |
| `cl_nodelta` | `0` | D | Ask for uncompressed snapshots. |
| `cl_debugMove` | `0` |  | Graph view angle changes: `1` yaw, `2` pitch. |
| `showpackets` | `0` |  | Print all packets. |
| `showdrop` | `0` |  | Print dropped packets. |
| `timegraph` | `0` | C | Frame time graph. |
| `debuggraph` | `0` | C | Debug graph. |
| `graphheight` | `32` | C | Graph height. |
| `graphscale` | `1` | C | Graph scale. |
| `graphshift` | `0` | C | Graph offset. |
| `s_show` | `0` | C | Print sounds being played. |
| `s_testsound` | `0` | C | Play a test tone. |
| `in_debugjoystick` | `0` |  | Joystick debugging (only in builds with joystick support). |

### Collision

| Setting | Default | Flags | Description |
|---|---|---|---|
| `cm_noAreas` | `0` | C | Ignore area portals. |
| `cm_noCurves` | `0` | C | No collision with curves. |
| `cm_playerCurveClip` | `1` | SC | Player collision with curves. |
| `cm_debugSize` | `2` |  | Size of collision debug drawing. |
| `r_debugSurface` | `0` | C | Draw collision or curve debug surfaces. |
| `r_debugSurfaceUpdate` | `1` |  | Update the debug surface. |

### Renderer diagnostics

| Setting | Default | Flags | Description |
|---|---|---|---|
| `r_speeds` | `0` | C | Print rendering statistics (values `1` to `6` pick the set). |
| `r_showImages` | `0` |  | Draw all loaded textures: `1` same size, `2` relative size. |
| `r_showtris` | `0` | C | Wireframe. |
| `r_shownormals` | `0` | C | Draw surface normals. |
| `r_showsky` | `0` | L | Draw the sky in front of everything. |
| `r_showcluster` | `0` | C | Show the current visibility cluster. |
| `r_lockpvs` | `0` | C | Freeze the visible set. |
| `r_novis` | `0` | C | Ignore the visibility data. |
| `r_nocull` | `0` | C | Disable culling. |
| `r_norefresh` | `0` | C | Skip rendering the scene. |
| `r_drawworld` | `1` | C | Draw the world. |
| `r_drawentities` | `1` | C | Draw entities. |
| `r_skipBackEnd` | `0` | C | Skip the rendering back end. |
| `r_nocurves` | `0` | C | Hide curved surfaces. |
| `r_lightmap` | `0` |  | Show lightmaps only. |
| `r_fullbright` | `0` | L | Render without lighting. |
| `r_singleShader` | `0` | LC | Use the default shader everywhere. |
| `r_colorMipLevels` | `0` | L | Colour mipmap levels. |
| `r_nobind` | `0` | C | Disable texture binding. |
| `r_portalOnly` | `0` | C | Draw only the first portal view. |
| `r_clear` | `0` |  | Clear the screen every frame. |
| `r_drawBuffer` | `GL_BACK` | C | Buffer to draw into: `GL_FRONT` or `GL_BACK`. |
| `r_offsetFactor` | GL=-1, VK=-2 | LC | Polygon offset factor. |
| `r_offsetunits` | GL=-2, VK=-1 | LC | Polygon offset units. |
| `r_znear` | `4` | C | Near clipping distance. |
| `r_ambientScale` | `0.6` | C | Ambient light on models. |
| `r_directedScale` | `1` | C | Direct light on models. |
| `r_debuglight` | `0` |  | Print model lighting values. |
| `r_debugSort` | `0` | C | Hide shaders above this sort order. |
| `r_printShaders` | `0` |  | Print shader usage. |
| `r_saveFontData` | `0` |  | Save generated font data. |
| `r_verbose` | `0` |  | Extra renderer startup messages (Win32 builds). |

## Read-only and internal

These report state or are set by the engine. You normally do not change them.

| Setting | Default | Flags | Description |
|---|---|---|---|
| `version` | build string | RI | Engine version. |
| `sys_cpustring` | `detect` | R | Detected CPU. |
| `mapname` | `nomap` | RI | Current map. |
| `sv_running` | `0` | R | A server is running. |
| `cl_running` | `0` | R | A client is running. |
| `sv_paused` | `0` | R | Server is paused. |
| `cl_paused` | `0` | R | Client is paused. |
| `sv_cheats` | `1` | RI | Cheats are allowed. `devmap` turns this on. |
| `sv_serverid` | `0` | RI | Identifier of the current server session. |
| `sv_mapChecksum` | – | R | Checksum of the current map. |
| `sv_paks` | – | RI | Checksums of the server's pk3 files. |
| `sv_pakNames` | – | RI | Names of the server's pk3 files. |
| `sv_referencedPaks` | – | RI | Checksums of referenced pk3 files. |
| `sv_referencedPakNames` | – | RI | Names of referenced pk3 files. |
| `sv_killserver` | `0` |  | Internal flag to stop the server. |
| `com_errorMessage` | – | R | Last error message. |
| `in_availableJoysticks` | detected | R | Detected joysticks (only in builds with joystick support). |
| `cl_auth` | `0` | R | Authentication state (builds with `USE_AUTH`). |
| `cl_auth_engine` | `1` | R | Authentication support version (builds with `USE_AUTH`). |

## Commands

`<x>` is required, `[x]` is optional.

### Connecting and browsing

| Command | Description |
|---|---|
| `connect [-4\|-6] <server>` | Join a server. |
| `reconnect` | Rejoin the last server. |
| `disconnect` | Leave the current game. |
| `localservers` | Search the LAN. |
| `globalservers <master 0-5> <protocol> [keywords]` | Ask a master server for its list. |
| `ping [-4\|-6] <server>` | Ping a server. |
| `serverstatus [-4\|-6] <server>` | Show a server's status. |
| `rcon <command>` | Run a command on a server using `rconPassword`. |
| `serverinfo` | Show server info settings. |
| `systeminfo` | Show system info settings. |
| `clientinfo` | Show your connection state and userinfo. |
| `configstrings` | Print the config strings received from the server. |
| `showip` | Show your network addresses. |
| `cmd <command>` | Send a command to the server. |

### Chat and in-game

| Command | Description |
|---|---|
| `messagemode` | Say to everyone. |
| `messagemode2` | Say to your team. |
| `messagemode3` | Message the player under the crosshair. |
| `messagemode4` | Message the last player who attacked you. |
| `tellme <text>` | Send a private message to yourself. |
| `tellmebutton` | Open the input line for a `tellme` message. |
| `callvote <vote>` | Call a vote, with argument completion. |
| `model [name]` | Show or set your player model. |
| `locations` | List players' countries. Needs `sv_clientTLD 1`. |
| `save`, `savepos` | Save your position (handled by the server, then passed to the game). |

### Movement and actions

These are normally bound to keys. The `+` form runs on key press and the `-` form on release.

| Command | Description |
|---|---|
| `+forward / -forward` | Move forward. |
| `+back / -back` | Move back. |
| `+moveleft / -moveleft` | Strafe left. |
| `+moveright / -moveright` | Strafe right. |
| `+moveup / -moveup` | Jump or swim up. |
| `+movedown / -movedown` | Crouch or swim down. |
| `+left / -left` | Turn left. |
| `+right / -right` | Turn right. |
| `+lookup / -lookup` | Look up. |
| `+lookdown / -lookdown` | Look down. |
| `+strafe / -strafe` | Make turning keys and mouse strafe. |
| `+speed / -speed` | Walk or run toggle. |
| `+mlook / -mlook` | Mouse look. |
| `+attack / -attack` | Fire. |
| `+button0 … +button15 / -button0 … -button15` | Generic game buttons. Their meaning is set by the game. |
| `centerview` | Level the view. |

### Console, config and scripting

| Command | Description |
|---|---|
| `cmdlist [filter]` | List commands. |
| `cvarlist [filter]` | List settings. |
| `print <var>` | Print a setting. |
| `echo <text>` | Print text. |
| `clear` | Clear the active console tab. |
| `condump <file>` | Save the active console tab to a file. |
| `toggleconsole` | Open or close the console. |
| `set <var> <value>` | Set a setting. |
| `seta <var> <value>` | Set and save to the config. |
| `sets <var> <value>` | Set and publish in server info. |
| `setu <var> <value>` | Set and publish in userinfo. |
| `reset <var>` | Restore the default. |
| `unset <var>` | Delete a user created setting. |
| `toggle <var> [values...]` | Flip a setting, or cycle through values. |
| `varfunc <op> <var> <value> [low] [high]` | Arithmetic on a setting: `add`, `sub`, `mul`, `div`, `mod`, `sin`, `cos`; `varfunc rand <var> [base] [modulus]`. |
| `cvar_modified` | List settings changed from their defaults. |
| `cvar_restart` | Reset all settings to their defaults. |
| `cvar_trim` | Remove user created settings. |
| `exec <file>` | Run a config file. |
| `execq <file>` | Run a config file quietly. |
| `vstr <var>` | Run the contents of a setting. |
| `+vstr <var1> <var2> / -vstr` | Run one setting on key press and another on release. |
| `wait [frames]` | Delay the rest of a script. |
| `bind <key> [command]` | Bind or show a key. |
| `unbind <key>` | Remove a binding. |
| `unbindall` | Remove all bindings. |
| `bindlist` | List bindings. |
| `writeconfig [-nd\|-no-defaults] <file>` | Save bindings and saved settings, optionally omitting defaults. |

### Demos, capture and media

| Command | Description |
|---|---|
| `record [name]` | Record a demo. |
| `stoprecord` | Stop recording. |
| `demo <name>` | Play a demo. |
| `video [name]` | Capture to AVI. |
| `video-pipe <name>` | Capture through ffmpeg. |
| `stopvideo` | Stop capturing. |
| `screenshot [silent\|levelshot\|name]` | Save a TGA screenshot. |
| `screenshotJPEG [silent\|levelshot\|name]` | Save a JPEG screenshot. |
| `screenshotBMP [silent\|clipboard\|name]` | Save a BMP screenshot or copy it to the clipboard. |
| `cinematic <file>` | Play a video file. |
| `play <sound> [...]` | Play sounds. |
| `music <file> [loop]` | Play music. |
| `stopmusic` | Stop music. |

### Downloads

| Command | Description |
|---|---|
| `download <file>` | Download a pk3 from `cl_dlURL`. `download -` stops. |
| `dlmap <map>` | As `download`, but first checks whether you have the map. |

### Restarts and information

| Command | Description |
|---|---|
| `vid_restart` | Restart video. |
| `snd_restart` | Restart sound. |
| `in_restart` | Restart input. |
| `net_restart` | Restart networking. |
| `fs_restart` | Reload the file system. |
| `game_restart [mod]` | Restart with another mod folder. |
| `minimize` | Minimise the window. |
| `quit` | Exit. |
| `modelist` | List video modes. |
| `gfxinfo` | Renderer information. |
| `vkinfo` | **VK** Vulkan information. |
| `s_info` | Sound system information. |
| `s_list` | List loaded sounds. |
| `s_stop` | Stop all sounds. |
| `midiinfo` | MIDI information (only in builds with MIDI support). |

### Server administration

`<player>` is a name or a client number from `status`.

| Command | Description |
|---|---|
| `map <map>` | Load a map with cheats off. |
| `devmap <map>` | Load a map with cheats on. |
| `spmap <map>` | Load a map in single player mode. |
| `spdevmap <map>` | Single player mode with cheats on. |
| `map_restart [seconds]` | Restart the current map. |
| `killserver` | Shut down the server. |
| `heartbeat` | Send a heartbeat to the master servers. |
| `status` | List connected players. |
| `dumpuser <player>` | Show a player's userinfo. |
| `kick <player\|all\|allbots>` | Kick players. |
| `kickbots` | Kick all bots. |
| `kickall` | Kick all players. |
| `kicknum <number>` | Kick by client number. |
| `clientkick <number>` | Older name for `kicknum`. |
| `say <text>` | Message everyone. |
| `tell <number> <text>` | Message one player. |
| `filter <player> [keys...] [date <when>] [reason <text>]` | Kick and ban using a filter rule, see [Filtering and bans](../README.md#filtering-and-bans). |
| `filtercmd <rule>` | Add a handwritten filter rule. |
| `teleport <player> [x y z \| player]` | Show a position, or move a player. |
| `forcecvar <player\|all\|allbots> <key> <value>` | Set a userinfo value. An empty value removes it. |
| `spoof <player> <command>` | Run a game command as that player. |
| `sendclientcommand <player\|all> <command>` | Send a server command to clients. |
| `sectorlist` | Show entity sector counts. |

### Files and diagnostics

| Command | Description |
|---|---|
| `path` | Show the file search path. |
| `dir <folder> [ext]` | List files in a folder. |
| `fdir <filter>` | List files matching a pattern. |
| `which <file>` | Show where a file is loaded from. |
| `touchFile <file>` | Open a file so it is marked as referenced. |
| `lsof` | List open files. |
| `fs_openedList` | List opened pk3 files. |
| `fs_referencedList` | List referenced pk3 files. |
| `imagelist` | List loaded textures. |
| `shaderlist` | List loaded shaders. |
| `skinlist` | List loaded skins. |
| `modellist` | List loaded models. |
| `meminfo` | Memory usage. |
| `vminfo` | Loaded virtual machines. |
| `vmprofile` | Virtual machine profile. |
| `error` | Trigger a test error (developer mode). |
| `crash` | Crash on purpose (developer mode). |
| `freeze <seconds>` | Freeze on purpose (developer mode). |
| `changeVectors` | Print network compression byte statistics (developer aid). |

## Command line options

| Option | Effect |
|--------|--------|
| `+set <var> <value>` | Set a setting before startup. Required for startup only (X) settings. |
| `+<command> [args]` | Run a command after startup. |
| `safe` or `cvar_restart` | Start without loading `q3config.cfg` and `autoexec.cfg`. |
| `--version`, `-v` | Print the version and exit (Linux and macOS, first argument only). |

For compile-time options see [BUILD.md](../BUILD.md).

## Not available in current builds

These appear in the source but the standard build files do not compile them in.

| Names | Why |
|-------|-----|
| `banUser`, `banClient`, `banaddr`, `exceptaddr`, `bandel`, `exceptdel`, `listbans`, `rehashbans`, `flushbans`, `sv_banFile` | `USE_BANS` is not defined. Use `filter` instead. |
| `in_joystick`, `in_joystickNo`, `in_joystickUseAnalog`, `in_joyBallScale`, `joy_threshold`, `j_pitch`, `j_yaw`, `j_forward`, `j_side`, `j_up`, `j_pitch_axis`, `j_yaw_axis`, `j_forward_axis`, `j_side_axis`, `j_up_axis` | `USE_JOYSTICK` is not defined. |
| `in_midi`, `in_midiport`, `in_midichannel`, `in_mididevice` | `USE_MIDI` is not defined. |
| `fs_locked` | Replaced by the file handle cache (`USE_HANDLE_CACHE`). |
| `r_ext_alpha_to_coverage` | Disabled in the Vulkan renderer source. |
| `zonelog`, `hunklog`, `hunksmalllog` | Only in memory debugging builds.
