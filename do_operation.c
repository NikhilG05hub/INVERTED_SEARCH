#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "header.h"

extern int isHashed;
extern int isBacked;

int hashFunction(char ch){
    if(ch >= 'a' && ch <= 'z')
        return ch - 'a';
    else if(ch >= 'A' && ch <= 'Z')
        return ch - 'A';
    else
        return 26;
}

Status createHashTable(mainNode_t** hashTable, fileList_t* fileListHead){
    printf("Creating hash table...\n");
    while(fileListHead != NULL){
        File file = {fileListHead->fileName, NULL};
        file.file = fopen(file.name, "r");
        printf("Processing file: %s\n", file.name);
        if(file.file == NULL){
            return FILE_NOT_FOUND;
        }

        char word[wordSize];
        while(fscanf(file.file, "%s", word) != EOF){
            printf("Processing word: %s\n", word);
            int index = hashFunction(word[0]);

            if(hashTable[index] == NULL){
                mainNode_t* newNode = (mainNode_t*)malloc(sizeof(mainNode_t));
                if(newNode == NULL){
                    fclose(file.file);
                    return MEMORY_ALLOCATION_FAILED;
                }

                strcpy(newNode->word, word);
                newNode->file_count = 1;
                newNode->link = NULL;
                newNode->sublist = NULL;

                subNode_t* subNode =(subNode_t*)malloc(sizeof(subNode_t));
                if(subNode == NULL){
                    free(newNode);
                    fclose(file.file);
                    return MEMORY_ALLOCATION_FAILED;
                }

                strcpy(subNode->fname, fileListHead->fileName);
                subNode->word_count = 1;
                subNode->link = NULL;

                newNode->sublist = subNode;
                hashTable[index] = newNode;
            }
            else{
                mainNode_t* current = hashTable[index];
                mainNode_t* prev = NULL;
                while(current != NULL && strcmp(current->word, word) != 0) {
                    prev = current;
                    current = current->link;
                }

                if(current == NULL){

                    mainNode_t* newNode = (mainNode_t*)malloc(sizeof(mainNode_t));
                    if(newNode == NULL){
                        fclose(file.file);
                        return MEMORY_ALLOCATION_FAILED;
                    }

                    strcpy(newNode->word, word);
                    newNode->file_count = 1;
                    newNode->link = NULL;
                    newNode->sublist = NULL;

                    subNode_t* subNode =(subNode_t*)malloc(sizeof(subNode_t));
                    if(subNode == NULL){
                        free(newNode);
                        fclose(file.file);
                        return MEMORY_ALLOCATION_FAILED;
                    }

                    strcpy(subNode->fname, fileListHead->fileName);
                    subNode->word_count = 1;
                    subNode->link = NULL;

                    newNode->sublist = subNode;
                    prev->link = newNode;
                }
                else{
                    subNode_t* subCurrent = current->sublist;
                    subNode_t* subPrev = NULL;
                    while(subCurrent != NULL && strcmp(subCurrent->fname, fileListHead->fileName) != 0){
                        subPrev = subCurrent;
                        subCurrent = subCurrent->link;
                    }

                    if(subCurrent == NULL){
                        subNode_t* subNode = (subNode_t*)malloc(sizeof(subNode_t));
                        if(subNode == NULL){
                            fclose(file.file);
                            return MEMORY_ALLOCATION_FAILED;
                        }

                        strcpy(subNode->fname, fileListHead->fileName);
                        subNode->word_count = 1;
                        current->file_count++;
                        subNode->link = NULL;

                        if(subPrev != NULL){
                            subPrev->link = subNode;
                        }
                        else{
                            current->sublist = subNode;
                        }
                    }else{
                        subCurrent->word_count++;
                    }
                }
                printf("Word: %s processed successfully.\n", word);
            }

            
    }
    fileListHead = fileListHead->next;
    }
    isHashed = 1;
    return SUCCESS;
}


Status displayHashTable(mainNode_t** hashTable, fileList_t* fileListHead){
    printf("Displaying hash table...\n");
    printf("Word\t\tFile Count\t");
    fileList_t* temp = fileListHead;
    while(temp != NULL){
        printf("%s\t\t", temp->fileName);
        temp = temp->next;
    }
    printf("\n");
    for(int i = 0; i < 27; i++){
        mainNode_t* current = hashTable[i];
        if(current != NULL){
            while(current != NULL){
                printf("%s\t\t%d\t\t", current->word, current->file_count);
                subNode_t* subCurrent = current->sublist;
                temp = fileListHead;
                while(temp != NULL){
                    if(subCurrent != NULL && strcmp(subCurrent->fname, temp->fileName) == 0){
                        printf("%d\t\t", subCurrent->word_count);
                    } else {
                        printf("0\t\t");
                    }
                    // printf("\tFile '%s' has %d times.\n", subCurrent->fname, subCurrent->word_count);
                    if(subCurrent->link != NULL)
                        subCurrent = subCurrent->link;
                    temp = temp->next;
                }
                printf("\n");
                current = current->link;
            }
        }
    }
    printf("\nHash table displayed successfully.\n\n");
    return SUCCESS;
}

