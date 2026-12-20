# Changelog
## 0.7.0 - 2026-12-20: The C++ Update
- This programme is now written in `C++`.
## v0.6.0 - 2026-10-06: Dirge
`Deprecated`
- `Everything` is now `deprecated`.
## v0.5.0 - 2026-03-13
`Changed`
- Minor semantical changes.
## v0.4.0 - 2026-03-13
`Changed`
- The `ReadFiles` function now takes in the [fayl.Path](https://pkg.go.dev/github.com/Polshkrev/gopolutils@v1.26.4/fayl#Path) root of the target search directory.
## v0.3.0 - 2026-02-24
`Added`
- Added the `Page` type.
- Added the `Section` enum.
- Added the `FindAllNames` function.
- Added the `FindBySection` function.
## v0.2.2 - 2026-02-14
`Changed`
- Minor `concurrency` improvements. This change merely slightly changes the behaviour of a private `concurrent` helper function, therefore a new minor version bump is not warrented.
## v0.2.1 - 2026-02-14
`Changed`
- Searching is now case-`insensitive`. This change merely adds a private helper function, therefore a new minor version bump is not warrented.
## v0.2.0 - 2026-02-14
`Added`
- `cmd`
    - Added the `-read` runtime flag.
    - Added the `-write` runtime flag.
    - Added the `-o` runtime flag.

`Changed`
- The `GetFiles` function has been renamed to `ReadFiles` to better represent the intent of the function.
- The `FindByTitle` function now accepts a [goserialize.Object](https://pkg.go.dev/github.com/Polshkrev/goserialize@v0.9.0#Object) instead of a [collections.View](https://pkg.go.dev/github.com/Polshkrev/gopolutils@v1.25.0/collections#View) of [fayl.Path](https://pkg.go.dev/github.com/Polshkrev/gopolutils@v1.25.0/fayl#Path)s.
- The `FindByTitle` function now returns a `string` rather than a slice of `bytes`.
## v0.1.0 - 2026-01-30: The Initial Update
`Added`
- Added the `FindByTitle` function.
- Added the `GetFiles` function.