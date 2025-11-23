#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phoneNumber[15];
    char email[50];
} Contact;

void addContact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Danh ba da day!\n");
        return;
    }
    printf("Nhap ten: ");
    fgets(contacts[*count].name, 50, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = '\0';
    printf("Nhap so dien thoai: ");
    fgets(contacts[*count].phoneNumber, 15, stdin);
    contacts[*count].phoneNumber[strcspn(contacts[*count].phoneNumber, "\n")] = '\0';
    printf("Nhap email: ");
    fgets(contacts[*count].email, 50, stdin);
    contacts[*count].email[strcspn(contacts[*count].email, "\n")] = '\0';
    (*count)++;
    printf("Da them lien he!\n");
}

void displayContacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("Danh ba rong!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("\nLien he %d:\n", i + 1);
        printf("  Ten: %s\n", contacts[i].name);
        printf("  Dien thoai: %s\n", contacts[i].phoneNumber);
        printf("  Email: %s\n", contacts[i].email);
    }
}

void searchContact(Contact contacts[], int count) {
    char name[50];
    printf("Nhap ten can tim: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Tim thay:\n");
            printf("  Ten: %s\n", contacts[i].name);
            printf("  Dien thoai: %s\n", contacts[i].phoneNumber);
            printf("  Email: %s\n", contacts[i].email);
            return;
        }
    }
    printf("Khong tim thay lien he!\n");
}

void deleteContact(Contact contacts[], int *count) {
    char name[50];
    printf("Nhap ten can xoa: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';
    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            printf("Da xoa lien he!\n");
            return;
        }
    }
    printf("Khong tim thay lien he de xoa!\n");
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;
    
    while (1) {
        printf("+-------------MENU--------------+\n");
        printf("|1. Them lien he moi            |\n");
        printf("|2. Hien thi tat ca lien he     |\n");
        printf("|3. Tim kiem theo ten           |\n");
        printf("|4. Xoa lien he theo ten        |\n");
        printf("|5. Thoat                       |\n");
        printf("+-------------------------------+\n");
        printf("Lua chon: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
				addContact(contacts, &count); 
				break;
            case 2: 
				displayContacts(contacts, count); 
				break;
            case 3: 
				searchContact(contacts, count); 
				break;
            case 4: 
				deleteContact(contacts, &count); 
				break;
            case 5: 
				printf ("Thoat chuong trinh");
				return 0;
            default: 
				printf("Lua chon khong hop le!\n");
				break;
        }
    }

    return 0;
}

