#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

struct Date {
    int month, day, year;
};

struct Book {
    char bookId[10];
    char title[30];
    char author[20];
    int quantity;
    int price;
    struct Date publication;
};

struct Customer {
    char id[10];
    char name[30];
    char phone[15];
    int status;
    char borrowedBooks[5][10];
    int borrowedCount;
};

struct Book books[MAX];
int bookCount = 0;

struct Customer customers[MAX];
int customerCount = 0;

void clearBuffer() {
    while (getchar() != '\n');
}

int inputInt(char message[]) {
    int value;
    int check;
    do {
        printf("%s", message);
        check = scanf("%d", &value);
        if (check == 0 || value < 0) {
            printf("Chi duoc nhap so nguyen duong. Vui long nhap lai.\n");
            clearBuffer();
        }
    } while (check == 0 || value < 0);
    clearBuffer();
    return value;
}

void inputId(char id[], char message[]) {
    int isValid = 0;
    do {
        printf("%s", message);
        fgets(id, 10, stdin);
        id[strcspn(id, "\n")] = '\0';
        isValid = 1;
        for (int i = 0; i < strlen(id); i++) {
            if (!isdigit(id[i])) {
                isValid = 0;
                break;
            }
        }
        if (!isValid || strlen(id) == 0) {
            printf("ID chi duoc nhap so nguyen duong. Vui long nhap lai.\n");
        }
    } while (!isValid);
}

int isDuplicateId(char id[]) {
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].bookId, id) == 0) {
            return 1;
        }
    }
    return 0;
}

int isDuplicateBookTitle(char title[]) {
    for (int i = 0; i < bookCount; i++) {
        if (strcasecmp(books[i].title, title) == 0) {
            return 1;
        }
    }
    return 0;
}

int isDuplicateCustomerName(char name[]) {
    for (int i = 0; i < customerCount; i++) {
        if (strcasecmp(customers[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

void saveBooksToFile() {
    FILE *f = fopen("books.txt", "w");
    if (!f) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    for (int i = 0; i < bookCount; i++) {
        fprintf(f, "%s|%s|%s|%d|%d|%d|%d|%d\n",
            books[i].bookId,
            books[i].title,
            books[i].author,
            books[i].quantity,
            books[i].price,
            books[i].publication.day,
            books[i].publication.month,
            books[i].publication.year
        );
    }
    fclose(f);
}

void loadBooksFromFile() {
    FILE *f = fopen("books.txt", "r");
    if (!f) {
        return;
    }
    struct Book b;
    while (fscanf(f, "%9[^|]|%29[^|]|%19[^|]|%d|%d|%d|%d|%d\n",
                  b.bookId,
                  b.title,
                  b.author,
                  &b.quantity,
                  &b.price,
                  &b.publication.day,
                  &b.publication.month,
                  &b.publication.year) == 8) {
        books[bookCount++] = b;
    }
    fclose(f);
}

void displayBooks() {
    if (bookCount == 0) {
        printf("Danh sach sach trong.\n");
        return;
    }
    printf("\n%-10s | %-30s | %-20s | %-8s | %-10s | %-10s\n", 
           "ID", "Tieu de", "Tac gia", "So luong", "Gia", "Ngay XB");
    printf("-------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < bookCount; i++) {
        printf("%-10s | %-30s | %-20s | %-8d | %-10d | %02d/%02d/%04d\n",
            books[i].bookId,
            books[i].title,
            books[i].author,
            books[i].quantity,
            books[i].price,
            books[i].publication.day,
            books[i].publication.month,
            books[i].publication.year
        );
    }
}

void addBook() {
    if (bookCount >= MAX) {
        printf("Khong the them sach, da day.\n");
        return;
    }

    struct Book b;

    do {
        inputId(b.bookId, "Nhap ID sach: ");
        if (isDuplicateId(b.bookId)) {
            printf("ID da ton tai, vui long nhap ID khac.\n");
        }
    } while (isDuplicateId(b.bookId));

    printf("Nhap ten sach: ");
    fgets(b.title, 30, stdin);
    b.title[strcspn(b.title, "\n")] = '\0';
    if (isDuplicateBookTitle(b.title)) {
    	printf("Ten sach da ton tai, vui long nhap ten khac.\n");
    	return; 
	}

    printf("Nhap tac gia: ");
    fgets(b.author, 20, stdin);
    b.author[strcspn(b.author, "\n")] = '\0';

    b.quantity = inputInt("Nhap so luong: ");
    b.price = inputInt("Nhap gia: ");
    printf("Nhap ngay xuat ban:\n");
    b.publication.day = inputInt("  Ngay: ");
    b.publication.month = inputInt("  Thang: ");
    b.publication.year = inputInt("  Nam: ");

    books[bookCount++] = b;
    saveBooksToFile();
    printf("Them sach thanh cong.\n");
}

void editBook() {
    char id[10];
    inputId(id, "Nhap ID sach muon sua: ");

    int found = -1;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].bookId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sach.\n");
        return;
    }

    printf("\n--- Nhap thong tin moi ---\n");
    printf("Nhap ten sach moi: ");
    fgets(books[found].title, 30, stdin);
    books[found].title[strcspn(books[found].title, "\n")] = '\0';

    printf("Nhap tac gia moi: ");
    fgets(books[found].author, 20, stdin);
    books[found].author[strcspn(books[found].author, "\n")] = '\0';

    books[found].quantity = inputInt("Nhap so luong moi: ");
    books[found].price = inputInt("Nhap gia moi: ");
    printf("Nhap ngay xuat ban moi:\n");
    books[found].publication.day = inputInt("  Ngay: ");
    books[found].publication.month = inputInt("  Thang: ");
    books[found].publication.year = inputInt("  Nam: ");

    saveBooksToFile();
    printf("Sua thong tin thanh cong.\n");
}

void deleteBook() {
    char id[10];
    inputId(id, "Nhap ID sach muon xoa: ");

    int found = -1;
    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].bookId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sach.\n");
        return;
    }

    char confirm;
    printf("Ban chac chan muon xoa sach nay? (y/n): ");
    scanf("%c", &confirm);
    clearBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = found; i < bookCount - 1; i++) {
            books[i] = books[i + 1];
        }
        bookCount--;
        saveBooksToFile();
        printf("Da xoa sach.\n");
    } else {
        printf("Huy xoa sach.\n");
    }
}

