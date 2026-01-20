
#ifndef MAIN_H
#define MAIN_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef  struct mainnode
{
   char word[50];
   int file_count;
   struct subnode *sublink;
   struct mainnode *mainlink;
}Mainnode;

typedef  struct subnode
{
   char filename[50];
   int word_count;
   struct subnode *link;
}Subnode;

typedef  struct node
{
   char filename[50];
   struct node *link;
}Slist;

typedef struct hash
{
    int index;
    struct mainnode *link;
}hash_t;

typedef enum
{
   SUCCESS=1,
   FAILURE=0,
}Status;

Status validate_arguments(int argc ,char *argv[],Slist **head);
void create_database(hash_t *arr,Slist **head);
void create_HT(hash_t *arr);
void display_database(hash_t *arr);
void search_database(hash_t *arr);
void save_database(hash_t *arr);
void update_database(hash_t *arr);

#endif