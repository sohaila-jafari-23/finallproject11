
#include <stdio.h>
#include <string.h>

#define MAX 100
#define LOW_STOCK_LIMIT 10

int main(void)
{
    int medicineID[MAX];
    char medicineName[MAX][50];
    float price[MAX];
    int quantity[MAX];
    int expiryMonth[MAX];
    int expiryYear[MAX];
    int unitsSold[MAX];

    int medicineCount = 0;
    int choice;
    int i, j;
    int currentMonth, currentYear;

    float totalSales = 0.0f;
    int totalUnitsSold = 0;
    int totalBills = 0;

    printf(" Pharmacy Inventory, Saels and Expiry System\n");


    
    do
    {
        printf("Enter current month (1-12): ");
        scanf("%d", &currentMonth);
    } while (currentMonth < 1 || currentMonth > 12);

    do
    {
        printf("Enter current year: ");
        scanf("%d", &currentYear);
    } while (currentYear < 2000);

    do
    {
        printf("\nMain Menu\n");
        printf("1. Add Medicine\n");
        printf("2. View Medicines\n");
        printf("3. Search Medicine\n");
        printf("4. Update Medicine\n");
        printf("5. Delete Medicine\n");
        printf("6. Sell Medicine / Generate Bill\n");
        printf("7. Low Stock and Expiry Alerts\n");
        printf("8. Sales Report\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
            {
                int newID;
                int duplicate = 0;

                if (medicineCount >= MAX)
                {
                    printf("Medicine storage is full.\n");
                    break;
                }

                printf("\nAdd Medicine\n");
                printf("Enter Medicine ID: ");
                scanf("%d", &newID);

                for (i = 0; i < medicineCount; i++)
                {
                    if (medicineID[i] == newID)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate == 1)
                {
                    printf("This Medicine ID already exists.\n");
                    break;
                }

                medicineID[medicineCount] = newID;

                printf("Enter Medicine Name: ");
                scanf(" %49[^\n]", medicineName[medicineCount]);

                do
                {
                    printf("Enter Price (Tk): ");
                    scanf("%f", &price[medicineCount]);
                } while (price[medicineCount] <= 0);

                do
                {
                    printf("Enter Quantity: ");
                    scanf("%d", &quantity[medicineCount]);
                } while (quantity[medicineCount] < 0);

                do
                {
                    printf("Enter Expiry Month (1-12): ");
                    scanf("%d", &expiryMonth[medicineCount]);
                } while (expiryMonth[medicineCount] < 1 ||
                         expiryMonth[medicineCount] > 12);

                do
                {
                    printf("Enter Expiry Year: ");
                    scanf("%d", &expiryYear[medicineCount]);
                } while (expiryYear[medicineCount] < 2000);

                unitsSold[medicineCount] = 0;
                medicineCount++;

                printf("Medicine added successfully.\n");
                break;
            }

            case 2:
            {
                printf("\n Midicine List \n");

                if (medicineCount == 0)
                {
                    printf("No medicines have been added yet.\n");
                }
                else
                {
                    printf("%-8s %-22s %-12s %-10s %-12s\n",
                           "ID", "Name", "Price(Tk)", "Quantity", "Expiry");

                    for (i = 0; i < medicineCount; i++)
                    {
                        printf("%-8d %-22.22s %-12.2f %-10d %02d/%d\n",
                               medicineID[i], medicineName[i], price[i],
                               quantity[i], expiryMonth[i], expiryYear[i]);
                    }
                }
                break;
            }

            case 3:
            {
                int searchChoice;
                int searchID;
                int found = -1;
                char searchName[50];

                printf("\n Search Medicine \n");
                printf("1. Search by Medicine ID\n");
                printf("2. Search by Medicine Name\n");
                printf("Enter search choice: ");
                scanf("%d", &searchChoice);

                if (searchChoice == 1)
                {
                    printf("Enter Medicine ID: ");
                    scanf("%d", &searchID);

                    for (i = 0; i < medicineCount; i++)
                    {
                        if (medicineID[i] == searchID)
                        {
                            found = i;
                            break;
                        }
                    }
                }
                else if (searchChoice == 2)
                {
                    printf("Enter Medicine Name: ");
                    scanf(" %49[^\n]", searchName);

                    for (i = 0; i < medicineCount; i++)
                    {
                        if (strcmp(medicineName[i], searchName) == 0)
                        {
                            found = i;
                            break;
                        }
                    }
                }
                else
                {
                    printf("Invalid search choice.\n");
                    break;
                }

                if (found == -1)
                {
                    printf("Medicine not found.\n");
                }
                else
                {
                    printf("\nMedicine Found:\n");
                    printf("ID: %d\n", medicineID[found]);
                    printf("Name: %s\n", medicineName[found]);
                    printf("Price: %.2f Tk\n", price[found]);
                    printf("Quantity: %d\n", quantity[found]);
                    printf("Expiry: %02d/%d\n",
                           expiryMonth[found], expiryYear[found]);
                }
                break;
            }

            case 4:
            {
                int updateID;
                int found = -1;
                int updateChoice;

                printf("\n Update Medicine \n");
                printf("Enter Medicine ID to update: ");
                scanf("%d", &updateID);

                for (i = 0; i < medicineCount; i++)
                {
                    if (medicineID[i] == updateID)
                    {
                        found = i;
                        break;
                    }
                }

                if (found == -1)
                {
                    printf("Medicine not found.\n");
                    break;
                }

                printf("1. Update Price\n");
                printf("2. Update Quantity\n");
                printf("3. Update Expiry Date\n");
                printf("Enter your choice: ");
                scanf("%d", &updateChoice);

                if (updateChoice == 1)
                {
                    do
                    {
                        printf("Enter new price (Tk): ");
                        scanf("%f", &price[found]);
                    } while (price[found] <= 0);

                    printf("Price updated successfully.\n");
                }
                else if (updateChoice == 2)
                {
                    do
                    {
                        printf("Enter new quantity: ");
                        scanf("%d", &quantity[found]);
                    } while (quantity[found] < 0);

                    printf("Quantity updated successfully.\n");
                }
                else if (updateChoice == 3)
                {
                    do
                    {
                        printf("Enter new expiry month (1-12): ");
                        scanf("%d", &expiryMonth[found]);
                    } while (expiryMonth[found] < 1 ||
                             expiryMonth[found] > 12);

                    do
                    {
                        printf("Enter new expiry year: ");
                        scanf("%d", &expiryYear[found]);
                    } while (expiryYear[found] < 2000);

                    printf("Expiry date updated successfully.\n");
                }
                else
                {
                    printf("Invalid update choice.\n");
                }
                break;
            }

            case 5:
            {
                int deleteID;
                int found = -1;


                printf("\n Delete Medicine \n");
                printf("Enter Medicine ID to delete: ");
                scanf("%d", &deleteID);

                for (i = 0; i < medicineCount; i++)
                {
                    if (medicineID[i] == deleteID)
                    {
                        found = i;
                        break;
                    }
                }

                if (found == -1)
                {
                    printf("Medicine not found.\n");
                }
                else
                {
                    for (j = found; j < medicineCount - 1; j++)
                    {
                        medicineID[j] = medicineID[j + 1];
                        strcpy(medicineName[j], medicineName[j + 1]);
                        price[j] = price[j + 1];
                        quantity[j] = quantity[j + 1];
                        expiryMonth[j] = expiryMonth[j + 1];
                        expiryYear[j] = expiryYear[j + 1];
                        unitsSold[j] = unitsSold[j + 1];
                    }

                    medicineCount--;
                    printf("Medicine deleted successfully.\n");
                }
                break;
            }

            case 6:
            {
                int billItems = 0;
                int billID;
                int buyQuantity;
                int found;
                int continueShopping = 1;
                float billTotal = 0.0f;
                float itemTotal;

                printf("\n Customer Bill \n");

                while (continueShopping == 1)
                {
                    found = -1;

                    printf("Enter Medicine ID (0 to finish bill): ");
                    scanf("%d", &billID);

                    if (billID == 0)
                    {
                        break;
                    }

                    for (i = 0; i < medicineCount; i++)
                    {
                        if (medicineID[i] == billID)
                        {
                            found = i;
                            break;
                        }
                    }

                    if (found == -1)
                    {
                        printf("Medicine not found. Please try again.\n");
                        continue;
                    }

                    /* Do not allow the sale of expired medicine. */
                    if (expiryYear[found] < currentYear ||
                        (expiryYear[found] == currentYear &&
                         expiryMonth[found] < currentMonth))
                    {
                        printf("This medicine is expired and cannot be sold.\n");
                        continue;
                    }

                    if (quantity[found] == 0)
                    {
                        printf("This medicine is out of stock.\n");
                        continue;
                    }

                    printf("Medicine: %s\n", medicineName[found]);
                    printf("Price per unit: %.2f Tk\n", price[found]);
                    printf("Available quantity: %d\n", quantity[found]);
                    printf("Enter quantity to buy: ");
                    scanf("%d", &buyQuantity);

                    if (buyQuantity <= 0)
                    {
                        printf("Quantity must be greater than zero.\n");
                        continue;
                    }

                    if (buyQuantity > quantity[found])
                    {
                        printf("Not enough stock. Available quantity: %d\n",
                               quantity[found]);
                        continue;
                    }

                    itemTotal = price[found] * buyQuantity;
                    billTotal = billTotal + itemTotal;

                    quantity[found] = quantity[found] - buyQuantity;
                    unitsSold[found] = unitsSold[found] + buyQuantity;
                    totalUnitsSold = totalUnitsSold + buyQuantity;
                    billItems++;

                    printf("Added: %s x %d = %.2f Tk\n",
                           medicineName[found], buyQuantity, itemTotal);

                    printf("Add another medicine to this bill? (1=Yes, 0=No): ");
                    scanf("%d", &continueShopping);

                    if (continueShopping != 1)
                    {
                        continueShopping = 0;
                    }
                }

                if (billItems > 0)
                {
                    printf("\n Bill\n");
                    printf("Number of medicine entries: %d\n", billItems);
                    printf("Total amount: %.2f Tk\n", billTotal);


                    totalSales = totalSales + billTotal;
                    totalBills++;
                    printf("Sale recorded successfully.\n");
                }
                else
                {
                    printf("No items were sold. No bill was recorded.\n");
                }
                break;
            }

            case 7:
            {
                int monthDifference;
                int alertFound = 0;

                printf("\n Low Stock and Expiry Alerts \n");

                if (medicineCount == 0)
                {
                    printf("No medicines are available.\n");
                    break;
                }

                for (i = 0; i < medicineCount; i++)
                {
                    if (quantity[i] == 0)
                    {
                        printf("%s (ID %d): OUT OF STOCK\n",
                               medicineName[i], medicineID[i]);
                        alertFound = 1;
                    }
                    else if (quantity[i] <= LOW_STOCK_LIMIT)
                    {
                        printf("%s (ID %d): LOW STOCK - %d left\n",
                               medicineName[i], medicineID[i], quantity[i]);
                        alertFound = 1;
                    }

                    if (expiryYear[i] < currentYear ||
                        (expiryYear[i] == currentYear &&
                         expiryMonth[i] < currentMonth))
                    {
                        printf("%s (ID %d): EXPIRED\n",
                               medicineName[i], medicineID[i]);
                        alertFound = 1;
                    }
                    else
                    {
                        monthDifference =
                            (expiryYear[i] - currentYear) * 12
                            + (expiryMonth[i] - currentMonth);

                        if (monthDifference <= 3)
                        {
                            printf("%s (ID %d): NEAR EXPIRY (%02d/%d)\n",
                                   medicineName[i], medicineID[i],
                                   expiryMonth[i], expiryYear[i]);
                            alertFound = 1;
                        }
                    }
                }

                if (alertFound == 0)
                {
                    printf("No stock or expiry alerts. All medicines are in good condition.\n");
                }
                break;
            }

            case 8:
            {
                printf("\n Sales report \n");
                printf("Total bills recorded: %d\n", totalBills);
                printf("Total medicines sold (units): %d\n", totalUnitsSold);
                printf("Total sales amount: %.2f Tk\n", totalSales);

                printf("\nMedicine-wise sales:\n");
                if (medicineCount == 0)
                {
                    printf("No medicine records are available.\n");
                }
                else
                {
                    printf("%-8s %-22s %-12s\n",
                           "ID", "Medicine", "Units Sold");

                    for (i = 0; i < medicineCount; i++)
                    {
                        printf("%-8d %-22.22s %-12d\n",
                               medicineID[i], medicineName[i], unitsSold[i]);
                    }
                }

                break;
            }

            case 9:
                printf("\nThank you for using the Pharmacy Management System.\n");
                break;

            default:
                printf("Invalid choice. Please select from 1 to 9.\n");
        }

    } while (choice != 9);

    return 0;
}
