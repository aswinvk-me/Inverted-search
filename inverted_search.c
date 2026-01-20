#include "main.h"
Status validate_arguments(int argc, char *argv[], Slist **head)
{
    if(argc < 2)
    {
        printf("Error: No files provided\n");
        printf("Usage: ./a.out file1.txt file2.txt ...\n");
        return FAILURE;
    }
    
    // Loop through all command line arguments (files)
    for(int i = 1; i < argc; i++)
    {
        // Check if file extension is .txt
        char *ext = strrchr(argv[i], '.');
        if(ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("Warning: Skipping %s (not a .txt file)\n", argv[i]);
            continue;
        }
        
        // Try to open file to verify it exists
        FILE *fp = fopen(argv[i], "r");
        if(fp == NULL)
        {
            printf("Warning: Cannot open %s\n", argv[i]);
            continue;
        }
        fclose(fp);
        
        // Add filename to linked list
        Slist *new = malloc(sizeof(Slist));
        strcpy(new->filename, argv[i]);
        new->link = NULL;
        
        // Insert at beginning
        if(*head == NULL)
        {
            *head = new;
        }
        else
        {
            new->link = *head;
            *head = new;
        }
    }
    
    return (*head != NULL) ? SUCCESS : FAILURE;
}
void create_HT(hash_t *arr)
{
    // Initialize all 27 hash table slots
    for(int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;  // No words initially
    }
}

int get_index(char ch)
{
    if(isalpha(ch))
    {
        return tolower(ch) - 'a';
    }
    return 26;
}
int is_file_in_database(hash_t *arr, char *filename)
{
    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link == NULL) continue;
        
        Mainnode *mcur = arr[i].link;
        while(mcur)
        {
            Subnode *scur = mcur->sublink;
            while(scur)
            {
                if(strcmp(scur->filename, filename) == 0)
                {
                    return 1; // File found
                }
                scur = scur->link;
            }
            mcur = mcur->mainlink;
        }
    }
    return 0; // File not found
}

void create_database(hash_t *arr, Slist **head)
{
    Slist * temp = *head;
    while(temp)
    {
        if(is_file_in_database(arr, temp->filename))
        {
            printf("Info: File '%s' is already in the database. Skipping.\n", temp->filename);
            temp = temp->link;
            continue;
        }

        //open the file in read mode
        FILE *fp = fopen(temp -> filename, "r");
        if(fp == NULL)
        {
            temp = temp -> link;
            continue;
        }
        
        //loop(e0f)
        char word[1024];
        while(fscanf(fp, "%1023s", word) == 1)
        {
            int index = get_index(word[0]);
 
            //check the hash table index.link is null or not
            if(arr[index].link == NULL)
            {
                //create a main node and sub node
                Mainnode* mnode = malloc(sizeof(Mainnode));
                //update the main node word, fcount
                strcpy(mnode -> word, word);
                mnode -> file_count = 1;
                mnode -> mainlink = NULL;
                
                //UPDATAE the subnode filename, wcount, subnode link
                Subnode * snode = malloc(sizeof(Subnode));
                strcpy(snode -> filename, temp -> filename);
                snode -> word_count = 1;
                snode -> link = NULL;
                
                //update the sub node address with main node sub link part
                mnode -> sublink = snode;
                //update the main node address into the hash table index
                arr[index].link = mnode;
 
            }												 		
            else
            {
                Mainnode * mcur = arr[index].link;
                Mainnode *mprev = NULL;
                int word_found = 0;
 
                //loop(main node)
                while(mcur)
                {
 
                    //check the word is present in the main node list or not
                    if(strcmp(mcur -> word, word) == 0)
                    {
                        word_found = 1;
 
                        //check if file exists in subnodes
                        Subnode *scur = mcur -> sublink;
                        Subnode *sprev = NULL;
                        int file_found = 0;
 
                        while(scur)
                        {
                            if(strcmp(scur -> filename, temp -> filename) == 0)
                            {
                                scur -> word_count++;
                                file_found = 1;
                                break;
                            }
                            sprev = scur;
                            scur = scur -> link;
                        }
                        //if file not found create new subnode
                        if(!file_found)
                        {
                            Subnode *snode = malloc(sizeof(Subnode));
                            strcpy(snode -> filename, temp -> filename);
                            snode -> word_count = 1;
                            snode -> link = NULL;
 
                            //add at begining of subnode list
                            snode -> link = mcur -> sublink;
                            mcur -> sublink = snode;
                            mcur -> file_count++;
                        }
                        break;
                    } 
                    mprev = mcur;
                    mcur = mcur -> mainlink;
                }
                //if word not found, create new main node
                if(!word_found)
                {
                    Mainnode *mnode = malloc(sizeof(Mainnode));
                    strcpy(mnode -> word, word);
                    mnode -> file_count = 1;
                    mnode -> mainlink = NULL;
 
                    Subnode *snode = malloc(sizeof(Mainnode));
                    strcpy(snode -> filename, temp -> filename);
                    snode -> word_count = 1;
                    snode -> link = NULL;
 
                    mnode -> sublink = snode;
 
                    //add at end of main node list
                    if(mprev)
                    {
                        mprev -> mainlink = mnode;
                    }
                }
            }
        }
        fclose(fp);
        temp = temp -> link;
 
    }
    printf("Database creation completed.\n");
}

