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

int isAllDigit(char *str) {
    // ตรวจสอบว่าสตริงประกอบด้วยตัวเลขทั้งหมดหรือไม่
    while (*str != '\0') { // วนลูปจนกว่าจะเจอ '\0' (จุดสิ้นสุดของสตริง)
        if (*str < '0' || *str > '9') return 0; // ถ้าพบตัวอักษรที่ไม่ใช่ตัวเลข ให้คืนค่า 0
        str++; // ไปยังตัวอักษรถัดไป
    }
    return 1; // ถ้าตัวอักษรทั้งหมดเป็นตัวเลข คืนค่า 1
}

void getinput(int *numbers) {
    // รับค่าจากผู้ใช้และตรวจสอบว่าเป็นตัวเลขหรือไม่
    char temp[10]; // ตัวแปรชั่วคราวสำหรับเก็บสตริง
    scanf(" %s", temp); // รับอินพุตจากผู้ใช้ในรูปแบบสตริง

    if (isAllDigit(temp)) // ตรวจสอบว่าสตริงเป็นตัวเลขทั้งหมดหรือไม่ โดยการเรียกใช้ฟังก์ชันisALLDigit
        *numbers = atoi(temp); // แปลงสตริงเป็นจำนวนเต็มและเก็บในตัวแปร numbers
    else 
        *numbers = 9; // ถ้าไม่ใช่ตัวเลขทั้งหมด ให้กำหนดค่าเริ่มต้นเป็น 9
}

char* strupr_custom (char* s){
    for (int i = 0; i < strlen(s);++i){
        //เงื่อนไขเช็คว่าarray s index ที่ i เป็นตัวอักษรพิมพ์เล็กหรือไม่
        if(s[i]>= 'a' && s[i] <= 'z') {
            s[i] += 'A' - 'a'; //เปลี่ยนตัวอักษรพิมพ์เล็กเป็นพิมพ์ใหญ่โดยเพิ่มส่วนต่าง ASCII (ผลต่างของ 'A' เเละ 'a')
    }
    }
    return s;//คืนค่าตัวชี้ไปยังสตริงที่ถูกแปลงเเล้ว
}
// ฟังก์ชันนี้ใช้สำหรับอัปเดตไฟล์สินค้า
void updatefile() {
    FILE *fptr = fopen(filename, "w+");  // เปิดไฟล์ในโหมดการอ่านและเขียน
    if (fptr == NULL) {  // ถ้าไม่สามารถเปิดไฟล์ได้
        printf("Error opening file for writing.\n");  // แสดงข้อความผิดพลาด
        return;  // ออกจากฟังก์ชัน
    }
    // วนลูปเพื่อเขียนข้อมูลสินค้าลงไฟล์
    for (size_t i = 0; i < size; i++) {
        // เขียนข้อมูลสินค้า: ชื่อสินค้า, ราคา, และจำนวน
        fprintf(fptr, "%s %d %d\n", items[i].product, items[i].price, items[i].quantity);
    }
    fclose(fptr);  // ปิดไฟล์หลังจากเขียนข้อมูลเสร็จ
}

// ฟังก์ชันนี้ใช้สำหรับดึงข้อมูลวันที่และเวลาในรูปแบบที่ต้องการ
void get_timestamp(char *date, size_t date_size, char *time_str, size_t time_size) {
    time_t now = time(NULL);  // รับเวลาปัจจุบัน
    struct tm *t = localtime(&now);  // แปลงเวลาปัจจุบันเป็นเวลาท้องถิ่น

    // จัดรูปแบบวันที่เป็น YYYY-MM-DD
    strftime(date, date_size, "%Y-%m-%d", t);  
    // จัดรูปแบบเวลาเป็น HH:MM:SS
    strftime(time_str, time_size, "%H:%M:%S", t);  
}


