#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct medicine
{
    int id;
    char name[50];
    float price;
    int quantity;
};

void addMedicine();
void viewStock();
void sellMedicine();
void searchMedicine();
void lowStock();
void salesHistory();
void updateMedicine();
void deleteMedicine();

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== SMART PHARMACY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Medicine\n");
        printf("2. Sell Medicine\n");
        printf("3. View Stock\n");
        printf("4. Search Medicine\n");
        printf("5. Low Stock Alert\n");
        printf("6. View Sales History\n");
        printf("7. Update Medicine\n");
        printf("8. Delete Medicine\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addMedicine();
            break;
        case 2:
            sellMedicine();
            break;
        case 3:
            viewStock();
            break;
        case 4:
            searchMedicine();
            break;
        case 5:
            lowStock();
            break;
        case 6:
            salesHistory();
            break;
        case 7:
            updateMedicine();
            break;
        case 8:
            deleteMedicine();
            break;
        case 9:
            printf("Thank you for using Pharmacy Management System\n");
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}

void addMedicine()
{
    FILE *fp;
    struct medicine m;
    struct medicine temp;
    int duplicate = 0;

    printf("Enter Medicine ID: ");
    scanf("%d", &m.id);

    /* Check if ID already exists */
    fp = fopen("medicine.dat", "rb");
    if (fp != NULL)
    {
        while (fread(&temp, sizeof(temp), 1, fp))
        {
            if (temp.id == m.id)
            {
                duplicate = 1;
                break;
            }
        }
        fclose(fp);
    }

    if (duplicate == 1)
    {
        printf("Medicine with ID %d already exists!\n", m.id);
        return;
    }

    printf("Enter Medicine Name: ");
    scanf(" %[^\n]", m.name);

    printf("Enter Price: ");
    scanf("%f", &m.price);

    if (m.price <= 0)
    {
        printf("Price must be positive!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &m.quantity);

    if (m.quantity < 0)
    {
        printf("Quantity cannot be negative!\n");
        return;
    }

    fp = fopen("medicine.dat", "ab");

    if (fp == NULL)
    {
        printf("File error\n");
        return;
    }

    fwrite(&m, sizeof(m), 1, fp);
    fclose(fp);

    printf("Medicine added successfully!\n");
}

void viewStock()
{
    FILE *fp;
    struct medicine m;
    int count = 0;

    fp = fopen("medicine.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found\n");
        return;
    }

    printf("\n%-5s  %-25s  %-12s  %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("------------------------------------------------------------\n");

    while (fread(&m, sizeof(m), 1, fp))
    {
        printf("%-5d  %-25s  Rs %-9.2f  %-10d\n", m.id, m.name, m.price, m.quantity);
        count++;
    }

    if (count == 0)
        printf("No medicines in stock\n");

    fclose(fp);
}

void searchMedicine()
{
    FILE *fp;
    struct medicine m;
    int id;
    int found = 0;

    printf("Enter Medicine ID: ");
    scanf("%d", &id);

    fp = fopen("medicine.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found\n");
        return;
    }

    while (fread(&m, sizeof(m), 1, fp))
    {
        if (m.id == id)
        {
            printf("\nMedicine Found!\n");
            printf("ID       : %d\n", m.id);
            printf("Name     : %s\n", m.name);
            printf("Price    : Rs %.2f\n", m.price);
            printf("Quantity : %d\n", m.quantity);
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Medicine not found\n");

    fclose(fp);
}

void sellMedicine()
{
    FILE *fp;
    FILE *sale;
    struct medicine m;
    int id;
    int qty;
    int found = 0;
    float total;
    time_t t;
    char timeStr[30];

    printf("Enter Medicine ID: ");
    scanf("%d", &id);

    printf("Enter quantity to sell: ");
    scanf("%d", &qty);

    if (qty <= 0)
    {
        printf("Invalid quantity\n");
        return;
    }

    fp = fopen("medicine.dat", "rb+");

    if (fp == NULL)
    {
        printf("No records found\n");
        return;
    }

    sale = fopen("sales.txt", "a");

    if (sale == NULL)
    {
        printf("Could not open sales file\n");
        fclose(fp);
        return;
    }

    while (fread(&m, sizeof(m), 1, fp))
    {
        if (m.id == id)
        {
            found = 1;

            if (m.quantity >= qty)
            {
                total = qty * m.price;
                m.quantity = m.quantity - qty;

                fseek(fp, -(long)sizeof(m), SEEK_CUR);
                fwrite(&m, sizeof(m), 1, fp);

                time(&t);
                strncpy(timeStr, ctime(&t), sizeof(timeStr) - 1);
                timeStr[strcspn(timeStr, "\n")] = '\0'; 

                fprintf(sale, "[%s]  Medicine: %-20s  Qty Sold: %d   Total: Rs %.2f\n",
                        timeStr, m.name, qty, total);

                printf("\n----- Sale Successful -----\n");
                printf("Medicine : %s\n", m.name);
                printf("Quantity : %d\n", qty);
                printf("Total    : Rs %.2f\n", total);
                printf("---------------------------\n");

                if (m.quantity < 10)
                    printf("WARNING: Low stock! Only %d left.\n", m.quantity);
            }
            else
            {
                printf("Insufficient stock! Available: %d\n", m.quantity);
            }

            break;
        }
    }

    if (found == 0)
        printf("Medicine not found\n");

    fclose(fp);
    fclose(sale);
}

void lowStock()
{
    FILE *fp;
    struct medicine m;
    int count = 0;

    fp = fopen("medicine.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found\n");
        return;
    }

    printf("\n---- Low Stock Medicines (Quantity less than 10) ----\n");
    printf("%-5s  %-25s  %-10s\n", "ID", "Name", "Quantity");
    printf("------------------------------------------\n");

    while (fread(&m, sizeof(m), 1, fp))
    {
        if (m.quantity < 10)
        {
            printf("%-5d  %-25s  %d\n", m.id, m.name, m.quantity);
            count++;
        }
    }

    if (count == 0)
        printf("All medicines are well stocked!\n");

    fclose(fp);
}

void salesHistory()
{
    FILE *fp;
    char line[200];
    int count = 0;

    fp = fopen("sales.txt", "r");

    if (fp == NULL)
    {
        printf("No sales history found\n");
        return;
    }

    printf("\n---- Sales History ----\n");

    while (fgets(line, sizeof(line), fp))
    {
        printf("%s", line);
        count++;
    }

    if (count == 0)
        printf("No sales records yet\n");

    fclose(fp);
}

void updateMedicine()
{
    FILE *fp;
    struct medicine m;
    int id;
    int found = 0;
    float newPrice;
    int newQty;

    printf("Enter Medicine ID to update: ");
    scanf("%d", &id);

    fp = fopen("medicine.dat", "rb+");

    if (fp == NULL)
    {
        printf("No records found\n");
        return;
    }

    while (fread(&m, sizeof(m), 1, fp))
    {
        if (m.id == id)
        {
            found = 1;

            printf("Current Price: Rs %.2f\n", m.price);
            printf("Enter new price: ");
            scanf("%f", &newPrice);

            if (newPrice <= 0)
            {
                printf("Price must be positive!\n");
                fclose(fp);
                return;
            }

            printf("Current Quantity: %d\n", m.quantity);
            printf("Enter new quantity: ");
            scanf("%d", &newQty);

            if (newQty < 0)
            {
                printf("Quantity cannot be negative!\n");
                fclose(fp);
                return;
            }

            m.price = newPrice;
            m.quantity = newQty;

            fseek(fp, -(long)sizeof(m), SEEK_CUR);
            fwrite(&m, sizeof(m), 1, fp);

            printf("Medicine updated successfully!\n");
            break;
        }
    }

    if (found == 0)
        printf("Medicine not found\n");

    fclose(fp);
}

void deleteMedicine()
{
    FILE *fp;
    FILE *temp;
    struct medicine m;
    int id;
    int found = 0;

    printf("Enter Medicine ID to delete: ");
    scanf("%d", &id);

    fp = fopen("medicine.dat", "rb");

    if (fp == NULL)
    {
        printf("No records found\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("File error\n");
        fclose(fp);
        return;
    }

    while (fread(&m, sizeof(m), 1, fp))
    {
        if (m.id != id)
        {
            fwrite(&m, sizeof(m), 1, temp);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("medicine.dat");
    rename("temp.dat", "medicine.dat");

    if (found == 1)
        printf("Medicine deleted successfully!\n");
    else
        printf("Medicine not found\n");
}