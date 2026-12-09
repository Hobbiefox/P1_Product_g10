//
// Created by pastry on 2026-11-16.
//
#include <stdio.h>
#include <stdlib.h>
#include "nodemap.h"

int main()
{
    FILE *textfile=fopen("Indian Ocean Grid2.txt","r");
    if(textfile==NULL) {
        printf("Error opening file");
        exit(EXIT_FAILURE);
    }
    int cellSize;
    readFile(textfile,&cellSize);


    return 0;
}
