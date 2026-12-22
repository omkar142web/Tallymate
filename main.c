#include <stdio.h>
#include <string.h>

struct item
{
    int id;
    char name[50];
    char category[50];
    char location[50];
    char date[20];
    char person[50];
};

struct item lost[100], found[100];

int l = 0, f = 0;

void reportLost()
{
    printf("\n===== REPORT LOST ITEM =====\n");

    printf("Enter item ID: ");
    scanf("%d", &lost[l].id);

    printf("Enter item name: ");
    scanf("%s", lost[l].name);

    printf("Enter category: ");
    scanf("%s", lost[l].category);

    printf("Enter location: ");
    scanf("%s", lost[l].location);

    printf("Enter date: ");
    scanf("%s", lost[l].date);

    printf("Enter owner name: ");
    scanf("%s", lost[l].person);

    l++;

    printf("Lost item reported successfully!\n");
}

void reportFound()
{
    printf("\n===== REPORT FOUND ITEM =====\n");

    printf("Enter item ID: ");
    scanf("%d", &found[f].id);

    printf("Enter item name: ");
    scanf("%s", found[f].name);

    printf("Enter category: ");
    scanf("%s", found[f].category);

    printf("Enter location: ");
    scanf("%s", found[f].location);

    printf("Enter date: ");
    scanf("%s", found[f].date);

    printf("Enter finder name: ");
    scanf("%s", found[f].person);

    f++;

    printf("Found item reported successfully!\n");
}

void viewLost()
{
    int i;

    printf("\n===== ALL LOST ITEMS =====\n");

    for(i = 0; i < l; i++)
    {
        printf("\nID: %d", lost[i].id);
        printf("\nName: %s", lost[i].name);
        printf("\nCategory: %s", lost[i].category);
        printf("\nLocation: %s", lost[i].location);
        printf("\nDate: %s", lost[i].date);
        printf("\nOwner: %s\n", lost[i].person);
    }

    if(l == 0)
        printf("No records available.\n");
}

void viewFound()
{
    int i;

    printf("\n===== ALL FOUND ITEMS =====\n");

    for(i = 0; i < f; i++)
    {
        printf("\nID: %d", found[i].id);
        printf("\nName: %s", found[i].name);
        printf("\nCategory: %s", found[i].category);
        printf("\nLocation: %s", found[i].location);
        printf("\nDate: %s", found[i].date);
        printf("\nFinder: %s\n", found[i].person);
    }

    if(f == 0)
        printf("No records available.\n");
}

void searchItem()
{
    int id, choice, i, flag = 0;
    char name[50];

    printf("\n1. Search by ID\n");
    printf("2. Search by name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        printf("Enter item ID: ");
        scanf("%d", &id);

        for(i = 0; i < l; i++)
        {
            if(lost[i].id == id)
            {
                printf("\nItem found in lost items!\n");
                printf("Name: %s\n", lost[i].name);
                flag = 1;
            }
        }

        for(i = 0; i < f; i++)
        {
            if(found[i].id == id)
            {
                printf("\nItem found in found items!\n");
                printf("Name: %s\n", found[i].name);
                flag = 1;
            }
        }
    }
    else if(choice == 2)
    {
        printf("Enter item name: ");
        scanf("%s", name);

        for(i = 0; i < l; i++)
        {
            if(strcmp(lost[i].name, name) == 0)
            {
                printf("\nItem found in lost items!\n");
                printf("ID: %d\n", lost[i].id);
                flag = 1;
            }
        }

        for(i = 0; i < f; i++)
        {
            if(strcmp(found[i].name, name) == 0)
            {
                printf("\nItem found in found items!\n");
                printf("ID: %d\n", found[i].id);
                flag = 1;
            }
        }
    }

    if(flag == 0)
        printf("Item not found!\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n================================\n");
        printf("    LOST AND FOUND MANAGEMENT\n");
        printf("================================\n");

        printf("1. Report Lost Item\n");
        printf("2. Report Found Item\n");
        printf("3. View Lost Items\n");
        printf("4. View Found Items\n");
        printf("5. Search Item\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                reportLost();
                break;

            case 2:
                reportFound();
                break;

            case 3:
                viewLost();
                break;

            case 4:
                viewFound();
                break;

            case 5:
                searchItem();
                break;

            case 6:
                printf("Thank you for using our system!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 6);

    return 0;
}