void searchBookByTitle() {
    char keyword[30];
    printf("Nhap ten sach muon tim: ");
    fgets(keyword, 30, stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    char keywordLower[30];
    strcpy(keywordLower, keyword);
    for (int i = 0; i < strlen(keywordLower); i++) {
        keywordLower[i] = tolower(keywordLower[i]);
    }

    int found = 0;
    printf("\nKet qua tim kiem:\n");
    for (int i = 0; i < bookCount; i++) {
        char titleLower[30];
        strcpy(titleLower, books[i].title);
        for (int j = 0; j < strlen(titleLower); j++) {
            titleLower[j] = tolower(titleLower[j]);
        }

        if (strstr(titleLower, keywordLower) != NULL) {
            if (!found) {
                printf("\n%-10s | %-30s | %-20s | %-8s | %-10s | %-10s\n", 
                       "ID", "Tieu de", "Tac gia", "So luong", "Gia", "Ngay XB");
                printf("-------------------------------------------------------------------------------------------------------\n");
            }
            printf("%-10s | %-30s | %-20s | %-8d | %-10d | %02d/%02d/%04d\n",
                books[i].bookId,
                books[i].title,
                books[i].author,
                books[i].quantity,
                books[i].price,
                books[i].publication.day,
                books[i].publication.month,
                books[i].publication.year
            );
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sach nao co ten chua '%s'.\n", keyword);
    }
}

void bookMenu() {
    int choice;
    do {
        printf("\n===== MENU QUAN LY SACH =====\n");
        printf("1. Hien thi danh sach sach\n");
        printf("2. Them sach\n");
        printf("3. Sua thong tin sach\n");
        printf("4. Xoa sach\n");
        printf("5. Tim kiem sach theo ten\n");
        printf("6. Sap xep sach theo gia tien\n");
        printf("0. Quay lai menu chinh\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) 
        {
            case 1:
                displayBooks();
                break;

            case 2:
                addBook();
                break;

            case 3:
                editBook();
                break;

            case 4:
                deleteBook();
                break;

            case 5:
            	searchBookByTitle();
                break;

            case 6:
                break;

            case 0:
                printf("Quay lai menu chinh.\n");
                break;

            default:
                printf("Lua chon khong hop le.\n");
                break;
        }
    } while (choice != 0);
}

void saveCustomersToFile() {
    FILE *f = fopen("customers.txt", "w");
    if (f == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }

    for (int i = 0; i < customerCount; i++) {
        fprintf(f, "%s %s %s %d %d",
                customers[i].id,
                customers[i].name,
                customers[i].phone,
                customers[i].status,
                customers[i].borrowedCount);

        for (int j = 0; j < customers[i].borrowedCount; j++) {
            fprintf(f, " %s", customers[i].borrowedBooks[j]);
        }
        fprintf(f, "\n");
    }

    fclose(f);
}

void loadCustomersFromFile() {
    FILE *f = fopen("customers.txt", "r");
    if (f == NULL) {
        return;
    }

    customerCount = 0;
    while (!feof(f)) {
        struct Customer c;
        int n;

        n = fscanf(f, "%s %s %s %d %d",
                   c.id,
                   c.name,
                   c.phone,
                   &c.status,
                   &c.borrowedCount);

        if (n != 5) break;

        for (int j = 0; j < c.borrowedCount; j++) {
            fscanf(f, "%s", c.borrowedBooks[j]);
        }

        customers[customerCount++] = c;
    }

    fclose(f);
}


void displayCustomers() {
    if (customerCount == 0) {
        printf("Danh sach khach hang trong.\n");
        return;
    }
    printf("\n%-10s | %-30s | %-15s | %-10s | %-10s\n",
           "ID", "Ten", "SDT", "Trang thai", "So sach muon");
    printf("----------------------------------------------------------------------------------------\n");
    for (int i = 0; i < customerCount; i++) {
        printf("%-10s | %-30s | %-15s | %-10s | %-10d\n",
               customers[i].id,
               customers[i].name,
               customers[i].phone,
               customers[i].status ? "Active" : "Locked",
               customers[i].borrowedCount);
    }
}

void addCustomer() {
    struct Customer c;
    inputId(c.id, "Nhap ID khach hang: ");
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].id, c.id) == 0) {
            printf("ID khach hang da ton tai!\n");
            return;
        }
    }
    printf("Nhap ten khach hang: ");
    fgets(c.name, 30, stdin);
    c.name[strcspn(c.name, "\n")] = '\0';
    if (isDuplicateCustomerName(c.name)) {
    	printf("Ten khach hang da ton tai, vui long nhap ten khac.\n");
    	return;
	}
    printf("Nhap so dien thoai: ");
    fgets(c.phone, 15, stdin);
    c.phone[strcspn(c.phone, "\n")] = '\0';
    c.status = 1;
    c.borrowedCount = 0;
    customers[customerCount++] = c;
    saveCustomersToFile();
    printf("Them khach hang thanh cong!\n");
}