// Update stock history (currently a placeholder)
// ฟังก์ชันนี้ใช้สำหรับบันทึกประวัติการดำเนินการ (การขาย, การสต็อกสินค้า, การเพิ่ม, การลบ)
void update_history(int command, char *product, int amount, int price) {
    // คำอธิบายของคำสั่งที่ใช้ในประวัติการดำเนินการ
    char *commandlist[4] = { "Sell", "Restock", "Add", "Remove" };
    
    // เปิดไฟล์ history เพื่อเพิ่มข้อมูลการดำเนินการใหม่
    FILE *hisptr = fopen(history, "a");
    if (hisptr == NULL) {  // ถ้าไม่สามารถเปิดไฟล์ได้
        printf("Error: can't update history.\n");  // แสดงข้อความผิดพลาด
        return;  // ออกจากฟังก์ชัน
    }

    // ตัวแปรสำหรับเก็บวันที่และเวลา
    char date[11], time_str[9];
    get_timestamp(date, sizeof(date), time_str, sizeof(time_str));  // รับข้อมูลวันที่และเวลา

    // เขียนข้อมูลการดำเนินการลงในไฟล์ประวัติ
    fprintf(hisptr, "%s %s Quantity: %d Price: %d Date: %s Time: %s\n",
            commandlist[command], product, amount, price, date, time_str);
    
    fclose(hisptr);  // ปิดไฟล์หลังจากเขียนข้อมูลเสร็จ
    updatefile();  // อัปเดตข้อมูลสินค้าในไฟล์หลังจากบันทึกประวัติ
}

// View stock history (currently a placeholder)
// ฟังก์ชันนี้ใช้สำหรับแสดงประวัติการดำเนินการและยอดขาย
void view_history() {
    // เปิดไฟล์ประวัติการดำเนินการ (history.txt) สำหรับการอ่าน
    FILE *hisptr = fopen("history.txt", "r");
    if (hisptr == NULL) {  // ถ้าไม่สามารถเปิดไฟล์ได้
        printf("No history found or error\n");  // แสดงข้อความผิดพลาด
        return;  // ออกจากฟังก์ชัน
    }

    // รับวันที่ปัจจุบันเพื่อนำมาเปรียบเทียบกับวันที่ในประวัติ
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int current_year = t->tm_year + 1900;  // ปีปัจจุบัน
    int current_month = t->tm_mon + 1;    // เดือนปัจจุบัน
    int current_day = t->tm_mday;         // วันปัจจุบัน

    // พิมพ์หัวตาราง
    printf("--------------------------------------------------------------------------\n");
    printf("| %-10s | %-10s | %-10s | %-5s | %-10s | %-10s |\n", "Action", "Product", "Quantity", "Price", "Date", "Time");
    printf("--------------------------------------------------------------------------\n");

    // ตัวแปรสำหรับเก็บข้อมูลที่อ่านจากไฟล์
    char action[20], product[20], time_str[9];
    int quantity, price, year, month, day;
    int income = 0, month_income = 0, day_income = 0;  // ตัวแปรสำหรับเก็บรายได้รวม

    // อ่านข้อมูลจากไฟล์ประวัติทีละบรรทัด
    while (fscanf(hisptr, "%s %s Quantity: %d Price: %d Date: %d-%d-%d Time: %8s", 
                  action, product, &quantity, &price, &year, &month, &day, time_str) != EOF) {

        // แสดงข้อมูลในรูปแบบตาราง
        printf("| %-10s | %-10s | %-10d | %-5d | %04d-%02d-%02d | %-10s |\n", 
               action, product, quantity, price, year, month, day, time_str);

        // ถ้าการกระทำคือการขาย (Sell)
        if (strcmp(action, "Sell") == 0) {
            int transaction_income = quantity * price;  // คำนวณรายได้จากการขาย
            income += transaction_income;  // เพิ่มรายได้รวม

            // ถ้าเป็นการขายในเดือนหรือวันที่ตรงกับปัจจุบัน
            if (year == current_year && month == current_month) {
                month_income += transaction_income;  // เพิ่มรายได้ในเดือนนี้
                if (day == current_day) {
                    day_income += transaction_income;  // เพิ่มรายได้ในวันนี้
                }
            }
        }
    }

    // พิมพ์ข้อมูลรายได้รวม
    printf("--------------------------------------------------------------------------\n");
    printf("\nTotal Income: %d Baht", income);  // รายได้รวมทั้งหมด
    printf("\nIncome This Month: %d Baht", month_income);  // รายได้ในเดือนนี้
    printf("\nIncome Today: %d Baht\n", day_income);  // รายได้ในวันนี้

    fclose(hisptr);  // ปิดไฟล์หลังจากการอ่านเสร็จ
}