//search database fuction
void search_database(hash_t *arr)
{
    //read a word
    char word[50];
    printf("Enter word to search: ");
    scanf("%s", word);

    //find the index
    int index = get_index(word[0]);

    // check the index->link is null or not
    if(arr[index].link == NULL)
    {
        //print the message
        printf("Word '%s' not found in database.\n", word);
        return;
    }
    //if not check the user given word is present in the main node list or not in loop(){
    Mainnode *mcur = arr[index].link;
    while(mcur)
    {
        if(strcmp(mcur -> word, word) == 0)
        {
            //print the word and file count
            printf("\nWord '%s' found in %d file(s):\n", word, mcur->file_count);

            //loop (sub node)
            Subnode *scur = mcur -> sublink;

            while(scur)
            {
                //print the file name and word count
                printf(" %s: %d occurences\n", scur -> filename, scur -> word_count);
                scur = scur -> link;
            }
            return;
        }
        mcur = mcur -> mainlink;
    }
    //not present print the not found message
    printf("Word '%s' not found in database.\n", word);
}

//display database function
void display_database(hash_t* arr)
{
    printf("\n======================== DATABASE CONTENTS =======================\n");
    printf("-------------------------------------------------------------------\n");
    
    printf("|%-10s|%-15s|%-10s|%-15s|%-10s|\n", "Index", "Word", "File count", "File name", "Word count");
    
    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link == NULL)
        {
            continue; //skip empty
        }
        
        Mainnode *mcur = arr[i].link;
        //loop through mainnodes
        while(mcur != NULL)
        {
            Subnode *scur = mcur -> sublink;
            
            //loop through subnodes
            while(scur)
            {
                printf("-------------------------------------------------------------------\n");
                printf("|%-10d|%-15s|%-10d|%-15s|%-10d|\n", i, mcur->word, mcur->file_count, scur->filename, scur->word_count);
                scur = scur -> link;
            }

            mcur = mcur -> mainlink;
        }
    }
	
    printf("===================================================================\n");
}

