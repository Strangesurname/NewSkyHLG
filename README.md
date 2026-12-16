![License](https://img.shields.io/github/license/mausimus/ShaderGlass?color=red) ![GitHub Stars](https://img.shields.io/github/stars/mausimus/ShaderGlass?color=yellow) ![Downloads](https://img.shields.io/github/downloads/mausimus/ShaderGlass/total) ![Latest Release](https://img.shields.io/github/release-date/mausimus/ShaderGlass?label=latest%20release&color=blue) ![Beta Release](https://img.shields.io/github/release-date-pre/mausimus/ShaderGlass?label=beta%20release&color=orange)

## NewSkyHLG (based on ShaderGlass)

Overlay for running GPU shaders on top of Windows desktop.

<br/>

### New Features

* while by default ShaderGlass applies shader effects on top of desktop, a new profile switching feature is added for easy management along your games an apps for any profile as long they are in the bundled Profiles folder and follows the numeral sequence and by a dot.
* custom shaders for any, or if needed, eligible games (see [Nexusmods](https://www.nexusmods.com/profile/Strangesurname) for tailored profiles) supporting wide gamut screens (but not for that content at the same time) and with the main intention of incorpore HLG (a form of HDR) for games (I know what you are thinking, but as a filmmaker I encourage not to use it with some movies that instead of using tech, hide it, after all wen we close our eyes it would not be dark if it wasn't and this mod aims to value the eyelid purpose) since they have widely adopted the PQ HDR instead which not only demands a compatible screen but it have a misconception as fundament: even when we would measure the intensity of a light it have in nature a density conditioned by the distance to the sun and the surrounding, that a screen would never reach (this is because the amount of light is not the source of light, which would have an amount instead by being the source: an inteligible image is not a real one, and a real one may be intelligible, so the confusion indeed not the disability to understand the world, but the understanding that otherwise would be nothing, and that we would only see if we look further) making our eyes stare at a bright-dark light it doesn't discard as naturally would, so staring instead to a brighter image which otherwise mimic that disposal enabling not so bright light to compare (and I mean that not seeing is still what makes nicer things stand up).

### Practical Advise

* First of all, max out your screen's brightness or it would not work as intended, a VA monitor is recommended (oled would be better and CRT would be great) and around 300cd/m2; also avoid setting contrast in other than the most equilibrated (in hardware keep it high enough to not crush the very light grays into white), often the default setting except you know what you are doing
* "widegamut" profiles are intended for monitors with functional wide colour gamut (and not to fake it somehow)
* run the run.bat for a quick set up with the recommended overall profile but not by flexibility, since the HLGfix is a more raw, worse, though may be better in particular use cases when other profiles mess-up things
* it work with cloud gaming platforms
* once you set a default profile of your choice through the menu (if you want) you must not run the app through the run.bat and the ShaderGlass.exe instead
* use "Ctrl+Up" for switching from first to last profile or "Ctrl+Down" for switching the other way (this can be changed in the menu, under "Processing" in the toolbar)
* it will not start again after reaching first or last profile so I recommend keeping first 3 first and all the other upper in the scale
* if you make a custom profile and save it, you must restart the app for switching
* manually loaded profiles must have the shader's folder along them so you would have to copy it there (and not crop or the sswitching will not work either)
* once you set a default profile through the menu you must not run the app through the run .bat
* I'm aware it could reduce detail in surfaces, but that hungry for information, that need for crispy differences may be an attempt for not see-ing greater things great, isn't that a difference; as the green pixel from the greenish, the great from the great?
* I don't guarantee anything about how this behaves in other operating systems, feel free to try

### Screenshots

The Darker window higlight the mod being used (Full, borderlesswindow screen can be toggled with Ctrl+Shift+g).

<img width="1841" height="877" alt="ExampleHLG" src="https://github.com/user-attachments/assets/cb084c05-4080-49f9-be13-509ba646396f" />

### Download

ShaderGlass (v1.3.2, 1 Nov 2026)

[https://github.com/Strangesurname/NewSkyHLG/releases/tag/1.0](https://github.com/Strangesurname/NewSkyHLG/releases/tag/1.0)


<br/>

### Original Features

* built-in [RetroArch](https://github.com/libretro/RetroArch) shader library (1200+ shaders!) covering:
  * CRT monitor simulation
  * image upscaling
  * TV, VHS and handheld simulation
  * softening, denoising, blur, sharpen and many more
* works with most emulators, retro platforms and pixel art editors including:
  * [DOSBox](https://www.dosbox.com/), [FS-UAE](https://github.com/FrodeSolheim/fs-uae), [Altirra](http://www.virtualdub.org/altirra.html),
  [ScummVM](https://github.com/scummvm/scummvm), [AGS](https://github.com/adventuregamestudio/ags), [VICE](https://sf.net/projects/vice-emu), [Aseprite](https://www.aseprite.org/) etc.
* excellent companion for pixel art showing shaded and/or aspect-ratio corrected preview
* you can even use it on top of YouTube, Twitch or modern games
* allows capture from a USB source (webcam or capture card)
* saving and loading profiles
* import of external .slangp/.slang shaders
* high customizability with various options, operating modes and shader parameters
* can be captured by OBS (using Game Capture source)

Check out [Online Manual](https://mausimus.github.io/ShaderGlass/MANUAL.html) for details.

### Requirements for ShaderGlass

* __Windows 10, version 2004__ (build 19041) or __Windows 11__
  * will work on version 1903 but in limited capacity (no Desktop Glass mode)
  * Windows 11 allows the __removal of yellow border__ (see [FAQ](FAQ.md#windows-10) for tips on avoiding it on Windows 10)
* DirectX 11-capable GPU
* __Linux__: running under Wine/Proton is supported since 1.3 using ScreenCast+PipeWire for capture (clone mode only)

<br/>

### ShaderGlass Instructions & Manual

See [Online Manual](https://mausimus.github.io/ShaderGlass/MANUAL.html) for option explanations and Frequently Asked Questions.

<br/>

### Code

Built using Visual Studio 2022 using ISO C++ 20, Windows SDK 10.0.26100, Windows Capture API and DirectX 11.

ShaderGlass includes a limited implementation of RetroArch shader back-end using DirectX 11.
[ShaderGen](ShaderGen) is a command-line tool for converting Slang shaders 
into .h files which can be precompiled in ShaderGlass. The conversion process relies on:
1. [glslang](https://github.com/KhronosGroup/glslang) for converting Slang/GLSL shaders to SPIR-V
2. [SPIR-V cross-compiler](https://github.com/KhronosGroup/SPIRV-Cross) for converting those to HLSL (DX11 format)
3. [Direct3D Shader Compiler (fxc.exe)](https://developer.microsoft.com/en-us/windows/downloads/windows-10-sdk/) for pre-compiling into bytecode

<br/>

### Notices

* ShaderGlass application is provided under [GNU General Public License v3.0](LICENSE)

* Includes precompiled shaders from [libretro/RetroArch shader repository](https://github.com/libretro/slang-shaders).
Please refer to copyright notes within shader code for detailed copyright and license information about each shader.

* App icon courtesy of Icons-Land

* Big kudos to RetroArch team, emulator developers and the wide retro community!

* Thanks to @lonestarr and @EndlesslyFlowering for PRs and everyone for feedback and testing :thumbsup:
