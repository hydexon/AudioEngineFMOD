<div align="center">
  <img src="fmod_logo.png">
</div>

# FMOD Studio for O3DE AudioSystem.

**WARNING:** This gem is tested against latest `development` branch of O3DE, so stable versions of O3DE are untested, unless this [o3de/PR#19976](https://github.com/o3de/o3de/pull/19976) made into the stable branches.

This gem provides a AudioSystem implementation for O3DE using FMOD Studio, this gem also aims to be simpler in their asset pipelines
for soundbanks and individual audio streaming files, removing the need to generate settings, special dependency files generated through
scripts separatedly, as well to be fully multiplatform in both runtime and authoring.

**NOTE:**: Users wil need to download FMOD Engine SDK from [FMOD website](https://www.fmod.com/download), extract and set the FMOD SDK root folder
in CMake under the `FMOD_ROOT` variable, or set an environment variable called `FMOD_HOME` in your system.

## Project Info generator script to FMOD Studio.
In order to maintain your O3DE project clean, you don't need to copy your FMOD project within O3DE, in order to do this, you need to install a small tool script located `Scripts/generateO3DEProjectInfo.js` to your installation of FMOD Studio, you have two options: project-based or installation based.

Both options enables FMOD Studio generate the required JSON file called *"FMODProjectInfo.json"* needed by the Audio Control Editor within the O3DE Editor with the the AudioEngineFMOD gem enabled, the JSON generation is triggered manually by clicking **Scripts > O3DE FMOD AudioSystem > Generate FMOD Project Info** in FMOD Studio Main Menu, will generate an JSON file in your project directory, and building banks into O3DE Assets/Audio/FMOD/Banks, will generate the file into Assets/Audio/FMOD where the editor will look for.

### Installing script to your FMOD Project
Just simply copy the script to your project's Scripts directory (i.e `%project_root_directory%/Scripts`), create the "Scripts" folder if needed

### Installing script to your FMOD Studio install

Copy the script in the following locations according your platform:
* **Windows**: `%localappdata%/FMOD Studio/Scripts`
* **Mac**: `~/Library/Preferences/FMOD Studio/Scripts`
* **Linux**: `~/.config/fmod-studio/Scripts`

## Roadmap

* Support for AudioSources (i.e File/Network Streaming, Microphone Input, etc through FMOD's Programmer Instruments)
* *Nice to have*: Using enumeration labels for Switch States when available.
* ~Localization (Might need some external tools/scripts)~
* SteamAudio Support.

**Sound Engineer/Programmer feedback welcome!**

This Gem is in early beta stage, already implemented and tested most of the features shown and basic tested with the FMOD's Example Project and implemented most features from O3DE Audio System gem, there might be wonky bugs or something i forget to implement, so i'll appreciate any feedback to improve it as i can!.
