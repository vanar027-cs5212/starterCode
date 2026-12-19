# Student-Added
## OpenGL/Gold Render
### Notes
* The binary is located at `./buildVCPkg/OpenGL/mainRasterizer`. You must `cd buildVCPkg/OpenGL` then `./mainRasterizer` or it won't be able to find the `glsl` shaders.
* To load a json file use `./mainRasterizer /path/to/json`. For example, `./mainRasterizer ../../loadables/solar_system.json`
* If no file is provided, it will default to a three-sphere test scene.

### Gold Project
```sh
# Running the program
$ git clone https://github.com/vanar027-cs5212/starterCode vanar027-starterCode && cd vanar027-starterCode
$ cmake . --preset=default
$ cd buildVCPkg
$ make -j
$ cd OpenGL
$ ./mainRasterizer ../../loadables/solar_system.json
```
#### Camera Controls
* TL;DR: `WASD` to translate, `QE` to zoom, `IK` for pitch, `JL` for yaw, `UO` for roll.  Space + any key doubles movement speed.  `Shift + WASDQE` moves the scene instead of the camera.  `Shift + IJKLUO` orbits the camera around the scene.
```
╒═════════════════════════════════════════╤══════════════════════╕
│                 Action                  │        Key(s)        │
╞═════════════════════════════════════════╪══════════════════════╡
│           Move camera up (+Y)           │         W, ↑         │
├─────────────────────────────────────────┼──────────────────────┤
│          Move camera down (-Y)          │         S, ↓         │
├─────────────────────────────────────────┼──────────────────────┤
│          Move camera left (-X)          │         A, ←         │
├─────────────────────────────────────────┼──────────────────────┤
│         Move camera right (+X)          │         D, →         │
├─────────────────────────────────────────┼──────────────────────┤
│        Move camera backward (-Z)        │          Q           │
├─────────────────────────────────────────┼──────────────────────┤
│        Move camera forward (+Z)         │          E           │
├─────────────────────────────────────────┼──────────────────────┤
│           Move scene up (+Y)            │ Shift + W, Shift + ↑ │
├─────────────────────────────────────────┼──────────────────────┤
│          Move scene down (-Y)           │ Shift + S, Shift + ↓ │
├─────────────────────────────────────────┼──────────────────────┤
│          Move scene left (-X)           │ Shift + A, Shift + ← │
├─────────────────────────────────────────┼──────────────────────┤
│          Move scene right (+X)          │ Shift + D, Shift + → │
├─────────────────────────────────────────┼──────────────────────┤
│        Move scene backward (-Z)         │      Shift + Q       │
├─────────────────────────────────────────┼──────────────────────┤
│         Move scene forward (+Z)         │      Shift + E       │
├─────────────────────────────────────────┼──────────────────────┤
│        Rotate camera left (-yaw)        │          J           │
├─────────────────────────────────────────┼──────────────────────┤
│       Rotate camera right (+yaw)        │          L           │
├─────────────────────────────────────────┼──────────────────────┤
│        Rotate camera up (+pitch)        │          I           │
├─────────────────────────────────────────┼──────────────────────┤
│       Rotate camera down (-pitch)       │          K           │
├─────────────────────────────────────────┼──────────────────────┤
│ Rotate camera counter-clockwise (-roll) │          U           │
├─────────────────────────────────────────┼──────────────────────┤
│     Rotate camera clockwise (+roll)     │          O           │
├─────────────────────────────────────────┼──────────────────────┤
│        Orbit camera left (-yaw)         │      Shift + J       │
├─────────────────────────────────────────┼──────────────────────┤
│        Orbit camera right (+yaw)        │      Shift + L       │
├─────────────────────────────────────────┼──────────────────────┤
│        Orbit camera up (+pitch)         │      Shift + I       │
├─────────────────────────────────────────┼──────────────────────┤
│       Orbit camera down (-pitch)        │      Shift + K       │
├─────────────────────────────────────────┼──────────────────────┤
│ Orbit camera counter-clockwise (-roll)  │      Shift + U       │
├─────────────────────────────────────────┼──────────────────────┤
│     Orbit camera clockwise (+roll)      │      Shift + O       │
├─────────────────────────────────────────┼──────────────────────┤
│              Reset camera               │          C           │
├─────────────────────────────────────────┼──────────────────────┤
│          Double movement speed          │   Space + any key    │
╘═════════════════════════════════════════╧══════════════════════╛
```
### Other Controls
```
╒════════════════════════════════════════════╤══════════╕
│                   Action                   │  Key(s)  │
╞════════════════════════════════════════════╪══════════╡
│ Toggle perspective/orthographic projection │    P     │
├────────────────────────────────────────────┼──────────┤
│      Toggle wireframe/solid rendering      │    M     │
├────────────────────────────────────────────┼──────────┤
│      Toggle constant scene  rotation       │    R     │
├────────────────────────────────────────────┼──────────┤
│          Export ray-traced image           │    X     │
├────────────────────────────────────────────┼──────────┤
│                 Print FPS                  │    T     │
├────────────────────────────────────────────┼──────────┤
│                 Print help                 │    /     │
├────────────────────────────────────────────┼──────────┤
│                Quit program                │   ESC    │
╘════════════════════════════════════════════╧══════════╛
```


## JSON Loader
* To generate an image from a json file, use `./buildVCPkg/renderlib/loadJson`. Run it with no arguments to see available options.

