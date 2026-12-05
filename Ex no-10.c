
#include <stdio.h>
#include <string.h>
struct Product
{
    int id;
    char name[30];
    float price;
};
struct Product products[] =
{
    {1, "Rice", 60.00},
    {2, "Milk", 30.00},
    {3, "Biscuit", 10.00},
    {4, "Sugar", 45.00},
    {5, "Soap", 35.00},
    {6, "Oil", 120.00},
    {7, "Tea Powder", 80.00}
};

#define SIZE 7
void displayProducts();
void generateBill();
int main()
{
    int choice;
    printf("\n====================================\n");
    printf("   SUPERMARKET BILLING SYSTEM\n");
    printf("====================================\n");
    do
    {
        printf("\n1. Display Products");
        printf("\n2. Generate Bill");
        printf("\n3. Exit");
        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                displayProducts();
                break;
            case 2:
                generateBill();
                break;
            case 3:
                printf("\nThank you for shopping!\n");
                break;
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    } 
while(choice != 3);
    return 0;
}
void displayProducts()
{
    int i;
    printf("\n---------- PRODUCT LIST ----------\n");
    printf("ID\tProduct\t\tPrice\n");
    for(i = 0; i < SIZE; i++)
    {
        printf("%d\t%-15s\tRs. %.2f\n",
               products[i].id,
               products[i].name,
               products[i].price);
    }
}
void generateBill()
{
    int id, quantity, i;
    float amount, total = 0;
    char customer[30];
    FILE *fp;
    fp = fopen("bill.txt", "a");
    if(fp == NULL)
    {
        printf("\nError opening file!\n");
        return;
    }
    printf("\nEnter customer name: ");
    scanf(" %29[^\n]", customer);
    fprintf(fp, "\n========== SUPERMARKET BILL ==========\n");
    fprintf(fp, "Customer Name: %s\n", customer);
    fprintf(fp, "--------------------------------------\n");
    fprintf(fp, "Product\t\tQuantity\tAmount\n");
    printf("\n========== SUPERMARKET BILL ==========\n");
    printf("Customer Name: %s\n", customer);
    printf("--------------------------------------\n");
    printf("Product\t\tQuantity\tAmount\n");
    while(1)
    {
        printf("\nEnter Product ID (0 to finish): ");
        scanf("%d", &id);
        if(id == 0)
            break;
        if(id < 1 || id > SIZE)
        {
            printf("Invalid Product ID!\n");
            continue;
        }
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        if(quantity <= 0)
        {
            printf("Quantity must be positive!\n");
            continue;
        }
        i = id - 1;
        amount = products[i].price * quantity;
        total = total + amount;
        printf("%-15s\t%d\t\tRs. %.2f\n",
               products[i].name, quantity, amount);
        fprintf(fp, "%-15s\t%d\t\tRs. %.2f\n",
                products[i].name, quantity, amount);
    }
    printf("--------------------------------------\n");
    printf("Grand Total: Rs. %.2f\n", total);
    printf("======================================\n");
    fprintf(fp, "--------------------------------------\n");
    fprintf(fp, "Grand Total: Rs. %.2f\n", total);
    fprintf(fp, "======================================\n");
    fclose(fp);
    printf("\nBill saved successfully in bill.txt\n");
}