Status searchHashTable(mainNode_t** hashTable, const char* word){
    int index = hashFunction(word[0]);
    mainNode_t* current = hashTable[index];
    while(current != NULL){
        if(strcmp(current->word, word) == 0){
            printf("The Word '%s' is present in %d files.\n", current->word, current->file_count);
            subNode_t* subCurrent = current->sublist;
            while(subCurrent != NULL){
                printf("\tFile '%s' has %d times.\n", subCurrent->fname, subCurrent->word_count);
                subCurrent = subCurrent->link;
            }
            return SUCCESS;
        }
        current = current->link;
    }
    printf("The Word '%s' is not found in the hash table.\n\n", word);
    return WORD_NOT_FOUND;
}

Status updateHashTable(mainNode_t** hashTable, fileList_t** fileListHead){
    if(isHashed){
        printf("Hash table has already been created.\n\n");
        return SUCCESS;
    }
    int index,filecount,wordcount;
    char word[wordSize],fileName[fileNameSize];

    FILE *file = fopen((*fileListHead)->fileName, "r");
    if(file == NULL){
        return FILE_NOT_FOUND;
    }
    // Remove the backup file from the list after processing it
    fileList_t *nextFile = (*fileListHead)->next;
    deleteFirstFileFromList(fileListHead, (*fileListHead)->fileName);

    while(fscanf(file, "#%d;%[^;];%d;", &index, word, &filecount) != EOF){
        if(hashTable[index] == NULL){
            mainNode_t* newNode = (mainNode_t*)malloc(sizeof(mainNode_t));
            if(newNode == NULL){
                fclose(file);
                return MEMORY_ALLOCATION_FAILED;
            }

            strcpy(newNode->word, word);
            newNode->file_count = filecount;
            newNode->link = NULL;
            newNode->sublist = NULL;

            subNode_t* subCurrent = NULL;
            for(int i = 0; i < filecount; i++){
                fscanf(file, "%[^;];%d;", fileName, &wordcount);
                printf("Processing file: %s for word: %s\n", fileName, word);
                subNode_t* subNode = (subNode_t*)malloc(sizeof(subNode_t));
                if(subNode == NULL){
                    fclose(file);
                    return MEMORY_ALLOCATION_FAILED;
                }
                strcpy(subNode->fname, fileName);
                subNode->word_count = wordcount;
                subNode->link = NULL;

                if(subCurrent == NULL){
                    newNode->sublist = subNode;
                }
                else{
                    subCurrent->link = subNode;
                }
                subCurrent = subNode;
                printf("Adding file: %s to the list.\n", fileName);
                addFileToFirstofList(fileListHead, fileName);
            }
            char ch = fgetc(file);
            printf("Consume the '#' character: %c\n", ch);
            fgetc(file); // Consume the newline character
            newNode->sublist = subCurrent;
            hashTable[index] = newNode;
        }
        else{
            mainNode_t* current = hashTable[index];
            while(current != NULL && strcmp(current->word, word) != 0) {
                current = current->link;
            }

            if(current == NULL){
                mainNode_t* newNode = (mainNode_t*)malloc(sizeof(mainNode_t));
                if(newNode == NULL){
                    fclose(file);
                    return MEMORY_ALLOCATION_FAILED;
                }

                strcpy(newNode->word, word);
                newNode->file_count = filecount;
                newNode->link = NULL;
                newNode->sublist = NULL;

                subNode_t* subCurrent = NULL;
                for(int i = 0; i < filecount; i++){
                    fscanf(file, "%[^;];%d;", fileName, &wordcount);
                    subNode_t* subNode = (subNode_t*)malloc(sizeof(subNode_t));
                    if(subNode == NULL){
                        fclose(file);
                        return MEMORY_ALLOCATION_FAILED;
                    }
                    strcpy(subNode->fname, fileName);
                    subNode->word_count = wordcount;
                    subNode->link = NULL;

                    if(subCurrent == NULL){
                        newNode->sublist = subNode;
                    }
                    else{
                        subCurrent->link = subNode;
                    }
                    subCurrent = subNode;
                    addFileToFirstofList(fileListHead, fileName);
                }
                fgetc(file); // Consume the '#' character
                fgetc(file); // Consume the newline character
                newNode->sublist = subCurrent;
                mainNode_t* temp = hashTable[index];
                while(temp->link != NULL){
                    temp = temp->link;
                }
                temp->link = newNode;
            }
            else{
                subNode_t* subCurrent = current->sublist;
                while(subCurrent != NULL && strcmp(subCurrent->fname, (*fileListHead)->fileName) != 0){
                    subCurrent = subCurrent->link;
                }

                if(subCurrent == NULL){
                    subNode_t* subNode = (subNode_t*)malloc(sizeof(subNode_t));
                    if(subNode == NULL){
                        fclose(file);
                        return MEMORY_ALLOCATION_FAILED;
                    }
                    strcpy(subNode->fname, (*fileListHead)->fileName);
                    subNode->word_count = wordcount;
                    subNode->link = NULL;

                    subNode_t* tempSub = current->sublist;
                    while(tempSub->link != NULL){
                        tempSub = tempSub->link;
                    }
                    tempSub->link = subNode;
                    current->file_count++;

                    addFileToFirstofList(fileListHead, (*fileListHead)->fileName);
                }
                else{
                    subCurrent->word_count += wordcount;
                }
            }
        }

    }
    createHashTable(hashTable, nextFile);
    return SUCCESS;
}


