#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id, quantity;
    char name[20];
    float price;
    struct Product *next;
};

struct Product *head = NULL;

// Add Product
void add() {
    struct Product *newNode, *temp;

    newNode = malloc(sizeof(struct Product));

    printf("Enter ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Name: ");
    scanf("%s", newNode->name);

    printf("Enter Price: ");
    scanf("%f", &newNode->price);

    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);

    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Product Added!\n");
}

// Display Products
void display() {
    struct Product *temp = head;

    while (temp != NULL) {
        printf("\nID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nPrice: %.2f", temp->price);
        printf("\nQuantity: %d\n", temp->quantity);

        temp = temp->next;
    }
}

// Search Product
void search() {
    int id;
    struct Product *temp = head;

    printf("Enter ID: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Product Found: %s\n", temp->name);
            return;
        }
        temp = temp->next;
    }

    printf("Product Not Found!\n");
}

// Sort Products by Price
void sort() {
    struct Product *i, *j;
    int temp;

    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->price > j->price) {
                float p = i->price;
                i->price = j->price;
                j->price = p;

                temp = i->id;
                i->id = j->id;
                j->id = temp;

                temp = i->quantity;
                i->quantity = j->quantity;
                j->quantity = temp;

                char name[20];
                strcpy(name, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, name);
            }
        }
    }

    printf("Products Sorted!\n");
}

// Generate Bill
void bill() {
    int id, qty;
    float total = 0;
    struct Product *temp = head;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id)
        temp = temp->next;

    if (temp == NULL) {
        printf("Product Not Found!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    if (qty <= 0 || qty > temp->quantity) {
        printf("Invalid Quantity or Low Stock!\n");
        return;
    }

    total = temp->price * qty;
    temp->quantity -= qty;

    printf("\nTotal Bill = Rs. %.2f\n", total);
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n1.Add Product");
        printf("\n2.Display Product");
        printf("\n3.Search Product");
        printf("\n4.Sort Product");
        printf("\n5.Generate Bill");
        printf("\n6.Exit");

        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: sort(); break;
            case 5: bill(); break;
            case 6: printf("Thank You!"); break;
            default: printf("Wrong Choice!");
        }

    } while (choice != 6);

    return 0;
}