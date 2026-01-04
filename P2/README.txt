Project: Word Count and Directory Traversal
------------------------------------------------------------------------------------------------------------------------------------------
Authors:
Cian Dowd (netID: ccd94)
Greg Moore (netID: gdm63)
------------------------------------------------------------------------------------------------------------------------------------------

This program reads text files or directories containing text files, counts occurrences of each word within and sorts the results by frequency, then by lexicographic order. 
Words are defined as sequences of alphabetic letters, hyphens, and apostrophes. The program supports directory traversal to process multiple files recursively.

------------------------------------------------------------------------------------------------------------------------------------------
Features:

File Processing: Reads text files and counts word occurrences.
Directory Traversal: Processes all .txt files in a given directory, recursively handling subdirectories.
Word Normalization: Treats alphabetic sequences as words, considering hyphens and apostrophes.
Sorting: Sorts words by frequency and lexicographically in descending order.

------------------------------------------------------------------------------------------------------------------------------------------
Compilation and Execution

Requirements:
C compiler (e.g., gcc)
POSIX-compliant system (for directory traversal and file handling functions)

------------------------------------------------------------------------------------------------------------------------------------------
Compilation

gcc -o wordcount wordcount.c

Usage
To run the program, specify one or more files or directories as arguments:

./wordcount <file_or_directory> [<file_or_directory>...]
Examples
To process a single file:

./wordcount example.txt

To process all .txt files in a directory recursively:

./wordcount ./texts/

Program Details

Functions

add_word: Adds or increments a word in the array if it exists, ensuring unique entries.
parse_words: Parses text and identifies valid words, handling edge cases such as hyphens at word boundaries.
sort_print: Sorts the array of words by frequency and prints them.
process_file: Reads text from a file in chunks and sends it to parse_words.
process_directory: Traverses a directory, processing .txt files and recursively traversing subdirectories.
compare: Comparison function for sorting, prioritizing word count and lexicographic order.

------------------------------------------------------------------------------------------------------------------------------------------
Data Structures Used

Word: Struct to hold individual words and counts.
words array: Holds the list of unique words found, with a maximum size of 1024 words.

------------------------------------------------------------------------------------------------------------------------------------------
Limitations

Maximum words: 1024
Maximum word length: 256
Buffer size for reading: 4096

------------------------------------------------------------------------------------------------------------------------------------------
Edge Cases

Hyphenated Words Across Buffer Boundaries: Handles hyphenated words by checking that there is a letter on both sides of the hyphen for the
hyphen to be included.

Standalone Hyphens: Hyphens not bookended by letters are not treated as part of words.

Partial Words at Buffer End: Adds partially completed words at buffer end to a leftover section to complete when reading the next chunk.