Status saveHashTableToFile(mainNode_t** hashTable, const char* outputFileName){
    FILE* file = fopen(outputFileName, "w");
    if(file == NULL){
        return FILE_NOT_FOUND;
    }

    for(int i = 0; i < 27; i++){
        mainNode_t* current = hashTable[i];
        if(current != NULL){
            while(current != NULL){
                fprintf(file, "#%d;%s;%d;", i,current->word, current->file_count);
                subNode_t* subCurrent = current->sublist;
                while(subCurrent != NULL){
                    fprintf(file, "%s;%d;", subCurrent->fname, subCurrent->word_count);
                    subCurrent = subCurrent->link;
                }
                fprintf(file, "#\n");
                current = current->link;
            }
        }
    }
    printf("Hash table saved to file: %s\n\n", outputFileName);
    fclose(file);
    isBacked = 1;
    return SUCCESS;
}
Status addFileToList(fileList_t** head, const char* fileName){
    fileList_t* current = *head;
    if(current == NULL){
            fileList_t* newNode = (fileList_t*)malloc(sizeof(fileList_t));
            if(newNode == NULL)
                return MEMORY_ALLOCATION_FAILED;

            strncpy(newNode->fileName, fileName, fileNameSize);
            newNode->next = NULL;

            *head = newNode;
            return SUCCESS;
    }
    
    while(current->next != NULL && strcmp(current->fileName, fileName) != 0){
            current = current->next;
    }
    fileList_t* newNode = (fileList_t*)malloc(sizeof(fileList_t));
    if(newNode == NULL)
        return MEMORY_ALLOCATION_FAILED;

    strcpy(newNode->fileName, fileName);
    newNode->next = NULL;
    current->next = newNode;
    
    return SUCCESS;
}

Status addFileToFirstofList(fileList_t** head, const char* fileName){
    fileList_t* current = *head;
    while(current != NULL && strcmp(current->fileName, fileName) != 0){
            current = current->next;
    }
    if(current != NULL){
        return DUPLICATE_WORD;
    }

    fileList_t* newNode = (fileList_t*)malloc(sizeof(fileList_t));
    if(newNode == NULL)
        return MEMORY_ALLOCATION_FAILED;

    strcpy(newNode->fileName, fileName);
    newNode->next = *head;
    *head = newNode;

    return SUCCESS;
}

Status deleteFirstFileFromList(fileList_t** head, const char* fileName){
    if(*head == NULL){
        return FILE_NOT_FOUND;
    }

    fileList_t* temp = *head;
    *head = (*head)->next;
    free(temp);

    return SUCCESS;
}

void printList(fileList_t* head){
    fileList_t* current = head;
    while(current != NULL){
        printf("File: %s\n", current->fileName);
        current = current->next;
    }
}
Status checkFileExtensionAsTxt(const char* fileName){
    const char* extension = strrchr(fileName, '.');
    if(extension == NULL)
        return INVALID_EXTENSION;

    if (strcmp(extension, ".txt") != 0)
        return INVALID_EXTENSION;

    return SUCCESS;
}

Status openFile(File* file){
    FILE* f = fopen(file->name, "r");

    if (f == NULL)
        return FILE_NOT_FOUND;
    file->file = f;
    return SUCCESS;
}

Status checkFileEmpty(File* file){
    if(feof(file->file))
        return FILE_EMPTY;
    return SUCCESS;
}

Status closeFile(File* file){
    if(file == NULL || file->file == NULL)
        return FILE_NOT_FOUND;

    fclose(file->file);
    return SUCCESS;
}