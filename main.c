#include <stdio.h>
#include <string.h>
enum Type {WHISKEY, VODKA, BEER, TEQUILA, WINE, CHAMPAGNE, RUM, GIN, COGNAC, LIQUEUR};
const char *typeNames[] = {"WHISKEY", "VODKA", "BEER", "TEQUILA", "WINE", "CHAMPAGNE", "RUM", "GIN", "COGNAC", "LIQUEUR"};

struct Producer {
    char name[40];
    char country[40];
};

struct liquor {
    int id;
    char name[40];
    enum Type type;
    float price;
    float alcohol;
    int quantity;
    int age;
    struct Producer producer;
};

void add_liquor(struct liquor items[], int *count) {
    printf("Enter ID: ");
    scanf("%d", &items[*count].id);

    printf("Enter name: ");
    scanf(" %39[^\n]", items[*count].name);

    printf("Types:\n"
           "1 - WHISKEY\n"
           "2 - VODKA\n"
           "3 - BEER\n"
           "4 - TEQUILA\n"
           "5 - WINE\n"
           "6 - CHAMPAGNE\n"
           "7 - RUM\n"
           "8 - GIN\n"
           "9 - COGNAC\n"
           "10 - LIQUEUR\n"
           "Choose type: ");
    int t;
    scanf("%d", &t);
    items[*count].type = (enum Type)(t-1);

    printf("Enter price: ");
    scanf("%f", &items[*count].price);

    printf("Enter alcohol %%: ");
    scanf("%f", &items[*count].alcohol);

    printf("Enter quantity: ");
    scanf("%d", &items[*count].quantity);

    printf("Enter age: ");
    scanf("%d", &items[*count].age);

    printf("Enter producer name: ");
    scanf(" %39[^\n]", items[*count].producer.name);

    printf("Enter producer country: ");
    scanf(" %39[^\n]", items[*count].producer.country);

    (*count)++;
}

void print_liquor(struct liquor l) {
    printf("ID: %d\n", l.id);
    printf("Name: %s\n", l.name);
    printf("Type: %s\n", typeNames[l.type]);
    printf("Price: %.2f\n", l.price);
    printf("Alcohol: %.1f%%\n", l.alcohol);
    printf("Quantity: %d\n", l.quantity);
    printf("Age: %d\n", l.age);
    printf("Producer: %s, %s\n", l.producer.name, l.producer.country);
}

void print_all(struct liquor items[], int count) {
    for (int i=0; i<count; i++) {
        printf("\nLiquor %d\n", i+1);
        print_liquor(items[i]);
    }
}

int find_by_id(struct liquor items[], int count, int id) {
    for (int i=0; i<count; i++) {
        if (items[i].id==id) {
            return i;
        }
    }
    return -1;
}

void delete_liquor(struct liquor items[], int *count) {
        if (*count==0) {
        printf("There is no liquor to delete.\n");
        return;
    }
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    int index=find_by_id(items, *count, id);

    if (index==-1) {
        printf("ID not found.\n");
        return;
    }

    for (int i=index; i<*count-1; i++) {
        items[i]=items[i+1];
    }
    (*count)--;
    printf("Liquor deleted.\n");
}

void edit_liquor(struct liquor items[], int count) {
    if (count==0) {
        printf("There is no liquor to edit.\n");
        return;
    }
    int id;
    printf("Enter ID to edit: ");
    scanf("%d", &id);
    int index=find_by_id(items, count, id);
    if (index==-1) {
        printf("ID not found.\n");
        return;
    }
    int field;
    do {
        printf("\nWhat to edit?\n"
               "1 - Name\n"
               "2 - Price\n"
               "3 - Alcohol\n"
               "4 - Quantity\n"
               "5 - Age\n"
               "6 - Type\n"
               "0 - Done\n"
               "Choice: ");
        scanf("%d", &field);

        switch (field) {
            case 0:
                break;
            case 1:
                printf("New name: ");
                scanf(" %39[^\n]", items[index].name);
                break;
            case 2:
                printf("New price: ");
                scanf("%f", &items[index].price);
                break;
            case 3:
                printf("New alcohol %%: ");
                scanf("%f", &items[index].alcohol);
                break;
            case 4:
                printf("New quantity: ");
                scanf("%d", &items[index].quantity);
                break;
            case 5:
                printf("New age: ");
                scanf("%d", &items[index].age);
                break;
            case 6: {
                int t;
                printf("Types:\n"
                       "1 - WHISKEY\n"
                       "2 - VODKA\n"
                       "3 - BEER\n"
                       "4 - TEQUILA\n"
                       "5 - WINE\n"
                       "6 - CHAMPAGNE\n"
                       "7 - RUM\n"
                       "8 - GIN\n"
                       "9 - COGNAC\n"
                       "10 - LIQUEUR\n"
                       "Choose type: ");
                scanf("%d", &t);
                items[index].type = (enum Type)(t - 1);
                break;
            }
            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (field!=0);

    printf("Liquor updated.\n");
}

void search_by_name(struct liquor items[], int count) {
    if (count==0) {
        printf("There is no liquor to search.\n");
        return;
    }

    char name[40];
    printf("Enter name to search: ");
    scanf(" %39[^\n]", name);

    int found=0;
    for (int i=0; i<count; i++) {
        if (strcmp(items[i].name, name)==0) {
            printf("\n");
            print_liquor(items[i]);
            found=1;
        }
    }

    if (found==0) {
        printf("No liquor found.\n");
    }
}

int main(void) {
    struct liquor items[75];
    int count=0;
    int menu;

    do {
    printf("\n1. Add liquor\n");
    printf("2. Show all\n");
    printf("3. Show count\n");
    printf("4. Delete liquor\n");
    printf("5. Edit liquor\n");
    printf("6. Search by name\n");
    printf("0. Exit\n");
    printf("Choice: ");
    scanf("%d", &menu);

    switch (menu) {
        case 1:
            add_liquor(items, &count);
            break;
        case 2:
            print_all(items, count);
            break;
        case 3:
            printf("Total: %d\n", count);
            break;
        case 4:
            delete_liquor(items, &count);
            break;    
        case 5:
            edit_liquor(items, count);
            break;
        case 6:
            search_by_name(items, count);
            break;
        }
    } while (menu!=0);

    return 0;
}