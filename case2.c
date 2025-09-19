//File header
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Struct untuk setiap data dalam file
struct Property
{
    char location[10001];
    char city[10001];
    int price;
    int rooms;
    int bathroom;
    int carpark;
    char type[10001];
    char furnish[10001];
} data[10001];

//Function Prototype
void displayData(struct Property data[10001], int numRows, int numDisplayRows);
void selectRow(struct Property data[10001], int numRows);
void heapify(struct Property data[10001], int n, int i, char column[], char order[]);
void heapSort(struct Property data[10001], int n, char column[], char order[]);
void swap(struct Property *prop1, struct Property *prop2);
void sortBy(struct Property data[10001], int numRows);
void exportData(struct Property data[10001], int numRows, char filename[]);

//main function
int main() 
{
	//Open file untuk read data
    FILE *file = fopen("file.csv", "r");

    int numRows = 0;
    while (!feof(file)) // hinngga akhir dari file
	{
		fscanf(file, "%[^,],%[^,],%d,%d,%d,%d,%[^,],%s\n",
                  &data[numRows].location,
                  &data[numRows].city,
                  &data[numRows].price,
                  &data[numRows].rooms,
                  &data[numRows].bathroom,
                  &data[numRows].carpark,
                  &data[numRows].type,
                  &data[numRows].furnish);
        numRows++;
    }

    fclose(file); //menutup file
	
    int choice;
    int numDisplayRows;
    char filename[10001];
    do 
	{
		//display 
        printf("What do you want to do?\n");
        printf("1. Display data\n");
        printf("2. Search Data\n");
        printf("3. Sort Data\n");
        printf("4. Export Data\n");
        printf("5. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) 
		{
            case 1:
                // Display data pada menu 1
                printf("Number of rows: ");
                scanf("%d", &numDisplayRows);
                getchar();
                displayData(data, numRows, numDisplayRows);
                printf("\n\nPress enter to continue...");
                getchar();
                system("cls");
                break;
            case 2:
            	// Display data pada menu 2
            	selectRow(data, numRows);
            	getchar();
            	printf("\n\nPress enter to continue...");
            	getchar();
				system("cls");
				break;
            case 3:
            	// Display data pada menu 3
                sortBy(data, numRows);
                getchar();
                printf("\n\nPress enter to continue...");
                getchar();
                system("cls");
                break;
            case 4:
            	// Display data pada menu 4
                printf("File name: ");
                scanf("%s", filename);
                exportData(data, numRows, filename);
                getchar();
                printf("\n\nPress enter to continue...");
                getchar();
                system("cls");
                break;
            case 5:
            	// Display data pada menu 5
            	system ("cls");
				printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n\n"); 
        }
    } 
	while (choice != 5); // validasi input

    return 0;
}

//function untuk display data pada menu 1
void displayData(struct Property data[10001], int numRows, int numDisplayRows) 
{
	int displayRows = (numRows < numDisplayRows) ? numRows : numDisplayRows;
    printf("--------------------------------------------------------------------------------------------------------------------\n");
    printf("|Location                  |City 	    |Price       |Rooms |Bathroom    |Carpark     |Type        |Furnish    |\n");
    printf("--------------------------------------------------------------------------------------------------------------------\n");

    
    for (int i = 0; i < displayRows; i++) 
	{
        printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
               data[i].location,
               data[i].city,
               data[i].price,
               data[i].rooms,
               data[i].bathroom,
               data[i].carpark,
               data[i].type,
               data[i].furnish);
    }
    printf("--------------------------------------------------------------------------------------------------------------------\n");
}

