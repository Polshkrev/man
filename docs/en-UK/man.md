# Man
This library provides functionality for interacting with `manual` pages. It maintains a global cache of manual page `paths`, making use of the filename and associated manual section. This document is `only` for the `library`. For the `command` usage, refer to the supplied `man.1` file.
## Table of Contents
1. [Usage](#usage)
   1. [Cache](#cache)
   2. [Lookup](#lookup)
   3. [Environment](#environment)
## Usage
There is not much to say about using this library. It is a single header, after all. No elaborate installation procedure, no collection of seventeen dependencies, and no ceremonial sacrifice to the build system. One would hope this is manageable.
A simplified `installation` of this library is rather straightforward. First, include the supplied `man.hpp` file as required, define `MAN_IMPLEMENTATION` in exactly `one` translation unit. Then the rest is a matter of `calling` the `functions` provided below. If this presents a challenge, perhaps the `documentation` should be read twice, or the local councilman should be phoned up for an increase in education spending.
### Cache
Since the manual pages are not yet smart enough to register themselves, the `fill_cache()` function should be called to build an `in-memory` cache which the other functions defined in this library will utilise. This function takes in a `view` to a `polutils::fayl::directory_t`, iterating over its files to `fill` the in-memory `cache`. The `filename` of each entry within the directory identifies the `lookup` name of the manual page, while its `extension` determines the associated manual `section`.
Files with `unrecognised` extensions &mdash; such as those not defined in the `section_t` enum &mdash; or `duplicate` filename-and-section combinations cause this function to return `false`. Entries inserted `before` the failure are `retained`. There is no rollback; the cache has already made its arrangements.
The cache is `global`. Subsequent calls to `fill_cache()` add to its existing contents rather than replacing them. There is `no` public procedure for `clearing` the cache, so it is worth deciding what belongs in it.
To `validate` a fully successful `filling` of the cache, the `cache_size()` should returns the `total` number of `successfully` indexed manual page entries.
### Lookup
The `find()` function retrieves the file system `path` associated with a manual page `name` and `section`.
If `section_t::None` is passed to this function, the `first` available section is returned. Since the cache is `unordered`, the selected section is `unspecified`. The machine has its reasons, presumably.
The `path` returned by `find()` is `non-owning`. It refers to the `string` maintained by the `cache` and does `not` take ownership of its underlying `data`. This is intentional; somebody has to be sensible around here.

A call to the `sections()` function retrieves the `available` manual `sections` associated with a given page `name`. If the name can `not` be found, an `empty` vector is returned. No page, no sections. A perfectly reasonable outcome.
### Environment
As with the `original` utility, this code uses the `MANPATH` environment variable as the `default` `search` location to `fill` the cache. The `target()` function is used to `access` the `MANPATH` variable from the user's `environment`. The `MANPATH` environment variable name is used by `default`, although an `alternative` variable name `can` be supplied.
If the requested environment variable is `not` defined, a `ValueError` is thrown. There is little point in searching for a `path` that has not been provided.
The returned value is `not` `validated`. Whether it represents an `existing` directory is a separate matter, and one that this function has decided, quite reasonably, to leave alone. The `validation` of the path has been delegated to the other functions of this library.