void editCustomer() {
    printf("\n=== Danh sach khach hang hien tai ===\n");
    displayCustomers();

    char id[10];
    inputId(id, "Nhap ID khach hang muon sua: ");
    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].id, id) == 0) {
            printf("Nhap ten moi: ");
            fgets(customers[i].name, 30, stdin);
            customers[i].name[strcspn(customers[i].name, "\n")] = '\0';

            printf("Nhap so dien thoai moi: ");
            fgets(customers[i].phone, 15, stdin);
            customers[i].phone[strcspn(customers[i].phone, "\n")] = '\0';

            saveCustomersToFile();
            printf("Sua thong tin thanh cong!\n");

            printf("\n=== Danh sach khach hang sau khi sua ===\n");
            displayCustomers();
            return;
        }
    }
    printf("Khong tim thay khach hang!\n");
}
void toggleCustomerStatus() {
    printf("\n=== Danh sach khach hang hien tai ===\n");
    displayCustomers();

    char id[10];
    inputId(id, "Nhap ID khach hang muon khoa/mo khoa: ");

    for (int i = 0; i < customerCount; i++) {
        if (strcmp(customers[i].id, id) == 0) {
            printf("Trang thai hien tai: %s\n", customers[i].status ? "Active" : "Locked");

            char confirm;
            printf("Ban co muon thay doi trang thai khach hang nay? (y/n): ");
            scanf("%c", &confirm);
            clearBuffer();

            if (confirm == 'y' || confirm == 'Y') {
                customers[i].status = !customers[i].status;
                saveCustomersToFile();
                printf("Da thay doi trang thai thanh: %s\n", customers[i].status ? "Active" : "Locked");

                printf("\n=== Danh sach khach hang sau khi thay doi ===\n");
                displayCustomers();
            } else {
                printf("Huy thao tac khoa/mo khoa.\n");
            }
            return;
        }
    }
    printf("Khong tim thay khach hang!\n");
}

