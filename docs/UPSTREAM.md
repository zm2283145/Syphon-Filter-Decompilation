# Upstream source

This project uses [psxports/SyphonFilter-xport](https://github.com/psxports/SyphonFilter-xport)
as its source base, imported from commit
`fd6cfe6512b384fba66d58790814fc4b544c28cb`.

The initial import is in `src/xport/`. Its original MIT license and copyright
notice for Timur Gagiev are preserved in the root `LICENSE` file. Upstream's
icon and other non-source artwork are excluded. The original checkout remains
local and ignored under `reference/`.

The working repository is a GitHub fork under `zm2283145/Syphon-Filter-Decompilation`.
Its history descends directly from the four original upstream commits; the
earlier independent local import history was not published. Existing upstream
source was moved from `src/` to `src/xport/` before applying our source cleanup.
Inherited artwork is removed from the current tree, while the original upstream
commits remain intact. No disc images, extracted assets or original linker maps
are added by our commits.

Upstream is a draft native port, with inferred interfaces, adapters and
unfinished code. Importing or renaming a function does not establish that its
existing C implementation matches the game. New changes distinguish symbol
identity, source-file attribution and implementation verification.

`src/recovered/` contains newly authored small C reconstructions that can be
tested independently against locally supplied executables. The full port still
requires upstream's separate xport runtime and an appropriate Windows SDK.
