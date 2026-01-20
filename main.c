/*
 * Name: Aswin chandra M A
 * Date: 23/12/2025
 * Description:inverted search 
 */

#include "main.h"

int main(int argc, char *argv[])
{
    Slist *head = NULL;
    hash_t arr[27];
    create_HT(arr);

    //validate files
    if(validate_arguments(argc, argv, &head) == FAILURE)
    {
        printf("No valid files.\n");
        return FAILURE;
    }

    int choice;
    do
    {
        printf("\n===== INVERTED INDEX MENU =====\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: create_database(arr, &head);
                    break;
            case 2: display_database(arr);
                    break;
            case 3: search_database(arr);
                    break;
            case 4: save_database(arr);
                    break;
            case 5: update_database(arr);
                    break;
            case 6: printf("Exiting....\n");
                    break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 6);
    
    return SUCCESS;

}