// Print the whole stock
void printstock() {  
    // ฟังก์ชันนี้ใช้แสดงสินค้าทั้งหมดในคลัง พร้อมทั้งราคาและจำนวนคงเหลือ  
    char x[2] = ".";   
    printf("\nCurrent Stock:\n\n");  // แสดงข้อความหัวข้อคลังสินค้า  
    printf("---------------------------------------------------------------\n");  
    printf("| %-23s | %-20s | %-10s |\n", "Products", "Prices (baht)", "Left");  
    // แสดงหัวตาราง โดยจัดข้อความให้เป็นระเบียบ (23 ช่องสำหรับสินค้า, 20 ช่องสำหรับราคา, 10 ช่องสำหรับจำนวน)  
    printf("---------------------------------------------------------------\n");  

    for (size_t i = 0; i < size; i++) {    
        if (items[i].quantity != 0) {  
            // ถ้าสินค้าคงเหลือ  
            printf("| %zu) %-20s | %-20d | %-10d |\n", i + 1, items[i].product, items[i].price, items[i].quantity);  
            // แสดงสินค้าในรูปแบบลำดับที่, ชื่อสินค้า, ราคา และจำนวนคงเหลือ  
            printf("---------------------------------------------------------------\n");  
        } else {  
            // กรณีสินค้าหมด  
            printf("| %s is out of stock%-37s |\n", items[i].product, x);  
            // แสดงข้อความว่าสินค้านั้นหมด  
            printf("---------------------------------------------------------------\n");  
        }  
    }  
    printf("\n"); 
}  
void merge(item arr[], int left, int mid, int right) {  
    // ฟังก์ชันนี้ทำการรวม arrayสองส่วนที่แยกออกมาหลังการแบ่งจาก mergeSort ให้เป็นส่วนเดียวกัน  

    int i, j, k;  // ตัวแปรตัวชี้ตำแหน่งในแต่ละarray  
    int n1 = mid - left + 1;  // ความยาวของarrayซ้าย  
    int n2 = right - mid;  // ความยาวของarrayขวา  

    item *L = (item *)malloc(n1 * sizeof(item));  // สร้างarrayชั่วคราวสำหรับarrayทางซ้าย  (มีการจองหน่วยความจำ)
    item *R = (item *)malloc(n2 * sizeof(item));  // สร้างarrayชั่วคราวสำหรับarrayทางขวา   (มีการจองหน่วยความจำ)

    for (i = 0; i < n1; i++) {  
        L[i] = arr[left + i];  // คัดลอกข้อมูลจากarrayหลัก (arr) ไปยังarrayซ้าย (L)  
    }  
    for (j = 0; j < n2; j++) {  
        R[j] = arr[mid + 1 + j];  // คัดลอกข้อมูลจากarrayหลัก (arr) ไปยังarrayขวา (R)  
    }  

    i = 0;  // ตัวชี้ตำแหน่งในarrayซ้าย
    j = 0;  // ตัวชี้ตำแหน่งในarrayขวา  
    k = left;  // ตัวชี้ตำแหน่งในarrayหลัก  

    while (i < n1 && j < n2) {  
        // วนลูปจนกว่าข้อมูลในarrayซ้ายหรือขวาจะหมด  
        if (strcmp(L[i].product, R[j].product) <= 0) {  
            // เปรียบเทียบชื่อสินค้า (เรียงลำดับตามตัวอักษร) arrayทางซ้ายมาก่อนหรือเท่ากัน  
            arr[k] = L[i];  // ใส่ค่าจากarrayซ้ายลงในarrayหลัก  
            i++;  // ขยับตำแหน่งตัวชี้ในarrayซ้าย  
        } else {  
            arr[k] = R[j];  // ใส่ค่าจากขวาลงในarrayหลัก  
            j++;  // ขยับตำแหน่งตัวชี้ในarrayขวา  
        }  
        k++;  // ขยับตำแหน่งตัวชี้ในarrayหลัก  
    }  

    while (i < n1) {  
        // ถ้ายังเหลือค่าที่ไม่ได้ใส่ในarrayซ้าย  
        arr[k] = L[i];  // ใส่ค่าที่เหลือในarrayซ้ายลงในarrayหลัก  
        i++;  
        k++;  
    }  

    while (j < n2) {  
        // ถ้ายังเหลือค่าที่ไม่ได้ใส่ในarrayขวา  
        arr[k] = R[j];  // ใส่ค่าที่เหลือในarrayขวาลงในarrayหลัก  
        j++;  
        k++;  
    }  

    free(L);  // คืนหน่วยความจำที่ถูกใช้โดยarrayซ้าย  
    free(R);  // คืนหน่วยความจำที่ถูกใช้โดยarrayขวา  
}  

