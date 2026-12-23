# TrueType Font Docs

I will be using the Microsoft docs instead of the Apple docs. The Microsoft docs have the same
amount of information but are structured better and easier to follow. You can still use the Apple
documentation just fine, but I recommend the Microsoft documentation if you want to understand
the font format described in these notes.

* [TrueType Microsoft Documentation](https://learn.microsoft.com/en-gb/typography/opentype/spec/otff)
* [TrueType Apple Documentation](https://developer.apple.com/fonts/TrueType-Reference-Manual/)

Author: Sebastian Lague (OMG Thank you)
* [Coding Adventure: Rendering Text](https://www.youtube.com/watch?v=SO83KQuuZvg&t=40s)


# Notes

See [NOTES.md](NOTES.md) for development notes and my thought process.

# Purpose

A library and note-taking repository, used for understanding how TrueType fonts work alongside the
documentation. It is a study of how TrueType fonts work and how I would use them in a project from scratch.

## Reasoning

Some libraries I've seen on GitHub have:

* Confusing codebases
* Little to learn from (a glyph is created with one function call)
* Little explanation

## Library

A library that gives users TrueType file functions, with the opportunity to learn how TrueType
really works.

### What am I looking at?

A TrueType font file is binary data, and every multi-byte number in it is stored in big-endian order.
The file starts with a table directory that lists each table's 4-character tag, its offset, and its
length. To find a table, such as `cmap`, you search the directory for the tag `cmap` and then jump to
the offset stored in that entry.

Don't be afraid to use an LLM to help when you're confused or stuck, as long as you're learning something.
