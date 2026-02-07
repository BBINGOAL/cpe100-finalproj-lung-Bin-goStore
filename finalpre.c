#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
char filename[100] = "store.txt",history[100] = "history.txt";

typedef struct {
    char *product;
    int price;
    int quantity;
} item;
size_t size = 0;
item *items = NULL; // Initialize items to NULL

char* strupr_custom (char* s){
    for (int i = 0; i < strlen(s);++i){
        if(s[i]>= 'a' && s[i] <= 'z') {
            s[i] += 'A' - 'a'; 
    }
    }
    return s;
}

int isAllDigit (char *str)
{

	while (*str !=  '\0'){//the string are usually ending with \0 so we checking with it.
	
		if (*str < '0' || *str > '9') return 0; //check if the characters are not in numbers range
		str++;//move pointer to the next address
	}
	return 1;
}

void getinput(int *numbers){//recieve the address of the string 
	char temp[10];
	scanf(" %s",temp);//input string
	
	if(isAllDigit(temp))*numbers = atoi(temp);
	else *numbers = 9;
}
// Update the file to match the stock
void updatefile() {
    FILE *fptr = fopen(filename, "w+");
    if (fptr == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (size_t i = 0; i < size; i++) {
        fprintf(fptr, "%s %d %d\n", items[i].product, items[i].price, items[i].quantity);
    }
    fclose(fptr);
}
// Function to get the current timestamp

void get_timestamp(char *date, size_t date_size, char *time_str, size_t time_size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    strftime(date, date_size, "%Y-%m-%d", t);  // Format date as YYYY-MM-DD
    strftime(time_str, time_size, "%H:%M:%S", t);  // Format time as HH:MM:SS
}

// Update stock history (currently a placeholder)
void update_history(int command, char *product, int amount, int price) {
    char *commandlist[4] = { "Sell", "Restock", "Add", "Remove" };
    FILE *hisptr = fopen(history, "a");
    if (hisptr == NULL) {
        printf("Error: can't update history.\n");
        return;
    }

    char date[11], time_str[9];
    get_timestamp(date, sizeof(date), time_str, sizeof(time_str));  // Separate date and time

    fprintf(hisptr, "%s %s Quantity: %d Price: %d Date: %s Time: %s\n",
            commandlist[command], product, amount, price, date, time_str);
    fclose(hisptr);
    updatefile();//after we finish update history meaning we can update our stock file
}


// View stock history (currently a placeholder)
void view_history() {
    FILE *hisptr = fopen(history, "r");
    if (hisptr == NULL) {
        printf("No history found or error.\n");
        return;
    }

    // Get today's date for comparison
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int current_year = t->tm_year + 1900;
    int current_month = t->tm_mon + 1;
    int current_day = t->tm_mday;

    printf("--------------------------------------------------------------------------\n");
    printf("| %-10s | %-10s | %-10s | %-5s | %-10s | %-10s |\n", "Action", "Product", "Quantity", "Price", "Date", "Time");
    printf("--------------------------------------------------------------------------\n");

    char action[20], product[20], time_str[9];
    int quantity, price, year, month, day;
    int income = 0, month_income = 0, day_income = 0;

    while (fscanf(hisptr, "%s %s Quantity: %d Price: %d Date: %d-%d-%d Time: %8s", 
                  action, product, &quantity, &price, &year, &month, &day, time_str) != EOF) {

        printf("| %-10s | %-10s | %-10d | %-5d | %04d-%02d-%02d | %-10s |\n", 
               action, product, quantity, price, year, month, day, time_str);

        if (strcmp(action, "Sell") == 0) {
            int transaction_income = quantity * price;
            income += transaction_income;

            if (year == current_year && month == current_month) {
                month_income += transaction_income;
                if (day == current_day) {
                    day_income += transaction_income;
                }
            }
        }
    }

    printf("--------------------------------------------------------------------------\n");
    printf("\nTotal Income: %d Baht", income);
    printf("\nIncome This Month: %d Baht", month_income);
    printf("\nIncome Today: %d Baht\n", day_income);

    fclose(hisptr);
}



// Print the whole stock
void printstock() {
    // Print header
    char x[2]=".";
    printf("\nCurrent Stock:\n\n");
    printf("-------------------------------------------------------------------------\n");
    printf("| %-33s | %-20s | %-10s |\n", "Products", "Prices (baht)", "Left");
    printf("-------------------------------------------------------------------------\n");
    // Print each item in the stock
    for (size_t i = 0; i < size; i++) {
        if(items[i].quantity != 0){
        printf("| %zu) %-30s | %-20d | %-10d |\n", i+1,items[i].product, items[i].price, items[i].quantity);
        printf("-------------------------------------------------------------------------\n");
        }
        else{
        printf("| %s is out of stock%-37s | \n",items[i].product,x);
        printf("-------------------------------------------------------------------------\n");
        }
    }
    printf("\n");
}
void merge(item arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    item *L = (item *)malloc(n1 * sizeof(item));
    item *R = (item *)malloc(n2 * sizeof(item));

    for (i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    i = 0; 
    j = 0;
    k = left; 

    while (i < n1 && j < n2) {
        if (strcmp(L[i].product, R[j].product) <= 0) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSort(item arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

// Find an item in array
int findmy(char *find,size_t size){
	strupr_custom(find);
	int i = 0,m;
	int j = size;
	while(i<j){
		m = (i+j) / 2;
		if (strcmp(find,items[m].product) == 0) return m;
		else if(strcmp(find,items[m].product) >0) i = m+1;
		else j = m;
	}
	return -1;
}

// Add a new item to stock
void additem() {
    char product[100];
    int price, quantity;

    printf("\nEnter your product name you want to add: ");
    scanf("%s",product);
	
    int i = findmy(product, size);
    if (i == -1) {
        item *temp = (item*)realloc(items, sizeof(item) * (size + 1));
        if (temp == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        items = temp;
		while(1){
		
        printf("Enter price: ");
        scanf("%d", &price);
        if(price<= 0){
        	printf("Please enter a positive number.\n");
        	continue;
		}
		else break;
		}
		while(2){
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        if(quantity <= 0){
        	printf("Please enter a positive number.\n");
        	continue;
		}
		else break;
    	}
    	
        items[size].product = (char*)malloc(strlen(product) + 1);
        if (items[size].product == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        strcpy(items[size].product, product);
        items[size].price = price;
        items[size++].quantity = quantity;
        printf("Item successfully added.\n\n");
        mergeSort(items ,0 ,size-1);
        update_history(2,product,quantity,price);
    } 
	else printf("\nItem already in stock.\n");
}

// Remove an item from stock
void removeitem(char *temp) {
    char put[100];
    if (strcmp(temp, "-") == 0) {
    	printf("\nWhich item do you want to remove.\n");
    	printstock();
    	printf("\nPlease enter the item name: ");
        scanf("%s", put);
    } else {
        strcpy(put, temp);
    }

    int index = findmy(put, size);
    if (index == -1) {
        printf("\nItem not found.\n");
        return;
    }

    free(items[index].product);
    for (size_t i = index; i < size - 1; i++) {
        items[i] = items[i + 1];
    }
    size--;

    item *temp_ptr = (item*)realloc(items, sizeof(item) * size);
    if (size == 0 || temp_ptr != NULL) {
        items = temp_ptr;
    }
    printf("Successfully removed item.\n\n");
    update_history(3,put,0,0);

}

// Restock or sell items
void stocking(int command) {
    char put[15];
    int a;
    char *commandlist[2] = {"sell","restock"};

    printf("\nWhich item do you want to %s?\n", commandlist[command]);
    printstock();
    printf("\nPlease enter the item name: ");
    scanf("%s", put);

    int found = findmy(put, size);
    if (found == -1) {
        printf("Item not found.\n\n");
        return;
    }
	if (items[found].quantity == 0 && command == 0){
		printf("Item is out of stocked.");
		return;
	}
    while (1) {
        printf("How many: ");
        scanf("%d", &a);
        if (a <= 0) {
            printf("Please enter a positive number.\n");
            continue;
        }
        if (command == 0) {
        	
            a *= -1;
            if (items[found].quantity + a < 0) {
                printf("Can only sell %d pieces.\n", items[found].quantity);
                printf("Please enter properly.\n");
                continue;
            }
        }
        items[found].quantity += a;
        printf("Your %s now has %d pieces.\n", items[found].product, items[found].quantity);
        // if (items[found].quantity == 0) {
        //     removeitem(items[found].product);
        // }
        printf("The item has been %sed.\n\n", commandlist[command]);
        update_history(command,put,abs(a),items[found].price);
        break;
    }

}


// Main function
int main() {
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL) {
        printf("Your stock are empty!\n");
    }
   
	else{
	int price, quantity;
    char product[100];
    // Initialize stock from file
    while (fscanf(fptr, "%s %d %d", product, &price, &quantity) != EOF) {
        item *temp = (item*)realloc(items, sizeof(item) * (size + 1));
        if (temp == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        items = temp;

        items[size].product = (char*)malloc(strlen(product) + 1);
        if (items[size].product == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        strcpy(items[size].product, strupr_custom(product));
        items[size].price = price;
        items[size++].quantity = quantity;
    }
    mergeSort(items ,0 ,size-1);//after finish getting all data we sorting the data to make sure it is sorted
	}
    fclose(fptr);

    // Main loop
    int order;
    do {
        printstock();
        printf("        ******************************************\n");
        printf("        *           PLEASE SELECT MENU           *\n");
        printf("        ******************************************\n");
        printf("        *   1. to sell items.                    *\n");
        printf("        *   2. to restock.                       *\n");
        printf("        *   3. to add items.                     *\n");
        printf("        *   4. to remove items.                  *\n");
        printf("        *   5. to check stock history.           *\n");
        printf("        *   0. to stop.                          *\n");
        printf("        ******************************************\n\n");
        printf("        Please select choice(0-5 only) : ");
        getinput(&order);
        printf("\n----------------------------------------------------------------------------------\n");

        
        if(order == 0)	printf("\n*********************   Ending the program   *********************\n\n");
		else if(order == 1)	stocking(0);
		else if(order == 2)	stocking(1);
		else if(order == 3)	additem();
		else if(order == 4)	removeitem("-");
		else if(order == 5)	view_history();
		else			printf("Please enter the correct command.\n");

    } while (order != 0);

    // Free allocated memory
    for (size_t i = 0; i < size; i++) {
        free(items[i].product);
    }
    free(items);

    return 0;
}