void mergeSort(item arr[], int left, int right) {
    if (left < right) {
        //left<right เป็นจริง
        int mid = left + (right - left) / 2;
        //เเบ่งarrayเป็นสองส่วน
        mergeSort(arr, left, mid);// เรียกใช้ฟังก์ชันmergeSortโดยเปลี่ยนพารามิเตอร์ 
        mergeSort(arr, mid + 1, right);// เรียกใช้ฟังก์ชันmergeSortโดยเปลี่ยนพารามิเตอร์

        merge(arr, left, mid, right);// เรียกใช้ฟังก์ชั่นmerge
    }
}

// Find an item in array 
int findmy(char *find, size_t size) {
    strupr_custom(find);  // เรียกใช้ฟังกชั่นstrupr_custom เพื่อเปลี่ยนstring find
    int i = 0, m;  //  i เป็นจุดเริ่มต้นของช่วงการค้นหา , m เป็นค่ากลาง
    int j = size;  // j เป็นจุดสิ้นสุดของช่วงการค้นหา

    while (i < j) {  // วนลูปจนกว่าช่วงการค้นหาจะหมด
        m = (i + j) / 2;  // คำนวณค่ากลางของช่วง
        if (strcmp(find, items[m].product) == 0) {
            // ถ้าสินค้าที่ค้นหาตรงกับชื่อสินค้าในตำแหน่ง m
            return m;  // คืนค่าตำแหน่งของสินค้าในอาร์เรย์
        } else if (strcmp(find, items[m].product) > 0) {
            // ถ้าสินค้าที่ค้นหามากกว่า (ตามลำดับอักษร) สินค้าในตำแหน่ง m
            i = m + 1;  // ปรับจุดเริ่มต้น (i) ให้เลื่อนไปหลัง m (กำหนดให้จุดเริ่มต้น(i)ที่ตำเเหน่ง m+1)
        } else {
            // ถ้าสินค้าที่ค้นหาน้อยกว่า (ตามลำดับอักษร) สินค้าในตำแหน่ง m
            j = m;  // ปรับจุดสิ้นสุด (j) ให้เลื่อนมาตรงกับ m (กำหนดให้จุดสิ้นสุด(j)เท่ากับค่ากลาง)
        }
    }

    return -1;  // ถ้าหาไม่พบ คืนค่า -1
}

