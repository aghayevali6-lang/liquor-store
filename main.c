#include <stdio.h>
#include <string.h>
enum Type {WHISKEY, VODKA, BEER, TEQUILA, WINE, CHAMPAGNE, RUM, GIN, COGNAC, LIQUEUR};

struct Producer {
    char name[40];
    char country[40];
};

struct liquor {
    int id;
    char name[40];
    enum Type type;
    float price;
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
    items[*count].type = (enum Type)(t - 1);

    printf("Enter price: ");
    scanf("%f", &items[*count].price);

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

int main(void) {
    struct liquor items[75];
    int count=0;

    add_liquor(items, &count);

    printf("\nCount: %d\n", count);
    printf("ID: %d\n", items[0].id);
    printf("Name: %s\n", items[0].name);
    printf("Type: %d\n", items[0].type);
    printf("Price: %.2f\n", items[0].price);
    printf("Quantity: %d\n", items[0].quantity);
    printf("Age: %d\n", items[0].age);
    printf("Producer: %s, %s\n", items[0].producer.name, items[0].producer.country);
    
    return 0;
}