<div align="center">

# Moria 1.10 (1984) - Recovered from a VAX/VMS `.OBJ` File and Reverse Engineered to ANSI C89.

*The earliest known surviving build of Moria, reconstructed from a University of Oklahoma tape dump dated May 25, 1984.*

[**Download Prebuilt Binaries (Releases)**](https://github.com/atsb/dungeons-of-moria-110/releases) · [The Story](#the-story) · [What Makes This Different](#what-makes-this-different) · [Controls](docs/CONTROLS.md) · [Building from Source](#building-from-source) · [License](LICENSE)

![Moria 1.10 running in a terminal](docs/moria110.png)

</div>

---

## The Story

For a long time, I've been searching for those 'lost' Moria builds and sources. For a time, I almost gave up. After the passing of Moria's author in 2022, this rekindled my search as it would be a fitting tribute to the community and to RAK to have the earliest known works.

Surprisingly the search did not take long and within a year, I had located a single VAX/VMS `.OBJ` file (unlinked object file), 7 subdirectories into a lost and forgotten 1984 VAX/VMS tape from the University of Oklahoma. I have no idea who else, if anyone, ever noticed this, but as a Software Engineer.. I knew exactly what I found, The Holy Grail of Moria! <3

Turns out, Moria 1.0 and 1.10 were only distributed as an `.OBJ` file with users relinking if they had issues.

To many, a lone, unlinked object file may be passed off as non-runnable junk. To me, however, it is the opposite. A VAX/VMS `.OBJ` file contains the compiled contents of all the include files, static tables, symbol info, and relocation records in a very neat format (I LOVE VAX).

## The Good, the Bad and the Ugly

Now, VAX itself is a quirky architecture, and reverse engineering it requires a niche skill in first understanding VAX itself. Unlike reverse engineering a linked x86 or ARM binary, an unlinked VAX/VMS `.OBJ` file doesn't have fixed virtual addresses, it is instead, split into relocatable sections (`PSECT`s), scattered with local offsets and potential unresolved external references, not laid out in one neat ordered image. (VAX procedures do use 2-byte entry masks and the `.OBJ`'s `GSD` lists the global symbols and `PSECT`s, which helps, though you still have to piece each of the sections and relocations back together manually).

And to even begin to decompile, disassemble and rewrite, you need to understand VAX instructions and need tools to do this (normal reverse engineering tools do not natively out of the box support VAX, and even less support a VAX/VMS `.OBJ` file).

## The Tooling

So.. I basically wrote my own tools for it. Static VAX binary analysis tools to get table layouts, instructions and a basic skeleton out of it. I also wrote my own VAX `.OBJ` disassemblers with correct offsets that would identify and disassemble any instruction, function etc.. that it found.

It wasn't easy of course, but I have ADD and it provides me a huge boost of motivation when its something that interests me :)

## What Came Next

After I had the `.OBJ` exhaustively disassembled into VAX assembler and static table layouts in CSV format, I set to work. Now, I've been porting, maintaining, playing roguelikes for a long time.. and for the most part, the retro 80's roguelikes use similar math and calculations for many things and the later ones use the same featuresets like books, spells etc.

So I created a basic skeleton of a roguelike (with Moria-style filenames), and from there, I read the VAX instructions and wrote them into portable ANSI C89.

It is obviously, more difficult than it sounds.. however, do it long enough and much of it becomes muscle memory to some extent. The few 'gotchas' are needing to use VAX `F_floating` (`F_FLOAT`) for some math calculations in order for the RNG/Dungeon etc.. generation to be identical to the original.

## After It All Came Together

Fast forward a few years (yes years), and 'et voila!' I entered the last instructions, and officially gave it the 'Gold' stamp of approval in early/mid December 2026.

The most surreal part.. was being the only person on Earth playing Moria 1.10, for the first time since the mid-80's.. its one of those feelings that really give you that sense of achievement and satisfaction. You can sit there and say "I am literally the one and only one playing this, having this, right now". I think for many deep system programmers / reverse engineer-capable programmers, those moments before releasing it, are these wonderfully surreal moments.. it makes it all worth it really. Knowing you've brought back history, lost media, something that can be enjoyed, appreciated by a new generation who highly likely, only have played Moria 4.43 and higher.

## What Makes This Different

See [Differences from Moria 4.x](docs/DIFFERENCES_FROM_MORIA_4.x.md) for a full breakdown of what makes Moria 1.10 different from later versions. Additional documentation can be found in the [`docs/`](docs/) directory:

- [Differences from Moria 4.x / UMoria](docs/DIFFERENCES_FROM_MORIA_4.x.md)
- [Modern Keyboard Controls Guide](docs/CONTROLS.md)
- [Original 1984 MORIA 1.0 Documentation](docs/MORIA1.0.doc)

## Building from Source

Moria 1.10 is written in strict portable **ANSI C89** (`-std=c89 -pedantic` / `/TC /Za`) and only requires a standard C compiler and a `curses` library (`ncurses`, BSD `libcurses`, or `PDCurses`).

### Linux (Debian / Ubuntu / Fedora / Arch)

Install `ncurses` development headers and run `make`:

```sh
# Debian / Ubuntu
sudo apt-get install build-essential libncurses-dev
make

# If your system provides libncurses without a libcurses symlink:
make CURSES_LIBS=-lncurses
```

### FreeBSD / OpenBSD / NetBSD / macOS

System `curses` and `make` work out of the box with no external packages required:

```sh
make
```

### Windows (Visual Studio / MSVC + PDCurses)

Install `pdcurses` via [vcpkg](https://github.com/microsoft/vcpkg) and run [`build_nmake.bat`](build_nmake.bat) (`x64`, `x86`, or `arm64`):

```bat
vcpkg install pdcurses:x64-windows
build_nmake.bat x64 all
```

### Running & Data Files

Prebuilt release archives place the executable and all runtime `.DAT` files (`HOURS.DAT`, `MORIA.DAT`, `MASTER.DAT`, `TOPTWENTY.DAT`) together in the same directory so the game is immediately playable. When running a local build from source, copy the `.DAT` files from [`data/`](data/) into the same directory as the compiled `moria110` / `moria110.exe` binary.

## License

Released under the [GNU General Public License v3.0](LICENSE).

## Closing Statements

It has been an absolute honor to find, to restore, to play, to be a part of the wonderful roguelike community. Here are to many more years of finding, playing, enjoying and being the torchbearers for new generations of roguelike players!

*PS* yes, my kids played it and asked about the 'graphics' -__- (I'm working on it, they will be hardcore fans one day) :)

All the best and happy playing!