// add new items to stock
void additem() {
    char product[100]; // ประกาศตัวแปรเก็บชื่อสินค้า
    int price, quantity; // ประกาศตัวแปรเก็บราคาสินค้าและจำนวนสินค้า

    printf("\nEnter your product name you want to add: ");
    scanf("%s", product); // รับชื่อสินค้าที่ต้องการเพิ่ม

    int i = findmy(product, size); // ตรวจสอบว่าสินค้านี้มีอยู่ในสต็อกแล้วหรือไม่
    if (i == -1) { // ถ้าสินค้าไม่มีอยู่ในสต็อก
        item *temp = (item*)realloc(items, sizeof(item) * (size + 1)); // จองหน่วยความจำสำหรับสินค้าใหม่
        if (temp == NULL) { // checkว่าการจองหน่วยความจำสำเร็จหรือไม่
            printf("Memory allocation failed!\n");
            exit(1); // ออกจากโปรแกรม
        }
        items = temp; // อัปเดตตัวชี้ให้ชี้ไปยังหน่วยความจำใหม่
        
        while (1) { // วนลูปจนกว่าจะได้รับราคาที่ถูกต้อง
            printf("Enter price: ");
            scanf("%d", &price); // รับราคาสินค้า
            if (price <= 0) { // // ถ้าราคาสินค้าไม่ถูกต้อง (> 0)
                printf("Please enter a positive number.\n"); // แจ้งให้ใส่ค่าใหม่
                continue;//เข้าสู่ลูปต่อไป
            } else break; // ถ้าราคาถูกต้อง ให้ออกจากลูป
        }

        while (1) { // วนลูปจนกว่าจะได้รับจำนวนที่ถูกต้อง
            printf("Enter quantity: ");
            scanf("%d", &quantity); // รับจำนวนสินค้า
            if (quantity <= 0) { // ถ้าจำนวนสินค้าไม่ถูกต้อง (> 0)
                printf("Please enter a positive number.\n"); // แจ้งให้ผู้ใช้กรอกใส่ค่าใหม่
                continue;//เข้าสู่ลูปต่อไป
            } else break; // ถ้าจำนวนถูกต้อง ให้ออกจากลูป
        }

        // จัดสรรหน่วยความจำสำหรับชื่อสินค้าใหม่
        items[size].product = (char*)malloc(strlen(product) + 1); 
        if (items[size].product == NULL) { // checkว่าการจองหน่วยความจำสำเร็จหรือไม่
            printf("Memory allocation failed!\n");
            exit(1); // ออกจากโปรแกรม
        }

        // คัดลอกชื่อสินค้าไปยังหน่วยความจำใหม่
        strcpy(items[size].product, product); 
        items[size].price = price; // กำหนดราคาสินค้า
        items[size++].quantity = quantity; // กำหนดจำนวนสินค้า และเพิ่มขนาดสต็อก
        
        printf("Item successfully added.\n\n"); // บอกผู้ใช้ว่า "Item successfully added."

        mergeSort(items, 0, size - 1); // จัดเรียงสินค้าใหม่ในสต็อก
        update_history(2, product, quantity, price); // เรียกใช้ฟังก์ชั่นupdate_historyเพื่ออัปเดตข้อมูลลงในไฟล์
    } 
    else {
        printf("\nItem already in stock.\n"); // ถ้าสินค้ามีอยู่แล้วในสต็อก ให้บอกผู้ใช้ว่า"Item already in stock."
    }
}

