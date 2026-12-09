#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#include"header.h"

int isHashed = 0;
int isBacked = 0;


int main(int argc, char* argv[]){
    if(argc < 2){
        printf("Usage: %s <filename> <...>\n", argv[0]);
        return 1;
    }
    fileList_t* fileListHead = NULL;
    mainNode_t* hashTable[27] = {NULL};
    Status status;

    hashOperations(argv, hashTable, fileListHead);

    return 0;
}
/*Status preprocessFiles(char* argv[],fileList_t** fileListHead, int flag){
    File file;

    while(*argv != NULL){
        file.name = *argv;
        Status status;
        if((status = checkFileExtensionAsTxt(file.name)) != SUCCESS){
            printf("Invalid file extension for file: %s\n", file.name);
            continue;
        }
        else
            printf("File: %s has a valid extension.\n", file.name);

        if((status = openFile(&file)) != SUCCESS){
            printf("Error opening file: %s\n", file.name);
            continue;
        }
        else
            printf("File: %s opened successfully.\n", file.name);

        if((status = checkFileEmpty(&file)) != SUCCESS){
            printf("File: %s is empty.\n", file.name);
        }
        else
            printf("File: %s is not empty.\n", file.name);

        char ch;
        ch=fgetc(file.file);
        if(ch=='#'){
            fseek(file.file, 0, SEEK_END);
            ch=fgetc(file.file);
            if(ch=='#'){
                if(flag==0){
                    printf("Backup file detected. Please use the update option to update the hash table.\n");
                    fclose(file.file);
                    break;
                }

            }
        }
        if((status = closeFile(&file)) != SUCCESS)
            printf("Error closing file: %s\n", file.name);
        else
            printf("File: %s closed successfully.\n", file.name);

        if((status = addFileToList(fileListHead, file.name)) != SUCCESS){
            printf("Error adding file: %s to the list.\n", file.name);
        }
        
        argv++;
    }
    printf("File preprocessing completed successfully.\n\n");

    return SUCCESS;
}

Status hashOperations(char* argv[],mainNode_t** hashTable, fileList_t* fileListHead){
    Status status;
    while(1){
        printf("\nEnter operation\n");
        printf("1. Create Hash table\n2. Display Hash\n3.Search key\n4. Update Hash table\n5.Save Hash table to file\n6.Exit\nChoice: ");
        int choice;
        scanf("%d", &choice);
        printf("\n");

        switch(choice){
            case 1:
                if(isHashed){
                    printf("Hash table has already been created.\n\n");
                    break;
                }
                    if((status = preprocessFiles(&argv[1], &fileListHead,0)) != SUCCESS){
                        printf("Error preprocessing files.\n");
                        return 1;
                    }
                printf("Files preprocessed successfully.\n");
                printList(fileListHead);
                createHashTable(hashTable, fileListHead);
                break;
            case 2:
                displayHashTable(hashTable, fileListHead);
                break;
            case 3:
                    char searchKey[wordSize];
                    printf("Enter the key to search: ");
                    scanf("%s", searchKey);
                    searchHashTable(hashTable, searchKey);
                break;
            case 4:
                    preprocessFiles(&argv[1], &fileListHead,1);
                    updateHashTable(hashTable, &fileListHead);
                break;
            case 5:
                    if(!isHashed){
                        printf("Hash table has not been created yet. Please create it first.\n");
                        break;
                    }
                    if(isBacked){
                        printf("Hash table has already been saved to a file. Do you want to save it again? (y/n): ");
                        char res;
                        scanf(" %c", &res);
                        if(res == 'n' || res == 'N'){
                            break;
                        }
                    }
                    char outputFile[fileNameSize];
                    printf("Enter the output file name: ");
                    scanf("%s", outputFile);
                    saveHashTableToFile(hashTable, outputFile);
                break;
            case 6:
                return SUCCESS;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

}*/