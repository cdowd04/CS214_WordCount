#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_WORD_LENGTH 256
#define MAX_WORDS 1024
#define BUFFER_LENGTH 4096

// Holds word and count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS] = {0};
int totalWords = 0;

// Sort by counts/lexicographically
int compare(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;

    if (wordB->count != wordA->count) {
        return wordB->count - wordA->count; // Sort by counts
    }
    return strcmp(wordA->word, wordB->word); // Sort lexicographically
}

void add_word(const char *word)
{
    // Check if the word already exists in the array
    int found = 0;
    for (int x = 0; x < totalWords; x++) {
        if (strcmp(words[x].word, word) == 0) {
            words[x].count++;
            found = 1;
            break;
        }
    }

    // Add word to the array if not found
    if (!found && totalWords < MAX_WORDS) {
        strncpy(words[totalWords].word, word, MAX_WORD_LENGTH - 1);
        words[totalWords].word[MAX_WORD_LENGTH - 1] = '\0';
        words[totalWords].count = 1;
        totalWords++;
    }
}

void parse_words(const char *text, char * leftover) {
    int i = 0;
    int useLeftover = 1;
    //Run until null terminator
    while (text[i] != '\0') {
        //if non-empty leftover encounters '-' as next char add to leftover
        if(leftover[0] != '\0' && leftover[strlen(leftover)-1] != '-' && strlen(leftover) < MAX_WORD_LENGTH-1 && text[i] == '-') 
        {
            leftover[strlen(leftover)] ='-';
            leftover[strlen(leftover)] = '\0';
            i++;
        }

        // Skip non-letter characters
        while (text[i] != '\0' && !isalpha(text[i]) && text[i] != '\'' ) {
            useLeftover = 0;
            i++;
        }
        //if leftover ends with '-' but unused, remove hyphen and add leftover to words array
        if(leftover[0] != '\0' && !useLeftover)
        {
            if(leftover[strlen(leftover)-1]=='-') leftover[strlen(leftover)-1] = '\0'; 
            add_word(leftover);
            leftover[0]= '\0';
        }

        // Start of a word
        if (text[i] != '\0') {
            char word[MAX_WORD_LENGTH] = {0}; 
            int j = 0;

            if(leftover[0] != '\0' && useLeftover)
            {
                strncpy(word, leftover, MAX_WORD_LENGTH-1);
                j = strlen(word);
                leftover[0]= '\0';
            }

            // Read the word
            while (text[i] != '\0' && (isalpha(text[i]) || text[i] == '\'' ||
                  (text[i] == '-' && j > 0 && isalpha(word[j - 1]) && isalpha(text[i + 1])))) {

                // Add character to the word
                if (j < MAX_WORD_LENGTH - 1) { 
                    word[j++] = text[i];
                }
                i++;
            }
            word[j] = '\0';

            // Check validity of the word
            if (j > 0) {
                if(text[i]=='\0' || text[i]=='-' && text[i+1]=='\0') //if last word in buffer add to leftover
                {
                    if(j>1 && j<MAX_WORD_LENGTH && text[i-1] == '-' && word[j-1] !='-')
                    {
                        word[j++] ='-';
                        word[j] = '\0';
                    }
                    strncpy(leftover, word, MAX_WORD_LENGTH-1);
                }
                else add_word(word);// else add to words array
            }
        }
    }
}

void sort_print()
{
    // Sort the words array
    qsort(words, totalWords, sizeof(Word), compare);

    // Print the results
    for (int i = 0; i < totalWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

void process_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return;
    }

    char buffer[BUFFER_LENGTH+1];
    size_t bytes =0;
    char leftover[MAX_WORD_LENGTH] = {0};
    while ((bytes = read(fd, buffer, sizeof(buffer) - 1)) > 0)
    {
        buffer[bytes] = '\0';
        parse_words(buffer, leftover);
    }
    if (leftover[0] != '\0') {
        if(leftover[strlen(leftover)-1]=='-') leftover[strlen(leftover)-1] = '\0'; 
        add_word(leftover);
        leftover[0] = '\0'; // Clear after adding
    }
    close(fd);
}

void process_directory(const char *dirname) {
    int pathlen = strlen(dirname);
    char *fpath;

    DIR* dir = opendir(dirname);
    if (dir == NULL) {
        perror("Error opening directory");
        return;
    }

    struct dirent* entry;
    while((entry = readdir(dir))!= NULL)
    {
        if (entry->d_name[0] == '.') continue;
        
        int namelen = strlen(entry->d_name);
        fpath = (char *) malloc(pathlen + 1 + namelen + 1);
        
        memcpy(fpath, dirname, pathlen);
        fpath[pathlen] = '/';
        memcpy(fpath + pathlen + 1, entry->d_name, namelen + 1);
        
        struct stat stats;
        if (stat(fpath, &stats) == -1) {
            perror("Error getting file stats");
            continue;
        }

        if (S_ISDIR(stats.st_mode)) {
            process_directory(fpath);
        } else if (S_ISREG(stats.st_mode) && strstr(entry->d_name, ".txt")) {
            process_file(fpath);
        }
        free(fpath);
    }
    closedir(dir);
}

// Practice, will replace text with the text acquired from directory traversal
int main(int argc, char *argv[]) {
    if(argc <2)
    {
        fprintf(stderr, "Usage: %s <file_or_directory> [<file_or_directory>...]\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    for(int i=1; i<argc;i++)
    {
        
        struct stat stats;
        if (stat(argv[i], &stats) == -1) {
            perror("Error getting file stats");
            continue;
        }

        if (S_ISDIR(stats.st_mode)) {
            process_directory(argv[i]);
        } else if (S_ISREG(stats.st_mode)) {
            process_file(argv[i]);
        }
    }
    sort_print();
    return 0;
}