void save_database(hash_t *arr)
{
    char filename[100];
    printf("Enter file name: ");
    scanf("%s", filename);

    // Validate extension
    char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("Error: File must have .txt extension\n");
        return;
    }

    FILE *fp = fopen(filename, "w");
    if(fp == NULL)
    {
        printf("Error: Cannot create backup file\n");
        return;
    }
    
    fprintf(fp, "#Index;Word;File_count;File_name;Word_count\n");
    
    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link == NULL)
        {
            continue;
        }
        
        Mainnode *mcur = arr[i].link;
        
        while(mcur != NULL)
        {
            Subnode *scur = mcur->sublink;
            
            while(scur != NULL)
            {
                fprintf(fp, "#%d;%s;%d;%s;%d\n", i, mcur->word, mcur->file_count, scur->filename, scur->word_count);
                scur = scur->link;
            }
            mcur = mcur->mainlink;
        }
    }
    
    fclose(fp);
    printf("Database saved to %s.\n", filename);
}

int is_db_empty(hash_t *arr)
{
    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL) return 0;
    }
    return 1;
}

void update_database(hash_t *arr)
{
    if(!is_db_empty(arr))
    {
        printf("Error: Database already updated or created. Cannot update again.\n");
        return;
    }

    char filename[100];
    printf("Enter the filename: ");
    scanf("%s", filename);

    // Validate if the file extension is .txt
    char *ext = strrchr(filename, '.');
    if(ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("Error: Invalid file format (must be .txt)\n");
        return;
    }

    FILE *fp = fopen(filename, "r");
    if(fp == NULL)
    {
        printf("Error: File not available\n");
        return;
    }

    char line[1024];
    // Check first line for valid backup file using #
    if(fscanf(fp, "%s", line) != 1 || line[0] != '#')
    {
         printf("Error: Invalid backup file format\n");
         fclose(fp);
         return;
    }
    
    int index, file_count, word_count;
    char word[50], file_name[50];
    
    while(fscanf(fp, " #%d;%[^;];%d;%[^;];%d", &index, word, &file_count, file_name, &word_count) == 5)
    {
         // Insert into hash table
         // Check if node exists at arr[index]
         if(arr[index].link == NULL)
         {
             Mainnode *mnode = malloc(sizeof(Mainnode));
             strcpy(mnode->word, word);
             mnode->file_count = file_count;
             mnode->mainlink = NULL;
             
             Subnode *snode = malloc(sizeof(Subnode));
             strcpy(snode->filename, file_name);
             snode->word_count = word_count;
             snode->link = NULL;
             
             mnode->sublink = snode;
             arr[index].link = mnode;
         }
         else
         {
             Mainnode *mcur = arr[index].link;
             Mainnode *mprev = NULL;
             int word_found = 0;
             
             while(mcur)
             {
                 if(strcmp(mcur->word, word) == 0)
                 {
                     word_found = 1;
                     
                     // Check if this file is already in sublist
                     Subnode *scur = mcur->sublink;
                     Subnode *sprev = NULL;
                     int file_found = 0;
                     while(scur)
                     {
                         if(strcmp(scur->filename, file_name) == 0)
                         {
                             file_found = 1;
                             break;
                         }
                         sprev = scur;
                         scur = scur->link;
                     }
                     
                     if(!file_found)
                     {
                         Subnode *snode = malloc(sizeof(Subnode));
                         strcpy(snode->filename, file_name);
                         snode->word_count = word_count;
                         snode->link = NULL; 
                         
                         // append at end of sublist
                         if(sprev) sprev->link = snode;
                         else mcur->sublink = snode;
                         
                         mcur->file_count++; 
                     }
                     break;
                 }
                 mprev = mcur;
                 mcur = mcur->mainlink;
             }
             
             if(!word_found)
             {
                 Mainnode *mnode = malloc(sizeof(Mainnode));
                 strcpy(mnode->word, word);
                 mnode->file_count = file_count;
                 mnode->mainlink = NULL;
                 
                 Subnode *snode = malloc(sizeof(Subnode));
                 strcpy(snode->filename, file_name);
                 snode->word_count = word_count;
                 snode->link = NULL;
                 
                 mnode->sublink = snode;
                 
                 if(mprev) mprev->mainlink = mnode;
                 else arr[index].link = mnode; 
             }
         }
    }
    
    printf("Database updated successfully\n");
    fclose(fp);
}
