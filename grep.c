/*********************************************************************
* Author: Liam Boyajian
* Created: October 31st, 2025
* This program implememts simple functionality inspired by the grep command. 
**********************************************************************/
#include "text.h"


/**
 * Custom implementation of strstr() with modifier support.
 * 
 * Depending on the modifier flag, the function can perform:
 *  - Default behavior (modifier = 0): standard strstr() matching.
 *  - Case-insensitive matching (modifier = 1): compares strings ignoring case.
 * 
 * Returns:
 *  - Pointer to the first occurrence of 'argument' in 'line' (subject to modifier rules)
 *  - NULL if not found.
 */
char* strstr_extra(char* line, char* argument, int modifier){
    
    if(modifier){

        /** 
         * before running strstr(), creates case insensitive instances of the line and argument. 
         * index of the pointer will be the same as it should be in the case-sensitive line.
         */

        char tempLine[strlen(line)];

        char tempArgument[strlen(argument)];

        strcpy(tempLine, line);
        strcpy(tempArgument, argument);

        for(int i = 0; tempLine[i] != '\0'; i++){
            tempLine[i] = toupper(tempLine[i]);
        }

        for(int i = 0; tempArgument[i] != '\0'; i++){
            tempArgument[i] = toupper(tempArgument[i]);
        }

        char* lowercasePtr = strstr(tempLine, tempArgument); 

        if(lowercasePtr == NULL)
            return NULL;

        return &line[lowercasePtr - tempLine];
    }else{
        return strstr(line, argument);
    }
}

/**
 * grepLite
 * --------
 * Mimics a simplified version of the UNIX 'grep' command.
 * 
 * Parameters:
 *  - argc, argv: Standard command-line arguments.
 * 
 * Supported flags:
 *  - -i : Case-insensitive search
 *  - -n : Print line numbers for matching lines
 * 
 * Behavior:
 *  - Reads from a given file and searches for all occurrences of a target string.
 *  - Matches are printed in red.
 *  - If -n is active, line numbers are printed in green before each result.
 *  - If no matches are found, prints a message indicating so.
 */
void grepLite(int argc, char *argv[])
{

    FILE *fp = fopen(argv[2], "r");

    int Flag_I = 0;
    int Flag_N = 0;
    int No_Instance_Found = 1;

    if (fp == NULL)
        usage();

    if (argc < 3) 
        usage();

    if(strlen(argv[1]) > 10)
        usage();
    
    
    if(argc > 3){
        for(int i = 3; i < argc; i++){
            if(strstr(argv[i], "-i") != NULL) {
                Flag_I = 1;
            }else if(strstr(argv[i], "-n") != NULL) {
                Flag_N = 1;
            }else{
                usage();
            }
        }
    }
    char buffer[1024];

    char* Target_Instance = NULL;
    char* ptr = NULL; 
    int lineCount = 0;

    while (fgets(buffer, 1024, fp) != NULL){
        ++lineCount;

        //Case 1: line does not contain grep target <argv[1]>. Behavior: print nothing; continue to next line.
        if((Target_Instance = strstr_extra(buffer, argv[1], Flag_I)) == NULL) {
            continue;
        }

        No_Instance_Found = 0; //at least one instance found

        if(Flag_N) {
            printf("\x1b[0;32m%d\x1b[0m\x1b[0;36m:\x1b[0m", lineCount);
        }

        ptr = &buffer[0];

        buffer[strcspn(ptr, "\n")] = '\0';

        while(*ptr != '\0'){
            //Case 3: One occurrence found, but non-target characters still remain. Behavior: print remaining characters without red; move to next line.
            if(Target_Instance == NULL) {
                printf("%s", ptr);
                break;
            }

            //Case 2a: Letter not part of target word. Behavior: print character and continue to next character.
            if(ptr < Target_Instance){
                printf("%c", *ptr);
                ++ptr;
            }
            else{
                //Case 2b: Letter is part of target word. Behavior: print entire target word + Move ptr to following non-target character.
                while(ptr != (Target_Instance + strlen(argv[1])) ){
                    printf("\x1b[0;91m%c\x1b[0m",*ptr);
                    ++ptr;
                }
                Target_Instance = strstr_extra(ptr, argv[1], Flag_I); //find the next occurrence - can make c == NULL : handled by Case 3.
            }

        }
            printf("\n"); //since we deleted all newlines
    }
    
    if(No_Instance_Found) 
        printf("Not one instance of the argument found within the given text.\n");
}