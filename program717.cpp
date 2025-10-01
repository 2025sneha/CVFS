//////////////////////////////////////////////////////////////////////////
//
// Header file inclusion
//
////////////////////////////////////////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
// #include<unistd.h>
#include<string.h>
#include<stdbool.h>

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

//////////////////////////////////////////////////////////////////////////
//
// User defined macro
//
////////////////////////////////////////////////////////////////////////

#define ERR_INVALID_PARAMETER -1
#define ERR_NO_INODES -2
#define ERR_FILE_ALREADY_EXIST -3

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
//  Date          :    11/08/2025 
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

void DisplayHelp()
{
    printf("-----------------------------------------------------------\n");
    printf("-----------command Manual of Marvellous CVFS-----------------");
    printf("-----------------------------------------------------------\n");

    printf("exit : It is used to terminate the shell of marvellous CVFS\n");
    printf("clear : It is used to clear the console of marvellous CVFS\n");

    //Add more options here

    printf("-----------------------------------------------------------\n");
}

//////////////////////////////////////////////////////////////////////
//
//  Function Name :   ManPage
//  Description   :   It is used to display manual page of command        
//  Input         :   It accept the command name
//  output        :   Display the manual details of the command
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    11/08/2025 
//
///////////////////////////////////////////////////////////////////////

void ManPage(
              char *name        // Name of command
            )
{
    if(strcmp(name, "creat") == 0)
    {
        printf(" Description : This command is use to create new regular file on our file system \n");

        printf("Usage : creat File_name permissions \n");
        printf("File_Name : The name of file that you want to create\n");
        printf("Permissions : \n1 : Read \n2 : Write \n3 : Read + Write\n");

    }
    else if(strcmp (name, "exit")== 0  )
    {
        printf(" Description : This command is use to create new regular file on our file system \n");
        printf("Usage : exit\n");

        // Add more options here
    }
    else 
    {
       
        printf("No manual entry for %s\n",name);
    }
}

///////////////////////////////////////////////////////////////////////
//
//  Function Name :   IsFileExists
//  Description   :   It is used to check whether the given file name is exist or not
//  Input         :   It accept the file name 
//  output        :   It return the file value (True : if present False : if not present )
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    11/08/2025 
//
///////////////////////////////////////////////////////////////////////

bool IsFileExists(
                    char *name     // Name of file that we want to check
                )
{
    PINODE temp = head;
    bool bFlag = false;

    while(temp != NULL)
    {
        if((strcmp(name, temp->FileName) == 0) && (temp->FileType == REGULARFILE))
        {
            bFlag = true;
            break;
        }

        temp = temp->next; 
    }
    return bFlag;
}

///////////////////////////////////////////////////////////////////////
//
//  Function Name :   CreateFile
//  Description   :   It is used to create a new regular file      
//  Input         :   It accept the file name and permission
//  output        :   It return the file description
//  Author        :   Sneha Mothabhau Mohane
//  Date          :    11/08/2025 
//
///////////////////////////////////////////////////////////////////////

int CreateFile(
                char *name,       // Name of file
                int permission)    //Permisssion to create file
{

    // Filters

     // if file name is missing
    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }

    // if entered permission is invalid
    if(permission < 1 || permission > 3)
    {
        return ERR_INVALID_PARAMETER;
    }

    // check whether empty inode is there or not

    if(superobj.FreeInodes == 0)
    {
        return ERR_NO_INODES;
    }
    
    // check whether file is already exists or not

    if(IsFileExists(name) == true)
    {
        return ERR_FILE_ALREADY_EXIST;
    }
    
    
}
//////////////////////////////////////////////////////////////////////////
//
// Entry point function of project (main)
//
////////////////////////////////////////////////////////////////////////

int main()
{
    char str[80] = {'\0'};
    int iCount = 0;
    int iRet = 0;
    char Command[5][80];

    StartAuxilaryDataInitialisation();

    cout<<"---------------------------------------------------------------------\n";
    cout<<"--------------------Marvellous CVFS Started Succesfully---------------\n";
    cout<<"---------------------------------------------------------------------\n";

    while(1)
    {
        fflush(stdin);

        printf("\nMarvellous CVFS >");
        fgets(str,sizeof(str),stdin);

        iCount = sscanf(str, "%s %s %s %s",Command[0],Command[1],Command[2],Command[3]);


        if(iCount == 1)
        {
            if(strcmp(Command[0], "exit") == 0)
            {
                printf("Thabk you for using marvellous CVFS\n");
                printf("Deallocating all resources...\n");

                break;
            }
            else if(strcmp(Command[0],"help") == 0)
            {
                DisplayHelp();
            }

            // Marvellous CVFs > clear

            else if(strcmp(Command[0], "clear") == 0)
            {
                system("clear");
            }

        }  // End of if iCount == 1

        else if(iCount == 2)
        {
            // Marvellous CVFs > man creat

            if(strcmp(Command[0], "man") == 0)
            {
                ManPage(Command[1]);
            }

        }  // End of if iCount == 2


        else if(iCount == 3)
        {
            // Marvellous CVFS > creat Ganesh.txt 3

            if(strcmp(Command[0], "creat") == 0)
            {
                iRet = CreateFile(Command[1], atoi(Command[2]));

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parmeter for the function \n");
                    printf("Please check Man page for more details \n");
                }
                else if(iRet == ERR_NO_INODES)
                {
                    printf("Error : Unable to create file as there is no Inodes\n");
                }
                
            }

        }  // End of if iCount == 3

        else if(iCount == 4)
        {

        }  // End of if iCount == 4
        else
        {
            printf("Command not found \n");
            printf("Please refer Help option or use man command \n");

        }  // End of invalid command part

    }   // End of while (custome shell)

    return 0;

}  //End of main