// remove item from stock
void removeitem(char *temp) {
    char put[100]; // ตัวแปรเก็บชื่อสินค้าที่จะลบ

    // ตรวจสอบว่ามีการส่งชื่อสินค้าหรือไม่
    if (strcmp(temp, "-") == 0) { 
        printf("\nWhich item do you want to remove.\n");
        printstock(); // ฟังก์ชันแสดงรายการสินค้าในสต็อก
        printf("\nPlease enter the item name: ");
        scanf("%s", put); // รับชื่อสินค้าที่ต้องการลบจากผู้ใช้
    } else {
        strcpy(put, temp); // ใช้ชื่อสินค้าจากพารามิเตอร์ที่ส่งมา
    }

    int index = findmy(put, size); // ฟังก์ชันค้นหาตำแหน่งของสินค้าที่ต้องการลบ
    if (index == -1) { // ถ้าไม่พบสินค้าในสต็อก
        printf("\nItem not found.\n"); // แจ้งว่าหาสินค้าไม่เจอ
        return; // ออกจากฟังก์ชัน
    }

    free(items[index].product); // คืนค่าหน่วยความจำที่จองสำหรับชื่อสินค้า
    for (size_t i = index; i < size - 1; i++) { // เลื่อนข้อมูลในสต็อกให้แทนที่ตำแหน่งสินค้าที่ลบ
        items[i] = items[i + 1];
    }
    size--; // ลดขนาดของสต็อกลง

    // ปรับขนาดของหน่วยความจำให้เหมาะสมกับจำนวนสินค้าในปัจจุบัน
    item *temp_ptr = (item*)realloc(items, sizeof(item) * size); 
    if (size == 0 || temp_ptr != NULL) { // หากสต็อกว่างหรือการปรับหน่วยความจำสำเร็จ
        items = temp_ptr; // อัปเดตตัวชี้ไปยังสต็อกใหม่
    }

    printf("Successfully removed item.\n\n"); // แจ้งว่าลบสินค้าเรียบร้อยแล้ว
    update_history(3, put, 0, 0); // เรียกใช่ฟังก์ชันอัปเดตข้อมูลในไฟล์โดยเป็นการลบสินค้า
}

// Restock or sell items
void stocking(int command) {
    char put[15]; // ประกาศตัวแปรที่เก็บชื่อสินค้าที่ต้องการขายหรือเติมสต็อก
    int a; // จำนวนสินค้าที่ต้องการขายหรือเติม
    char *commandlist[2] = {"sell", "restock"}; // คำสั่ง (ขายหรือเติมสต็อก)

    // รับชื่อสินค้าที่ต้องการขายหรือเติม
    printf("\nWhich item do you want to %s?\n", commandlist[command]);
    printstock(); // ฟังก์ชันแสดงรายการสินค้าในสต็อก
    printf("\nPlease enter the item name: ");
    scanf("%s", put); // รับชื่อสินค้า

    int found = findmy(put, size); // ฟังก์ชันค้นหาสินค้าในสต็อก
    if (found == -1) { // ถ้าไม่พบสินค้า
        printf("Item not found.\n\n");
        return; // ออกจากฟังก์ชัน
    }

    // ตรวจสอบว่ามีสินค้าคงเหลือหรือไม่ (กรณีขาย)
    if (items[found].quantity == 0 && command == 0) {
        printf("Item is out of stock.\n"); // แจ้งว่าสินค้าหมด
        return;
    }

    // วนลูปรับจำนวนสินค้าที่ต้องการขายหรือเติม
    while (1) {
        printf("How many: ");
        scanf("%d", &a); // รับจำนวนสินค้า
        if (a <= 0) { // ตรวจสอบว่าจำนวนต้องเป็นค่าบวก
            printf("Please enter a positive number.\n");
            continue;
        }

        if (command == 0) { // กรณีขายสินค้า
            a *= -1; // แปลงค่าเป็นลบเพื่อลดจำนวนสินค้า
            if (items[found].quantity + a < 0) { // ตรวจสอบว่าจำนวนที่ขายมากกว่าจำนวนที่มี
                printf("Can only sell %d pieces.\n", items[found].quantity);
                printf("Please enter properly.\n");
                continue;
            }
        }

        // อัปเดตจำนวนสินค้าในสต็อก
        items[found].quantity += a;
        printf("Your %s now has %d pieces.\n", items[found].product, items[found].quantity);
        printf("The item has been %sed.\n\n", commandlist[command]); // แจ้งสถานะว่าทำรายการสำเร็จ

        // ฟังก์ชันอัปเดตข้อมูลการขายหรือเติมสต็อก
        update_history(command, put, abs(a), items[found].price);
        break; // ออกจากลูปเมื่อทำรายการสำเร็จ
    }
}

