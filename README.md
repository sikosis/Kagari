# Kagari

Kagari is a Haiku application launcher that tracks recently and frequently used
applications. It can display them in a floating launcher, a Deskbar menu, or both.

## Build on Haiku

Use Haiku's native C++ toolchain, GNU make, and the OpenGL and GLU development
libraries. The build uses Haiku's `makefile-engine` and embeds the original
application resources.

```sh
make -C src
./src/Kagari
```

Kagari reads its preferences and launch history from `Kamnagi/Kagari` under the
directory returned by `finddir B_USER_SETTINGS_DIRECTORY`.

This repository preserves the history of [HaikuArchives/Kagari](https://github.com/HaikuArchives/Kagari).
The original English and Japanese manuals are in `doc_en` and `doc_jp`.