//Function untuk display data pada menu 2 dengan metode searching
void selectRow(struct Property data[10001], int numRows) 
{
    char column[10001];
    char query[10001];
    int found = 0;
    int i = 0;

    do
	{
		printf("Choose column [Location|City|Price|Rooms|Bathroom|Carpark|Type|Furnish]: ");
    	scanf("%s", column);
	}
	while (strcmpi(column, "Location") != 0 && strcmpi(column, "City") != 0 && strcmpi(column, "Price") != 0 && strcmpi(column, "Rooms") != 0 && strcmpi(column, "Bathroom") != 0 && strcmpi(column, "Carpark") != 0 && strcmpi(column, "Type") != 0 && strcmpi(column, "Furnish") != 0);

	if (strcmpi(column, "Location") == 0 || strcmpi(column, "City") == 0 || strcmpi(column, "Price") == 0 || strcmpi(column, "Rooms") == 0 || strcmpi(column, "Bathroom") == 0 || strcmpi(column, "Carpark") == 0 || strcmpi(column, "Type") == 0 || strcmpi(column, "Furnish") == 0)
	{
		printf("What data do you want to find? ");
    	scanf("%s", query);
	}
    
    if (strcmpi(column, "Location") == 0)
    {
    	while (i < numRows)
    	{
    		if(strcmpi(data[i].location, query) == 0)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "City") == 0)
    {
    	while (i < numRows)
    	{
    		if(strcmpi(data[i].city, query) == 0)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "Price") == 0)
    {
    	while (i < numRows)
    	{
    		if(data[i].price == query)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "Rooms"))
    {
    	while (i < numRows)
    	{
    		if(data[i].rooms == query)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "Bathroom"))
    {
    	while (i < numRows)
    	{
    		if(data[i].bathroom == query)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "Carpark"))
    {
    	while (i < numRows)
    	{
    		if(data[i].carpark == query)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "Type") == 0)
    {
    	while (i < numRows)
    	{
    		if(strcmpi(data[i].type, query) == 0)
    		{
    			found++;
			}
			i++;
		}
	}
	else if (strcmpi(column, "Furnish") == 0)
    {
    	while (i < numRows)
    	{
    		if(strcmpi(data[i].furnish, query) == 0)
    		{
    			found++;
			}
			i++;
		}
	}
    
    if (found == 0) 
	{
        printf("Data not found!\n");
    }
    else if (found != 0)
    {
    	printf("Data found. Detail of data:\n");
    	printf("--------------------------------------------------------------------------------------------------------------------\n");
		printf("|Location                  |City 	    |Price       |Rooms |Bathroom    |Carpark     |Type        |Furnish    |\n");
    	printf("--------------------------------------------------------------------------------------------------------------------\n");
	}
	
	for (int i = 0; i < numRows; i++) 
	{
		if (strcmpi(column, "Location") == 0 && strcmpi(data[i].location, query) == 0) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "City") == 0 && strcmpi(data[i].city, query) == 0) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "Price") == 0 && data[i].price == query) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "Rooms") == 0 && data[i].rooms == query) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "Bathroom") == 0 && data[i].bathroom == query) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "Carpark") == 0 && data[i].carpark == query) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "Type") == 0 && strcmpi(data[i].type, query) == 0) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	    else if (strcmpi(column, "Furnish") == 0 && strcmpi(data[i].furnish, query) == 0) 
		{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
	                data[i].location,
	                data[i].city,
	                data[i].price,
	                data[i].rooms,
	                data[i].bathroom,
	                data[i].carpark,
	                data[i].type,
	                data[i].furnish);
	    }
	}
	if (found != 0)
	{
		printf("--------------------------------------------------------------------------------------------------------------------\n");

	}

}

//Function untuk sorting (Heapsort) pada menu 3
void heapify(struct Property data[10001], int n, int i, char column[], char order[]) 
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
	
	if (strcmpi(column, "Location") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && strcmp(data[left].location,data[largest].location) > 0) 
		{  
            largest = left;
        }
        if (right < n && strcmp(data[right].location,data[largest].location) > 0) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Location") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && strcmp(data[left].location, data[largest].location) < 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].location, data[largest].location) < 0) 
		{
            largest = right;
        }
    } 
    else if (strcmpi(column, "City") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && strcmp(data[left].city, data[largest].city) > 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].city, data[largest].city) > 0) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "City") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && strcmp(data[left].city, data[largest].city) < 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].city, data[largest].city) < 0) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Price") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && data[left].price > data[largest].price) 
		{
            largest = left;
        }
        if (right < n && data[right].price > data[largest].price) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Price") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && data[left].price < data[largest].price) 
		{
            largest = left;
        }
        if (right < n && data[right].price < data[largest].price) 
		{
            largest = right;
        }
    }
	else if (strcmpi(column, "Rooms") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && data[left].rooms > data[largest].rooms) 
		{
            largest = left;
        }
        if (right < n && data[right].rooms > data[largest].rooms) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Rooms") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && data[left].rooms < data[largest].rooms) 
		{
            largest = left;
        }
        if (right < n && data[right].rooms < data[largest].rooms) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Bathroom") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && data[left].bathroom > data[largest].bathroom) 
		{
            largest = left;
        }
        if (right < n && data[right].bathroom > data[largest].bathroom) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Bathroom") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && data[left].bathroom < data[largest].bathroom) 
		{
            largest = left;
        }
        if (right < n && data[right].bathroom < data[largest].bathroom) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Carpark") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && data[left].carpark > data[largest].carpark) 
		{
            largest = left;
        }
        if (right < n && data[right].carpark > data[largest].carpark) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Carpark") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && data[left].carpark < data[largest].carpark) 
		{
            largest = left;
        }
        if (right < n && data[right].carpark < data[largest].carpark) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Type") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && strcmp(data[left].type, data[largest].type) > 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].type, data[largest].type) > 0) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Type") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && strcmp(data[left].type, data[largest].type) < 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].type, data[largest].type) < 0) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Furnish") == 0 && strcmpi(order, "asc") == 0) 
	{
        if (left < n && strcmp(data[left].furnish, data[largest].furnish) > 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].furnish, data[largest].furnish) > 0) 
		{
            largest = right;
        }
    }
    else if (strcmpi(column, "Furnish") == 0 && strcmpi(order, "dsc") == 0) 
	{
        if (left < n && strcmp(data[left].furnish, data[largest].furnish) < 0) 
		{
            largest = left;
        }
        if (right < n && strcmp(data[right].furnish, data[largest].furnish) < 0) 
		{
            largest = right;
        }
    }

    if (largest != i) 
	{
        swap(&data[i], &data[largest]);

        heapify(data, n, largest, column, order);
    }
}

