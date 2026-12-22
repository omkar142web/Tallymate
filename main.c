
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

// Function to load saved records from files
void loadRecords()
{
    FILE *fp;

    // Load lost items
    fp = fopen("lost.txt", "r");

    if(fp != NULL)
    {
        while(l < 100 &&
              fscanf(fp, "ID: %d Name: %49[^\n] Category: %49[^\n] Location: %49[^\n] Date: %19[^\n] Owner: %49[^\n]\n",
              &lost[l].id,
              lost[l].name,
              lost[l].category,
              lost[l].location,
              lost[l].date,
              lost[l].person) == 6)
        {
            l++;
        }

        fclose(fp);
    }

    // Load found items
    fp = fopen("found.txt", "r");

    if(fp != NULL)
    {
        while(f < 100 &&
              fscanf(fp, "ID: %d Name: %49[^\n] Category: %49[^\n] Location: %49[^\n] Date: %19[^\n] Finder: %49[^\n]\n",
              &found[f].id,
              found[f].name,
              found[f].category,
              found[f].location,
              found[f].date,
              found[f].person) == 6)
        {
            f++;
        }

        fclose(fp);
    }
}

// Function to report lost item
void reportLost()
{
    FILE *fp;

    printf("\n===== REPORT LOST ITEM =====\n");

    if(l >= 100)
    {
        printf("Lost item storage is full!\n");
        return;
    }

    printf("Enter item ID: ");
    scanf("%d", &lost[l].id);

    printf("Enter item name: ");
    scanf(" %49[^\n]", lost[l].name);

    printf("Enter category: ");
    scanf(" %49[^\n]", lost[l].category);

    printf("Enter location: ");
    scanf(" %49[^\n]", lost[l].location);

    printf("Enter date: ");
    scanf(" %19[^\n]", lost[l].date);

    printf("Enter owner name: ");
    scanf(" %49[^\n]", lost[l].person);

    fp = fopen("lost.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    fprintf(fp, "ID: %d\nName: %s\nCategory: %s\nLocation: %s\nDate: %s\nOwner: %s\n\n",
            lost[l].id,
            lost[l].name,
            lost[l].category,
            lost[l].location,
            lost[l].date,
            lost[l].person);

    fclose(fp);

    l++;

    printf("\nLost item reported successfully!\n");
    printf("Record saved in lost.txt\n");
}

// Function to report found item
void reportFound()
{
    FILE *fp;

    printf("\n===== REPORT FOUND ITEM =====\n");

    if(f >= 100)
    {
        printf("Found item storage is full!\n");
        return;
    }

    printf("Enter item ID: ");
    scanf("%d", &found[f].id);

    printf("Enter item name: ");
    scanf(" %49[^\n]", found[f].name);

    printf("Enter category: ");
    scanf(" %49[^\n]", found[f].category);

    printf("Enter location: ");
    scanf(" %49[^\n]", found[f].location);

    printf("Enter date: ");
    scanf(" %19[^\n]", found[f].date);

    printf("Enter finder name: ");
    scanf(" %49[^\n]", found[f].person);

    fp = fopen("found.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    fprintf(fp, "ID: %d\nName: %s\nCategory: %s\nLocation: %s\nDate: %s\nFinder: %s\n\n",
            found[f].id,
            found[f].name,
            found[f].category,
            found[f].location,
            found[f].date,
            found[f].person);

    fclose(fp);

    f++;

    printf("\nFound item reported successfully!\n");
    printf("Record saved in found.txt\n");
}

// Function to view lost items
void viewLost()
{
    int i;

    printf("\n===== ALL LOST ITEMS =====\n");

    if(l == 0)
    {
        printf("No lost item records available.\n");
        return;
    }

    for(i = 0; i < l; i++)
    {
        printf("\nID: %d", lost[i].id);
        printf("\nName: %s", lost[i].name);
        printf("\nCategory: %s", lost[i].category);
        printf("\nLocation: %s", lost[i].location);
        printf("\nDate: %s", lost[i].date);
        printf("\nOwner: %s\n", lost[i].person);
    }
}

// Function to view found items
void viewFound()
{
    int i;

    printf("\n===== ALL FOUND ITEMS =====\n");

    if(f == 0)
    {
        printf("No found item records available.\n");
        return;
    }

    for(i = 0; i < f; i++)
    {
        printf("\nID: %d", found[i].id);
        printf("\nName: %s", found[i].name);
        printf("\nCategory: %s", found[i].category);
        printf("\nLocation: %s", found[i].location);
        printf("\nDate: %s", found[i].date);
        printf("\nFinder: %s\n", found[i].person);
    }
}

// Function to search items
void searchItem()
{
    int id, choice, i, flag = 0;
    char name[50];

    printf("\n===== SEARCH ITEM =====\n");

    printf("1. Search by ID\n");
    printf("2. Search by name\n");

    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        printf("Enter item ID: ");
        scanf("%d", &id);

        // Search in lost items
        for(i = 0; i < l; i++)
        {
            if(lost[i].id == id)
            {
                printf("\nItem found in lost items!\n");
                printf("Name: %s\n", lost[i].name);
                printf("Category: %s\n", lost[i].category);
                printf("Location: %s\n", lost[i].location);
                printf("Date: %s\n", lost[i].date);
                printf("Owner: %s\n", lost[i].person);

                flag = 1;
            }
        }

        // Search in found items
        for(i = 0; i < f; i++)
        {
            if(found[i].id == id)
            {
                printf("\nItem found in found items!\n");
                printf("Name: %s\n", found[i].name);
                printf("Category: %s\n", found[i].category);
                printf("Location: %s\n", found[i].location);
                printf("Date: %s\n", found[i].date);
                printf("Finder: %s\n", found[i].person);

                flag = 1;
            }
        }
    }
    else if(choice == 2)
    {
        printf("Enter item name: ");
        scanf(" %49[^\n]", name);

        // Search in lost items
        for(i = 0; i < l; i++)
        {
            if(strcmp(lost[i].name, name) == 0)
            {
                printf("\nItem found in lost items!\n");
                printf("ID: %d\n", lost[i].id);
                printf("Category: %s\n", lost[i].category);
                printf("Location: %s\n", lost[i].location);
                printf("Date: %s\n", lost[i].date);
                printf("Owner: %s\n", lost[i].person);

                flag = 1;
            }
        }

        // Search in found items
        for(i = 0; i < f; i++)
        {
            if(strcmp(found[i].name, name) == 0)
            {
                printf("\nItem found in found items!\n");
                printf("ID: %d\n", found[i].id);
                printf("Category: %s\n", found[i].category);
                printf("Location: %s\n", found[i].location);
                printf("Date: %s\n", found[i].date);
                printf("Finder: %s\n", found[i].person);

                flag = 1;
            }
        }
    }
    else
    {
        printf("Invalid search choice!\n");
        return;
    }

    if(flag == 0)
    {
        printf("\nItem not found!\n");
    }
}

// Main function
int main()
{
    int choice;

    // Load previously saved records
    loadRecords();

    printf("\n====================================\n");
    printf("     LOST AND FOUND MANAGEMENT\n");
    printf("====================================\n");

    printf("Previous records loaded successfully!\n");
    printf("Lost Items: %d\n", l);
    printf("Found Items: %d\n", f);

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

        printf("\nEnter your choice: ");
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
                printf("\nThank you for using our system!\n");
                printf("All records are saved successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 6);

    return 0;
}
