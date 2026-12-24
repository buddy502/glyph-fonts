# IMPORTANT
Read to understand certain concepts, it's also important to use both the apple and microsoft documentation.
The apple documentation is complex and not organized well in my opinion, found that out the hard way.

# Increasing bits
In some sections of the code you might seem confused by the 'random' numbers I add to variables.
For example, "uint16_t numTables = read_u16(font + 4);" In this case the first 2 bits (font + 2)
is the version and font + 4 is the number of subtables.

This was also confusing me at first, "const unsigned char* entry = font + 12 + (i * 16);"
    * The 12 bytes is the TableDirectory
    * The 16 bytes is the TableRecord that comes after TableDirectory
        * The Tag type in the TableRecord is an array of 4 uint8's

In any case, if you are confused about bit addition, it's most likely going to be a change in tables or subtables.

# Possible changes
Passing in the font to each function could be annoying at some point. I'll probably change it to a struct
at some point or leave it if there's no reason to.

## Code structure
* Since the file is simply just a pointer to memory, you can iterate through the tables using the bit addition
as demonstrated earlier.
For example, a function could give you an unsigned char* where the function iterates
through until it finds the table. Then you can just call the function to get the table location. 

* When reading through the table directories, there are different locations you read from. There is a tag directory
as well as the offset directory where you read from the tags. You need to go into the offset before reading any values.
For example, you find 'cmap', then + 8 into offset where you can then start read variables like major version and minor version.

### Thought process
Normally, other libraries that use text require a font that needs to be loaded. Loading a font means parsing
the tables and sets things like font size etc. Using the font on the other hand means calling to some function
that rasterizes the glyphs from the outlines.

Drawing a glyph takes many steps, currently I don't know how you would draw a glyph out of the thousands
from just the tags given.
