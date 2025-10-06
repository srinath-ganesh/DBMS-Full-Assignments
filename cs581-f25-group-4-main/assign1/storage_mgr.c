#include "storage_mgr.h"  
#include "dberror.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Helper function that returns the size of a file in bytes
long getFileSize(FILE *file) {
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    return size;
}

// Function to Initialize the storage manager (Just prints our Group Number here!)
void initStorageManager (void){
    printf("Hello! Welcome to group 4 Storage Manager System!\n");
}

// Function that creates a new page file with a single empty page
RC createPageFile (char *fileName){
    FILE *fp = fopen(fileName,"wb+");

    if(fp == NULL){
        return RC_FILE_NOT_FOUND;
    }

    SM_PageHandle page = (SM_PageHandle) calloc(PAGE_SIZE,sizeof(char));
    if (page == NULL) {
        fclose(fp);
        return RC_WRITE_FAILED;
    }
    
    if (fwrite(page, sizeof(char), PAGE_SIZE, fp) < PAGE_SIZE) {
        free(page);
        fclose(fp);
        return RC_WRITE_FAILED;
    }

    free(page);

    if(fclose(fp)!=0){
        return RC_FILE_NOT_CLOSED;
    }
    return RC_OK;
}

// Function that opens an existing page file and initializes the file handle
RC openPageFile (char *fileName, SM_FileHandle *fHandle){
    FILE *fp = NULL;
    long fileLength = 0;
    int totalPages = 0;

    if((fp = fopen(fileName,"rb+")) == NULL){
        return RC_FILE_NOT_FOUND;
    }

    if (fseek(fp,0L,SEEK_END) != 0) {
        fclose(fp);
        return RC_READ_NON_EXISTING_PAGE;
    }

    fileLength = ftell(fp);

    rewind(fp);

    totalPages = fileLength / PAGE_SIZE;
    
    fHandle->fileName = fileName;
    fHandle->totalNumPages = totalPages;
    fHandle->curPagePos = 0;
    fHandle->mgmtInfo = fp;

    return RC_OK;

}

// Fuction that closes the open page file and releases it's resources
RC closePageFile (SM_FileHandle *fHandle){

    
    if(fHandle == NULL || fHandle->mgmtInfo == NULL){
        return RC_FILE_HANDLE_NOT_INIT;
    }

    FILE *fp = (FILE *)fHandle->mgmtInfo;
    
    if(fclose(fp) != 0){
        return RC_FILE_NOT_CLOSED;
    }

    fHandle->mgmtInfo = NULL;

    return RC_OK;

}

// Function that deletes the page file specified from the disk
RC destroyPageFile(char *fileName){
    if(remove(fileName)!=0){
        return RC_FILE_NOT_FOUND;
    }
    return RC_OK;
}

// Function that reads a specific page from the file into memory
RC readBlock (int pageNum, SM_FileHandle *fHandle, SM_PageHandle memPage){
    //validate file is present
    if(fHandle == NULL || memPage == NULL || fHandle->mgmtInfo == NULL){
        return RC_FILE_HANDLE_NOT_INIT;
    }

    if(pageNum<0 || pageNum >= fHandle->totalNumPages ){
        return RC_READ_NON_EXISTING_PAGE;
    }
    
    FILE *fp = (FILE *) fHandle->mgmtInfo;

    if(fseek(fp, (long)pageNum * PAGE_SIZE, SEEK_SET) == 0){
        if(fread(memPage, sizeof(char), PAGE_SIZE, fp) < PAGE_SIZE) {
            return RC_READ_NON_EXISTING_PAGE;
        }
    }
    else{
        return RC_READ_NON_EXISTING_PAGE;
    }

    fHandle->curPagePos = pageNum;
    return RC_OK;
}

// Function that returns the current page position (cursor) in the file
int getBlockPos (SM_FileHandle *fHandle){
    if (fHandle == NULL) {
        return -1;
    }
    return fHandle->curPagePos;
}

// Function that reads the first page of the file 
RC readFirstBlock (SM_FileHandle *fHandle, SM_PageHandle memPage){

    return readBlock(0,fHandle,memPage);
}

// Function that reads the page that is immediately before the current page position
RC readPreviousBlock (SM_FileHandle *fHandle, SM_PageHandle memPage){
    return readBlock(fHandle->curPagePos-1,fHandle,memPage);
}

// Function that reads the page at the current page position
RC readCurrentBlock (SM_FileHandle *fHandle, SM_PageHandle memPage){
    return readBlock(fHandle->curPagePos,fHandle,memPage);
}

// Function that reads the page that is immediately after the current page position
RC readNextBlock (SM_FileHandle *fHandle, SM_PageHandle memPage){
    return readBlock(fHandle->curPagePos+1,fHandle,memPage);
}

// Function that reads the last page of the file
RC readLastBlock (SM_FileHandle *fHandle, SM_PageHandle memPage){
    return readBlock(fHandle->totalNumPages-1,fHandle,memPage);
}

// Function that writes a block of memory to a specific page in the file
RC writeBlock(int pageNum, SM_FileHandle *fHandle, SM_PageHandle memPage) {
    if (fHandle == NULL || fHandle->mgmtInfo == NULL) {
        return RC_FILE_HANDLE_NOT_INIT;
    }
    
    if (pageNum < 0 || pageNum >= fHandle->totalNumPages) {
        return RC_WRITE_FAILED;
    }

    FILE *file = (FILE *)fHandle->mgmtInfo;

    if (fseek(file, pageNum * PAGE_SIZE, SEEK_SET) != 0) {
        return RC_WRITE_FAILED;
    }

    if (fwrite(memPage, sizeof(char), PAGE_SIZE, file) < PAGE_SIZE) {
        return RC_WRITE_FAILED;
    }

    fHandle->curPagePos = pageNum;

    return RC_OK;
}

// Function that writes a memory block to the page at the current page position
RC writeCurrentBlock(SM_FileHandle *fHandle, SM_PageHandle memPage) {
    return writeBlock(fHandle->curPagePos, fHandle, memPage);
}

// Function that adds a new empty page to the end of the file
RC appendEmptyBlock(SM_FileHandle *fHandle) {
    if (fHandle == NULL || fHandle->mgmtInfo == NULL) {
        return RC_FILE_HANDLE_NOT_INIT;
    }

    SM_PageHandle emptyPage = (SM_PageHandle) calloc(PAGE_SIZE, sizeof(char));
    if (emptyPage == NULL) {
        return RC_WRITE_FAILED;
    }
    
    FILE *file = (FILE *)fHandle->mgmtInfo;

    if (fseek(file, 0, SEEK_END) != 0) {
        free(emptyPage);
        return RC_WRITE_FAILED;
    }

    if (fwrite(emptyPage, sizeof(char), PAGE_SIZE, file) < PAGE_SIZE) {
        free(emptyPage);
        return RC_WRITE_FAILED;
    }

    free(emptyPage);
    fHandle->totalNumPages += 1;
    return RC_OK;
}

// Function that ensures the file has at least the specified number of pages
RC ensureCapacity(int numberOfPages, SM_FileHandle *fHandle) {
    if (fHandle == NULL || fHandle->mgmtInfo == NULL) {
        return RC_FILE_HANDLE_NOT_INIT;
    }

    while (fHandle->totalNumPages < numberOfPages) {
        RC result = appendEmptyBlock(fHandle);
        if (result != RC_OK) {
            return result;
        }
    }

    return RC_OK;
}