void searchCustomerByName() {
    char keyword[30];
    printf("Nhap ten khach hang muon tim: ");
    fgets(keyword, 30, stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    char keywordLower[30];
    strcpy(keywordLower, keyword);
    for (int i = 0; i < strlen(keywordLower); i++) {
        keywordLower[i] = tolower(keywordLower[i]);
    }

    int found = 0;
    for (int i = 0; i < customerCount; i++) {
        char nameLower[30];
        strcpy(nameLower, customers[i].name);
        for (int j = 0; j < strlen(nameLower); j++) {
            nameLower[j] = tolower(nameLower[j]);
        }

        if (strstr(nameLower, keywordLower) != NULL) {
            if (!found) {
                printf("\nKet qua tim kiem:\n");
                printf("%-10s | %-30s | %-15s | %-10s | %-10s\n",
                       "ID", "Ten", "SDT", "Trang thai", "So sach muon");
                printf("----------------------------------------------------------------------------------------\n");
            }
            printf("%-10s | %-30s | %-15s | %-10s | %-10d\n",
                   customers[i].id,
                   customers[i].name,
                   customers[i].phone,
                   customers[i].status ? "Active" : "Locked",
                   customers[i].borrowedCount);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay khach hang nao co ten chua '%s'.\n", keyword);
    }
}

void customerMenu() {
    int choice;
    do {
        printf("\n===== MENU QUAN LY KHACH HANG =====\n");
        printf("1. Hien thi danh sach khach hang\n");
        printf("2. Them khach hang\n");
        printf("3. Sua thong tin khach hang\n");
        printf("4. Khoa/Mo khoa khach hang\n");
        printf("5. Tim kiem khach hang theo ten\n");
        printf("6. Cho muon sach\n");
        printf("7. Tra lai sach\n");
        printf("0. Quay lai menu chinh\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        clearBuffer();
        switch (choice) {
            case 1:
				displayCustomers(); 
				break;
            case 2: 
            	addCustomer();
				break;
            case 3: 
            	editCustomer();
				break;
            case 4:
            	toggleCustomerStatus();
				break;
            case 5:
            	searchCustomerByName();
				break;
            case 6:
				break;
            case 7:
				break;
            case 0: printf("Quay lai menu chinh.\n");
				break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);
}


int main() {
    loadBooksFromFile();
    loadCustomersFromFile();
    int mainChoice;
    do {
        printf("\n===== MENU CHINH =====\n");
        printf("1. Quan ly sach\n");
        printf("2. Quan ly khach hang\n");
        printf("0. Thoat chuong trinh\n");
        printf("Nhap lua chon: ");
        scanf("%d", &mainChoice);
        clearBuffer();

        switch (mainChoice){
            case 1:
                bookMenu();
                break;
            case 2:
            	customerMenu();
                break;
            case 0:
                printf("Thoat chuong trinh.\n");
                break;
            default:
                printf("Lua chon khong hop le.\n");
                break;
        }
    } while (mainChoice != 0);

    return 0;
}

