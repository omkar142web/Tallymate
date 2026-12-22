
#include <stdio.h>
#include <string.h>

// Stores details of a single lost or found item
struct item
{
    int id;
    char name[50];
    char category[50];
    char location[50];
    char date[20];
    char person[50]; // Owner name for lost items, finder name for found items
};

// Arrays holding all records in memory
struct item lost[100], found[100];

// Current number of lost and found records
int l = 0, f = 0;

// Function to take string input (reads one line including spaces)
void inputString(char str[], int size)
{
    fgets(str, size, stdin);
}

// Function to load saved records from files
void loadRecords()
{
    FILE *fp;

    // Load lost items
    fp = fopen("lost.txt", "r");

    if(fp != NULL)
    {
        // Read records until the file ends or the array is full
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
        // Read records until the file ends or the array is full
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

    // Stop if there is no space for another record
    if(l >= 100)
    {
        printf("Lost item storage is full!\n");
        return;
    }

    // Read item details into the next free slot
    printf("Enter item ID: ");
    scanf("%d", &lost[l].id);
    getchar(); // Consumes the leftover '\n' character

    printf("Enter item name: ");
    inputString(lost[l].name, 50);

    printf("Enter category: ");
    inputString(lost[l].category, 50);

    printf("Enter location: ");
    inputString(lost[l].location, 50);

    printf("Enter date: ");
    inputString(lost[l].date, 20);

    printf("Enter owner name: ");
    inputString(lost[l].person, 50);

    // Append the new record to lost.txt
    fp = fopen("lost.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    fprintf(fp, "ID: %d\nName: %sCategory: %sLocation: %sDate: %sOwner: %s\n",
            lost[l].id,
            lost[l].name,
            lost[l].category,
            lost[l].location,
            lost[l].date,
            lost[l].person);

    fclose(fp);

    // Count the newly added record
    l++;

    printf("\nLost item reported successfully!\n");
    printf("Record saved in lost.txt\n");
}

// Function to report found item
void reportFound()
{
    FILE *fp;

    printf("\n===== REPORT FOUND ITEM =====\n");

    // Stop if there is no space for another record
    if(f >= 100)
    {
        printf("Found item storage is full!\n");
        return;
    }

    // Read item details into the next free slot
    printf("Enter item ID: ");
    scanf("%d", &found[f].id);
    getchar(); // Consumes the leftover '\n' character

    printf("Enter item name: ");
    inputString(found[f].name, 50);

    printf("Enter category: ");
    inputString(found[f].category, 50);

    printf("Enter location: ");
    inputString(found[f].location, 50);

    printf("Enter date: ");
    inputString(found[f].date, 20);

    printf("Enter finder name: ");
    inputString(found[f].person, 50);

    // Append the new record to found.txt
    fp = fopen("found.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    fprintf(fp, "ID: %d\nName: %sCategory: %sLocation: %sDate: %sFinder: %s\n",
            found[f].id,
            found[f].name,
            found[f].category,
            found[f].location,
            found[f].date,
            found[f].person);

    fclose(fp);

    // Count the newly added record
    f++;

    printf("\nFound item reported successfully!\n");
    printf("Record saved in found.txt\n");
}

// Function to view lost items
void viewLost()
{
    int i;

    printf("\n===== ALL LOST ITEMS =====\n");

    // Nothing to show yet
    if(l == 0)
    {
        printf("No lost item records available.\n");
        return;
    }

    // Print every stored lost item
    for(i = 0; i < l; i++)
    {
        printf("\nID: %d", lost[i].id);
        printf("\nName: %s", lost[i].name);
        printf("Category: %s", lost[i].category);
        printf("Location: %s", lost[i].location);
        printf("Date: %s", lost[i].date);
        printf("Owner: %s", lost[i].person);
    }
}

// Function to view found items
void viewFound()
{
    int i;

    printf("\n===== ALL FOUND ITEMS =====\n");

    // Nothing to show yet
    if(f == 0)
    {
        printf("No found item records available.\n");
        return;
    }

    // Print every stored found item
    for(i = 0; i < f; i++)
    {
        printf("\nID: %d", found[i].id);
        printf("\nName: %s", found[i].name);
        printf("Category: %s", found[i].category);
        printf("Location: %s", found[i].location);
        printf("Date: %s", found[i].date);
        printf("Finder: %s", found[i].person);
    }
}

// Function to search items
void searchItem()
{
    int id, choice, i, flag = 0; // flag becomes 1 when any match is found
    char name[50];

    printf("\n===== SEARCH ITEM =====\n");

    printf("1. Search by ID\n");
    printf("2. Search by name\n");

    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar(); // Consumes the leftover '\n' character

    // Search by matching item ID
    if(choice == 1)
    {
        printf("Enter item ID: ");
        scanf("%d", &id);
        getchar(); // Consumes the leftover '\n' character

        // Search in lost items
        for(i = 0; i < l; i++)
        {
            if(lost[i].id == id)
            {
                printf("\nItem found in lost items!\n");
                printf("Name: %s", lost[i].name);
                printf("Category: %s", lost[i].category);
                printf("Location: %s", lost[i].location);
                printf("Date: %s", lost[i].date);
                printf("Owner: %s", lost[i].person);

                flag = 1;
            }
        }

        // Search in found items
        for(i = 0; i < f; i++)
        {
            if(found[i].id == id)
            {
                printf("\nItem found in found items!\n");
                printf("Name: %s", found[i].name);
                printf("Category: %s", found[i].category);
                printf("Location: %s", found[i].location);
                printf("Date: %s", found[i].date);
                printf("Finder: %s", found[i].person);

                flag = 1;
            }
        }
    }
    // Search by matching item name
    else if(choice == 2)
    {
        printf("Enter item name: ");
        inputString(name, 50);

        // Search in lost items
        for(i = 0; i < l; i++)
        {
            if(strcmp(lost[i].name, name) == 0)
            {
                printf("\nItem found in lost items!\n");
                printf("ID: %d\n", lost[i].id);
                printf("Category: %s", lost[i].category);
                printf("Location: %s", lost[i].location);
                printf("Date: %s", lost[i].date);
                printf("Owner: %s", lost[i].person);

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
                printf("Category: %s", found[i].category);
                printf("Location: %s", found[i].location);
                printf("Date: %s", found[i].date);
                printf("Finder: %s", found[i].person);

                flag = 1;
            }
        }
    }
    else
    {
        printf("Invalid search choice!\n");
        return;
    }

    // No matching record was found in either list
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

    // Keep showing the menu until the user chooses Exit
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
        getchar(); // Consumes the leftover '\n' character

        // Run the action selected by the user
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