## Bronze
* Testing ray-triangle
  * `./buildVCPkg/renderlib/triangleSpeedTest`
* Testing CLI
  * `for w in {100,200,500,1000}; for h in {100,200,500,1000}; do; ./main -w $w -h $h -s; done` (works in zsh)


## Testing vec3
`cmake --preset=default && cd buildVCPkg && cmake --build . && ./utests/utest_vec3`

This project uses CMake and vcpkg for managing C++ dependencies. It serves as a simple example to test your build setup before we get into more complicated code.

# Existing
## Building Using CMake Presets

We have several CMake Build Presets that are outlined in the CMakePresets.json. Some are for building for Release or Debug mode. Running the default setup is just fine too.

```
cd <path/to/this source>
cmake --preset=default
```

Each preset defines its own build directory and various build variables that are important on that system.

Then, to build this source, you would

```
cd buildVCPkg
cmake --build .
```

Your executables will then be in the build folder. They may be in sub-folders depending on the environment.



## Development Environment Setup

Before you get too deep into this, you will need some tools, depending on your operating system and hardware. To build this, you do need some development tools for C++. The following sections will help with each of your specific environments.  Minimally, you need a terminal, a good C++ editor, a git command line client, and of course a C++ compiler toolchain.

### Linux

The following command in Ubuntu (or related) Linux will get you most of what you might need

```
sudo apt update
sudo apt install build-essential cmake git g++ pkg-config libgl-dev libglu-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev 
```

### macOS

On macOS, you'll will need to get Apple's Xcode development environment and IDE installed. It's on the AppStore.

After this, you will want to install Brew:

```
https://brew.sh/
```

Brew is a package installer for mac os that works well.  You can install pretty much any package with Brew that are available on Linux machines.

```
brew install cmake
```

will get you initially started.


### Windows

Building on Windows requires installing a few packages:

* Visual Studio Community Edition 2022 (or newer - such as 2026) - this includes Microsoft's C++ compiler
* CMake https://cmake.org/download/
* Git Bash https://git-scm.com/downloads - You can use the powershell, but this is a nice Unix terminal for Windows and it comes with git
* VS Code https://code.visualstudio.com - VSCode is a nice editor for C++

When you install Microsoft Visual Studio Community Edition, feel free
to add whatever development languages and frameworks you want, but
certainly add C++ and the graphics libraries (DirectX, etc...). Once
the development environments are installed, make sure to setup your
git SSH keys if you want.


# vcpkg - Generalized Build Instructions for Windows, macos and Linux

Once you have some of the items above, it's time to make sure you've got vcpkg ready on your development machine.

We support a more generalized build system using vcpkg [https://learn.microsoft.com/en-us/vcpkg/get_started/overview](https://learn.microsoft.com/en-us/vcpkg/get_started/overview) and CMake build presets. Vcpkg is a C++ package manager used to pull the dependencies needed to build this code. When used in this way, the cmake build system will pull the needed requirements and not rely on installed system dependencies (meaning you shouldn't have to install all sorts of things, ideally). This can result in the initial build being a little slower as the required dependencies are pulled and compiled, but it does mean that you do not have to manually install our dependencies.

## Setting up vcpkg

To setup vcpkg, you will need to clone the vcpkg repository and setup environment variables that CMake can use to locate your vcpkg install.  More information on vcpkg and specific details for setting it up on different systems (Windows vs. Linux-based systems) can be found here: [https://learn.microsoft.com/en-us/vcpkg/get_started/overview](https://learn.microsoft.com/en-us/vcpkg/get_started/overview). 

Determine a location where you want vcpkg installed. It can be in system location for all users or cloned into your own user account. After cloning, be sure to run the bootstrap batch file in the vcpkg folder.

### TLDR; On Windows

Using git-bash, change directories to where you store your development files. Then, clone vcpkg, as shown below:

```
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
bootstrap-vcpkg.bat
```

Next, you will need to create the VCPKG_ROOT environment variable to point to the location of the vcpkg local repository on your system. You should also add the vcpkg root to your PATH variable. The following focuses on Windows, but the same ideas are needed on Unix systems and your shell's environment variables. On Windows, the ideal way to do this so that it is permanent is to set the variables using the Windows System Environment Variables panel from Settings. You can get to this by searching for Environment in the Windows menu. You will need something like the following:

```
VCPKG_ROOT = "C:\path\to\vcpkg"
```
Then, make sure the VCPKG_ROOT is also in your user Path variable.  You should be able to just add another folder path to the VCPKG_ROOT location.

You will need to quit your Powershell (or git-bash) after this and bring up a new window so the PATH variable information gets propoated.


### TLDR; On Linux and macOS

Using a terminal, change directories to where you store your development files. Then, clone vcpkg, as shown below:

```
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh
```

Next, you will need to create the VCPKG_ROOT environment variable to point to the location of the vcpkg local repository on your system. You should also add the vcpkg root to your PATH variable. On Linux, you will need to determine which shell environment you use.  For bash, you would edit the ~/.bashrc file, and modify the PATH variable a bit, as shown below:

```
export VCPKG_ROOT=/home/willemsn/dev/vcpkg
export PATH="$PATH":"$VCPKG_ROOT"
```

The instructions are similar for macOS. Determine which shell you use (typically zsh), and then add similar lines to the ~/.zprofile file.

Then, when you restart your terminals, you should be able to run the vcpkg program:
```
vcpkg
```

