# Crossy

<p align="center">
  <img src="./assets/core/BlockyRoadTitle.png" height="300px" />
</p>

[![pipeline status](https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-29/badges/main/pipeline.svg)](https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-29/-/commits/main)

> A simple but fun game inspired by Crossy Road. Brought to you by the *Serre-Câble* team.

## Table of Contents

- [Table of Contents](#table-of-contents)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Installation](#installation)
- [Usage](#usage)
- [Contributing](#contributing)
- [License](#license)
- [Acknowledgements](#acknowledgements)
- [Disclaimer](#disclaimer)

## Getting Started

### Prerequisites

- [GNU Make](https://www.gnu.org/software/make/)
- [SDL2](https://www.libsdl.org/)
- A C compiler (e.g. [GCC](https://gcc.gnu.org/), [Clang](https://clang.llvm.org/))

### Installation

1. Clone the repo

   ```sh
   git clone https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-29.git
   ```

2. Update the submodules

   ```sh
   git submodule update --init --recursive
   ```

3. Build the project

    ```sh
    make BUILD_TYPE=release
    ```

The binary will be created in the `bin/` directory.

> [!NOTE]  
> You can specify the compiler you want to use by setting the `CC` variable : `make CC=gcc`

## Usage

You can also build and run the project using:

```sh
make run
```

...to run the GUI.

If you just want to run the CLI version of the game, you can use

```sh
make run/cli
```

Use the `help` command to see the available commands:

```sh
make help
```

## Contributing

The members all need to have its own branch to work on.

The branch name is the following : `username/dev`.

To work on a specific feature or bug, you can create a "sub-branch" with your dev branch as a base and the following name : `username/dev@feature`.

Before pushing to main, you need to create a merge request, which is to be reviewed by the owner of the code as defined in the [`CODEOWNERS`](./CODEOWNERS) file.

## License

Distributed under the MIT License. See `LICENSE` for more information.

## Acknowledgements

- [Crossy Road](https://www.crossyroad.com/) — The original game
- [SDL2](https://www.libsdl.org/) — The library used for graphics and input
- [snow](https://github.com/mortie/snow) — The testing library

## Disclaimer

This project is a school project.