int main() {
    // เปิดไฟล์เพื่ออ่านข้อมูลสินค้า
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL) { // ตรวจสอบว่าการเปิดไฟล์สำเร็จหรือไม่
        printf("Your stock is empty!\n"); // แจ้งว่าสต็อกว่างเปล่า
    } else {
        int price, quantity; // ตัวแปรเก็บราคาสินค้าและจำนวน
        char product[100]; // ตัวแปรเก็บชื่อสินค้า
        
        // อ่านข้อมูลจากไฟล์และเพิ่มลงในสต็อก
        while (fscanf(fptr, "%s %d %d", product, &price, &quantity) != EOF) {
            // จัดสรรหน่วยความจำเพิ่มสำหรับรายการสินค้าใหม่
            item *temp = (item*)realloc(items, sizeof(item) * (size + 1));
            if (temp == NULL) { // ตรวจสอบการจัดสรรหน่วยความจำ
                printf("Memory allocation failed!\n");
                exit(1); // ออกจากโปรแกรมหากการจัดสรรล้มเหลว
            }
            items = temp; // อัปเดตตัวชี้ไปยังรายการสินค้าใหม่

            // จัดสรรหน่วยความจำสำหรับชื่อสินค้า
            items[size].product = (char*)malloc(strlen(product) + 1);
            if (items[size].product == NULL) { // ตรวจสอบการจัดสรรหน่วยความจำ
                printf("Memory allocation failed!\n");
                exit(1); // ออกจากโปรแกรมหากการจองล้มเหลว
            }
            
            // คัดลอกชื่อสินค้าและแปลงเป็นตัวอักษรพิมพ์ใหญ่ทั้งหมด
            strcpy(items[size].product, strupr_custom(product));
            items[size].price = price; // กำหนดราคาสินค้า
            items[size++].quantity = quantity; // กำหนดจำนวนสินค้าและเพิ่มขนาดสต็อก
        }

        // จัดเรียงข้อมูลสินค้าในสต็อก
        mergeSort(items, 0, size - 1); // เรียงข้อมูลให้แน่ใจว่ารายการอยู่ในลำดับ
    }

    // ปิดไฟล์หลังจากการอ่านข้อมูลเสร็จสิ้น
    fclose(fptr);

    // Main loop
    int order;
    do {
        printstock(); // เเสดงรายการสินค้าในสด๊อก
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
        getinput(&order); //ใช้ฟังก์ชั่นgetinputเพื่อรับค่าจากผู้ใช้เพื่อเลือกเมนู 
        printf("\n----------------------------------------------------------------------------------\n");

        //ตรวจสอบค่าที่ผู้ใช้เลือกเเล้วเรียกใช้ฟังก์ชันที่เกี่ยวข้อง
        if(order == 0)	printf("\n*********************   Ending the program   *********************\n\n");
		else if(order == 1)	stocking(0);
		else if(order == 2)	stocking(1);
		else if(order == 3)	additem();
		else if(order == 4)	removeitem("-");
		else if(order == 5)	view_history();
		else        printf("Please enter the correct command.\n"); // ถ้าเลือกคำสั่งไม่ถูกต้อง ให้เเสดงข้อความ"Please enter the correct command."

    } while (order != 0);

    // Free allocated memory - การคืนหน่วยความจำที่จอง
    for (size_t i = 0; i < size; i++) {
        free(items[i].product); // การคืนหน่วยความจำของสินค้าทุกตัว
    }
    free(items); // การคืนหน่วยความจำ array 'items'

    return 0; //คืนค่าเพื่อบอกว่าโปรเเกรมทำงานเสร็จสิ้น
}