## NewSkyHLG (based on ShaderGlass)

Overlay for running GPU shaders on top of Windows desktop.

<br/>

### New Features

* while by default ShaderGlass applies shader effects on top of desktop, a new profile switching feature is added for easy management along your games an apps for any profile as long they are in the bundled Profiles folder and follows the numeral sequence and by a dot
* custom shaders for any, or if needed, eligible games (see [Nexusmods](https://www.nexusmods.com/profile/Strangesurname) for tailored profiles) supporting wide gamut screens (but not for that content at the same time) and with the main intention of incorpore HLG (a form of HDR) for games (I know what you are thinking, but as a filmmaker I encourage not to use it with some movies that instead of using tech, hide it, after all wen we close our eyes it would not be dark if it wasn't and this mod aims to value the eyelid purpose) since they have widely adopted the PQ HDR instead which not only demands a compatible screen but it have a misconception as fundament: even when we would measure the intensity of a light it have in nature a density conditioned by the distance to the sun and the surrounding, that a screen would never reach (this is because the amount of light is not the source of light, which would have an amount instead by being the source: an inteligible image is not a real one, and a real one may be intelligible, so the confusion indeed not the disability to understand the world, but the understanding that otherwise would be nothing, and that we would only see if we look further) making our eyes stare at a bright-dark light it doesn't discard as naturally would, so staring instead to a brighter image which otherwise mimic that disposal enabling not so bright light to compare (and I mean that not seeing is still what makes nicer things stand up)
* PQ HDR works with absolute values, but those not only demands a capable screen and complex image design in order to work (thinking carefully in specific values for different things), it would only make the sun blinding, and the sources of light cropped in what would demand them to be treated very similar, going against the characteristics of things; let me give an example: there is a dark storm and the messenger of the lord asks the guards to see him urgently, the torch in there would be very bright and not that much, but if there is a campfire and the same messenger is planning to deceive the lord at plain daylight, our eyes would certainly suffer as they would, so keeping relative values and non source of light dark will make them stand up in night and not in day, and inner lights not to be implemented as different, so paradoxically their uniquity would be preserved in relative values (SDR closest to white) instead of being forced to be that different but not enough, things are different and pretending to manage that granularly is just the sacrifice of what we don't see, being proud of the contrary, and PQ HDR would ignore not just that (not to mention HLG is not an option for game designers, which I suspect would just work in SDR by adapting the highlights to it, as it's intended to be flexible, but not to make SDR screens adapt to HDR (as reverse tone mapping wouldn't either), so the use of "HLG" here is not literal) but to blind _us_, as torches illuminate the night, and camp fires at all.

**(IN PLAIN ENGLISH (since I know can be misleading to understand the arguments in an era of pure practical science, when we are sure we see only for knowing the dips on the floor, even if there are mountains), HDR is useful only in case you are viewing under sunlight, and likely the oposite situation because you wouldn't mostly be using it at work, so this reduces brightness for non light sources or similar in order to make our eyes adapt and take advantage of the brightness of SDR screens for a realistic representation of highlights, and as an ocular adaption simulation, since HDR push the eyes to see brighter illumination and to not adapt to it, as light amount is not just the luminance (the source of light, like the screen) but a dark room around; taking advantage of the Weber/Fechner law (or Stevens' power law) as overall darkness would mean the comparison to the highlight to be more evident despite being the same, so fixing that variable instead of implementing new ones; the reason because things like the sun blinds is not only its brightness, it's because they are alone, so the campfire wouldn't, despite it shows the world, isn't it blinding?)**

### Practical Advise

* it works with cloud gaming platforms like GeForce NOW (and consoles if you stream to a windows pc)
* it may be healthier than an HDR screen or a misused SDR screen
* you must run, every time it applies, your programs in borderless instead of fullscreen
* max out your screen's brightness or it would not work as intended, a VA monitor is recommended (CRT or oled would be better if brightness is not too high nor HDR mode is being used) and around 300cd/m2; also avoid setting contrast in other than the most equilibrated (in hardware keep it high enough to not crush the very light grays into white), often the default setting, except you know what you are doing
* "widegamut" profiles are intended for monitors with functional wide colour gamut (and not to fake it somehow)
* tailored profiles are only for known cases in which the included here are not enough
* run the run.bat for a quick set up with the recommended overall profile but not by flexibility, since the HLGfix is a more raw, worse, though may be better in particular use cases when other profiles mess-up things
* once you set a default profile of your choice through the menu (if you want) you must not run the app through the run.bat, the ShaderGlass.exe instead
* use "Ctrl+Up" for switching from first to last profile or "Ctrl+Down" for switching the other way (this can be changed in the menu, under "Processing" in the toolbar)
* it will not start again after reaching first or last profile so I recommend keeping first the first and all the others upper in the scale
* if you make a custom profile and save it, you must restart the app for switching, same if you take screenshots through ShaderGlass (only way to display the effect of the profile being used) and do not save in the ShaderGlass' main folder.
* manually loaded profiles must have the shader's folder along them so you would have to copy it there (do not cut or the switching will not work either)
* I'm aware it could reduce detail in surfaces, but that hungry for information, that need for crispy differences may be an attempt for not see-ing greater things great, isn't that a difference; as the green pixel from the greenish, the great from the great?
* I don't guarantee anything about how this behaves in other operating systems, feel free to try with Wine

### Screenshot

The Darker window higlight the mod being used (Full, borderless window screen can be toggled with Ctrl+Shift+g).

<img width="1841" height="877" alt="ExampleHLG" src="https://github.com/user-attachments/assets/cb084c05-4080-49f9-be13-509ba646396f" />

A frame from the film "Pastoral: to Die in the Country" demonstrating the relation between realism and photographic goals, as any photographic decision relies in a deviation from reality (even if none) that should not rely in technical issues, as long they aren't

<img width="1274" height="934" alt="Pastoral" src="https://github.com/user-attachments/assets/eda93ec2-cfc5-4f07-aeb5-598371df84fb" />

### Requirements

* __Windows 10, version 2004__ (build 19041) or __Windows 11__
  * will work on version 1903 but in limited capacity (no Desktop Glass mode)
  * Windows 11 allows the __removal of yellow border__ (see [FAQ](FAQ.md#windows-10) for tips on avoiding it on Windows 10)
* DirectX 11-capable GPU

### Download

ShaderGlass (v1.3.2, 1 Nov 2026)

[https://github.com/Strangesurname/NewSkyHLG/releases/tag/1.0](https://github.com/Strangesurname/NewSkyHLG/releases/tag/1.0)

[Click for GTA VI Profile Download](https://github.com/Strangesurname/NewSkyHLG/blob/Profile-Switcher/Profile-for-GTAVI/NewSkyHLG.zip?raw=true)

### ShaderGlass Instructions & Manual

See [Online Manual](https://mausimus.github.io/ShaderGlass/MANUAL.html) for option explanations and Frequently Asked Questions.

Check out [Online Manual](https://mausimus.github.io/ShaderGlass/MANUAL.html) for details.


<br/>

### Notices

* ShaderGlass application is provided under [GNU General Public License v3.0](LICENSE)

* Includes precompiled shaders from [libretro/RetroArch shader repository](https://github.com/libretro/slang-shaders).
Please refer to copyright notes within shader code for detailed copyright and license information about each shader.

* Big kudos to RetroArch team, emulator developers and the wide retro community!

* App icon courtesy of Icons-Land

* Thanks to @lonestarr and @EndlesslyFlowering for PRs and everyone for feedback and testing
