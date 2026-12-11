# TrueType Font Docs
* [TrueType Apple Documentation](https://developer.apple.com/fonts/TrueType-Reference-Manual/)
After some consideration, I think it's best to ignore the Apple documentation. The Microsoft docs has
the same amount of information but it's structured better.
* [TrueType Microsoft Documentation](https://learn.microsoft.com/en-gb/typography/opentype/spec/otff)

# Notes
See [NOTES.md](NOTES.md) for development notes and my thought process.

# Purpose 
A library and note taking repository. Used for understanding how TrueType fonts work with documentation.
A study for how TrueType fonts work and how I would use them in a project from scratch.

## Reasoning
Some libraries I've seen on github have:
    * Confusing codebases
    * Cannot learn from it (create glyph with one function)
    * Little explanation

## Library
Creates a library that gives users the ability to use TrueType file functions with the oportunity to learn
how TrueType truly works.

### What am I looking at?
TrueType font files are just files filled with binary in Big-Endian format. To access certain areas you
read through the file and find tables at certain bits. For example, to find the cmap table you just
iterate through the font file until you get the ascii characters 'c' && 'm' && 'a' && 'p'.

Don't be afraid to use an LLM to help when you're confused or stuck as long as you're learning something.