//Function untuk sorting (HeapSort) pada menu 3
void heapSort(struct Property data[10001], int n, char column[], char order[]) 
{
	int i;
    for (i = n / 2 - 1; i >= 0; i--) 
	{
        heapify(data, n, i, column, order);
    }

    for (i = n - 1; i > 0; i--) 
	{
        swap(&data[0], &data[i]);
        heapify(data, i, 0, column, order);
    }
}

//Function untuk mwnukar value
void swap(struct Property *prop1, struct Property *prop2) 
{
    struct Property temp = *prop1;
    *prop1 = *prop2;
    *prop2 = temp;
}

//Function hasil sorting
void sortBy(struct Property data[10001], int numRows) 
{
    char column[10001];
    char order[10001];
	
	do
	{
		printf("Choose column [Location|City|Price|Rooms|Bathroom|Carpark|Type|Furnish]: ");
    	scanf("%s", column);
	}
	while (strcmpi(column, "Location") != 0 && strcmpi(column, "City") != 0 && strcmpi(column, "Price") != 0 && strcmpi(column, "Rooms") != 0 && strcmpi(column, "Bathroom") != 0 && strcmpi(column, "Carpark") != 0 && strcmpi(column, "Type") != 0 && strcmpi(column, "Furnish") != 0);
    
	do
	{
		printf("Sort ascending or descending [asc|dsc]? ");
    	scanf("%s", order);
	}
	while (strcmpi(order, "asc") != 0 && strcmpi(order, "dsc") != 0);
	
	heapSort(data, numRows, column, order);

    // Display the first 10 data after sorting
    printf("Data found. Detail of data:\n");
    printf("--------------------------------------------------------------------------------------------------------------------\n");
	printf("|Location                  |City 	    |Price       |Rooms |Bathroom    |Carpark     |Type        |Furnish    |\n");
   	printf("--------------------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < 10 && i < numRows; i++) 
	{
	    	printf("|%-25s |%-15s |%-11d |%-5d |%-11d |%-11d |%-11s |%-11s|\n",
               data[i]. location,
               data[i].city,
               data[i].price,
               data[i].rooms,
               data[i].bathroom,
               data[i].carpark,
               data[i].type,
               data[i].furnish);
    }
    printf("--------------------------------------------------------------------------------------------------------------------\n");

}

//Function untuk mengexport data
void exportData(struct Property data[10001], int numRows, char filename[]) 
{
    FILE *file = fopen(strcat(filename, ".csv"), "w");
    
    if (file == NULL) 
	{
        printf("Error opening file.\n");
        return;
    }

    fprintf(file, "Location                     City 		  Price       Rooms Bathroom    Carpark     Type        Furnish\n");
    for (int i = 0; i < numRows; i++) 
	{
        fprintf(file, "%-28s %-20s %-11d %-5d %-11d %-11d %-11s %s\n",
                data[i].location,
                data[i].city,
                data[i].price,
                data[i].rooms,
                data[i].bathroom,
                data[i].carpark,
                data[i].type,
                data[i].furnish);
    }

    fclose(file);
    printf("Data successfully written to file %s!\n", filename);
}
