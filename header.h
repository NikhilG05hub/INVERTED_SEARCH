
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define wordSize 32
#define fileNameSize 32

// 1. Enum declaration
typedef enum status
{
    SUCCESS,
    FAILURE,
    INVALID_EXTENSION,
    FILE_NOT_FOUND,
    FILE_EMPTY,
    WORD_NOT_FOUND,
    DUPLICATE_WORD,
    MEMORY_ALLOCATION_FAILED,
    FILE_OPEN_ERROR
} Status;

// 2. File linked list
typedef struct fileList
{
    char fileName[fileNameSize];
    struct fileList* next;
} fileList_t;

// 3. Subnode
typedef struct sub
{
    int word_count;
    char fname[fileNameSize];
    struct sub* link;
} subNode_t;

// 4. Main node
typedef struct mainNode
{
    int file_count;
    char word[wordSize];
    struct mainNode* link;
    subNode_t* sublist;
} mainNode_t;

// 5. File structure
typedef struct file
{
    char* name;
    FILE* file;
} File;

// 6. Function declarations
Status addFileToList(fileList_t** head, const char* fileName);

Status addFileToFirstofList(fileList_t** head, const char* fileName);

Status deleteFirstFileFromList(fileList_t** head, const char* fileName);

void printList(fileList_t* head);

Status checkFileExtensionAsTxt(const char* fileName);

Status openFile(File* file);

Status checkFileEmpty(File* file);

Status closeFile(File* file);

Status preprocessFiles(char* argv[], fileList_t** fileListHead, int flag);

Status hashOperations(char* argv[], mainNode_t** hashTable, fileList_t* fileListHead);

int hashFunction(char word);

Status createHashTable(mainNode_t** hashTable, fileList_t* fileListHead);

Status displayHashTable(mainNode_t** hashTable, fileList_t* fileListHead);

Status searchHashTable(mainNode_t** hashTable, const char* word);

Status updateHashTable(mainNode_t** hashTable, fileList_t** fileListHead);

Status saveHashTableToFile(mainNode_t** hashTable, const char* outputFileName);

#endif
