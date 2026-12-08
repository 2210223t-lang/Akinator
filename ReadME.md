[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))

[![GitHub forks](https://img.shields.io/github/forks/2210223t-lang/akinator)](https://github.com/2210223t-lang/akinator/network/members)
[![GitHub stars](https://img.shields.io/github/stars/2210223t-lang/akinator)](https://github.com/2210223t-lang/akinator/stargazers)
[![GitHub pull requests](https://img.shields.io/github/issues-pr/2210223t-lang/akinator)](https://github.com/2210223t-lang/akinator/pulls)
[![GitHub last commit](https://img.shields.io/github/last-commit/2210223t-lang/akinator)](https://github.com/2210223t-lang/akinator/commits/main)

![Example of program](https://github.com/2210223t-lang/utility/raw/main/akinator.png)


# Akinator

This repo represents a prototype of an simple akinator game, with enabled functions like:
```
1. Playing akinator.
2. Adding new elements into the tree.
3. Comparing nodes.
```

## Features
```
 - To see a window for better immersion, use -q key for running
 - To turn on voicemode, enter -v and print expected voice
 Example:
   -v 'Jamie (Premium)'
 ```
### Debugging

This repository is also supplied with a powerful debugging tool.

For any unexpected result, user can open ```log.html```

There you can find step by step dump of the current system status with expected reasons of failures and the places of failing.

## Structure
```
|
├── execute.cpp <-- runs program
|
├── modes <-- contains assembling func
|   |
|   ├── akinator.cpp     <--- Handles akinator game
|   ├── akinator.h
|   |
|   ├── change.cpp       <--- Handles changing mode
|   ├── change.h
|   |
|   ├── mmu.cpp          <--- Mmu module
|   ├── mmu.h
|   |
|   ├── mode_utility.cpp <--- Stores utility func for other modes
|   ├── mode_utility.h
|   |
|   ├── speak.cpp        <--- Speaking functions ( idk how it works )
|   ├── speak.h
|   |
|   ├── terminal.cpp     <--- Holds terminal parsing func
|   ├── terminal.h
|   |
|   ├── compare.cpp      <--- Handles comparing mode
|   └── compare.h
|
|
├── graph <--- Disassembling func
|   |
|   ├── graphics.cpp <--- Quiz mode handling
|   └── graphics.h
|
|
├── processor <--- SPU functions
|   |
|   ├── asm_utility.cpp <--- Utility functions + config
|   ├── asm_utility.h
|   |
|   ├── calc.cpp        <--- Processor main functions
|   ├── calc.h
|   |
|   ├── commands.cpp    <--- All available commands realisation
|   └── commands.h
|
|
├── debug <--- debugging functions
|   |
|   ├── colours.h
|   |
|   ├── debug_utility.cpp <--- Some debugging utilities
|   ├── debug_utility.h
|   |
|   ├── dump.cpp <--- Dumping functions ( pictures )
|   ├── dump.h
|   |
|   ├── log.cpp <--- Logger-output files
|   └── log.h
|
└── convert <--- Converting functions
    |
    ├── akin.byn <--- Data-base
    |
    ├── read.cpp <--- Reading data-base
    ├── read.h
    |
    ├── write.cpp <--- Writing data-base
    └── write.h

```

# Press ```F``` to pay respect

[Нетреба Николаю](https://github.com/NikolayNetreba) за помощь в тестировании при разработки этого проекта

[Деду](https://soundcloud.com/ilya-dedinsky-619322134?utm_source=clipboard&utm_medium=text&utm_campaign=social_sharing)( ┌(・o・)┐  HELP )


