//////////////////////////////////////////////////////////////////////////
//
// Header file inclusion
//
////////////////////////////////////////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
// #include<unistd.h>
#include<string.h>

#include<iostream>
using namespace std;

//////////////////////////////////////////////////////////////////////////
//
// User defined macro
//
////////////////////////////////////////////////////////////////////////

#define MAXFILESIZE 100

#define MAXINODE 5

#define READ 1
#define WRITE 2
#define EXECUTE 4

#define REGULARFILE 1
#define SPECIALFILE 2

#define START 0
#define CURRENT 1
#define END 2

////////////////////////////////////////////////////////////////////////
//
//  Strcture Name :     BootBlock
//  Description   :     Holds information to boot the operating system 
//
////////////////////////////////////////////////////////////////////////


struct BootBlock
{
    char Information[100];
};

////////////////////////////////////////////////////////////////////////
//
//  Strcture Name :     SuperBlock
//  Description   :     Holds information to boot the file system 
//
////////////////////////////////////////////////////////////////////////

struct SuperBlock
{
    int TotalInoodes;
    int FreeInodes;

};

////////////////////////////////////////////////////////////////////////
//
//  Strcture Name :     Inode
//  Description   :     Holds information to boot the file system 
//
////////////////////////////////////////////////////////////////////////

typedef struct Inode
{
    char FileName[50];
    int InodeNumber;
    int FileSize;
    int ActualFileSize;
    int FileType;
    int ReferenceCount;
    int LinkCount;
    int Permission;
    char *Buffer;
    struct Inode *next;

}INODE, *PINODE, **PPINODE;



////////////////////////////////////////////////////////////////////////
//
//  Strcture Name :     FileTable
//  Description   :     Holds information about the opened file
//
////////////////////////////////////////////////////////////////////////

typedef struct FileTable
{
    int ReadOffset;
    int WriteOffset;
    int Count;
    int Mode;
    PINODE ptrinode;

}FILETABLE, *PFILETABLE;

////////////////////////////////////////////////////////////////////////
//
//  Strcture Name :     UAREA
//  Description   :     Holds information about the process
//
////////////////////////////////////////////////////////////////////////

struct UAREA
{
    char ProcessName[50];
    PFILETABLE UFDT[MAXINODE];
};

////////////////////////////////////////////////////////////////////////
//
//  Global variable or objects used in project 
//
////////////////////////////////////////////////////////////////////////

BootBlock bootobj;
SuperBlock superobj;
PINODE head = NULL;
UAREA uareaobj;


////////////////////////////////////////////////////////////////////////
//
//  Function Name :   InitialisedUAREA
//  Description   :   It is used to initialise the contents UAREA
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    10/08/2025 
//
////////////////////////////////////////////////////////////////////////

void InitialisedUAREA()
{
    strcpy(uareaobj.ProcessName,"Myexe");

    int i = 0;

    while(i < MAXINODE)
    {
        uareaobj.UFDT[i] = NULL;
        i++;
    }

    cout<<"Marvellous CVFS : UAREA initialised successfully \n";
}

////////////////////////////////////////////////////////////////////////
//
//  Function Name :   InitialiseSuperblock
//  Description   :   It is used to initialise the contents of super block
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    10/08/2025 
//
////////////////////////////////////////////////////////////////////////

void InitialiseSuperblock()
{
    superobj.TotalInoodes = MAXINODE;
    superobj.FreeInodes = MAXINODE;  
    
    cout<<"Marvellous CVFS : superblock initialised successfully \n";
}

////////////////////////////////////////////////////////////////////////
//
//  Function Name :   CreateDILB
//  Description   :   It is used to create Linked List of Inodes
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    10/08/2025 
//
////////////////////////////////////////////////////////////////////////

void CreateDILB()
{
    int i = 1;
    PINODE newn = NULL;
    PINODE temp = head;

    while(i <= MAXINODE)
    {
        newn = new INODE;
        newn->InodeNumber = i;
        newn-> FileSize = 0;
        newn->ActualFileSize = 0;
        newn->LinkCount = 0;
        newn->Permission = 0;
        newn->Buffer = NULL;
        newn->next = NULL;

        if(temp == NULL)
        {
           head = newn;
           temp = head;
        }
        else
        {
            temp->next = newn;
            temp = temp->next;
        }

        i++;
    }

    cout<<"Marvellous CVFS : DILB created successfully \n";
}

////////////////////////////////////////////////////////////////////////
//
//  Function Name :   StartAuxilaryDataInitialisation
//  Description   :   It is used to initialise the auxilary data
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    10/08/2025 
//
////////////////////////////////////////////////////////////////////////

void StartAuxilaryDataInitialisation() 
{
    
    strcpy(bootobj.Information ,"Boot process of operating system done ");

    cout<<bootobj.Information<<"\n";

    InitialiseSuperblock();

    CreateDILB();

    InitialisedUAREA();

    cout<<"Marvellous CVFS : Auxilary data initialised successfully \n";
};


//////////////////////////////////////////////////////////////////////////
//
// Entry point function of project (main)
//
////////////////////////////////////////////////////////////////////////

int main()
{
    char str[80] = {'\0'};
    int iCount = 0;
    char Command[4][80];

    StartAuxilaryDataInitialisation();

    cout<<"---------------------------------------------------------------------\n";
    cout<<"--------------------Marvellous CVFS Started Succesfully---------------\n";
    cout<<"---------------------------------------------------------------------\n";

    while(1)
    {
        printf("\nMarvellous CVFS >");
        fgets(str,sizeof(str),stdin);

        iCount = sscanf(str, "%s %s %s %s");

    }   // End of while (custome shell)

    return 0;

}  //End of main





