#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char orderID[20];
    char customerName[50];
    Date orderDate;
    double totalAmount;
    char status[20]; // "Dang xu ly", "Da giao", "Huy"
} Order;

void inputOrder(Order *o) {
    printf("Nhap ma don hang: ");
    fgets(o->orderID, sizeof(o->orderID), stdin);
    o->orderID[strcspn(o->orderID, "\n")] = '\0';
    printf("Nhap ten khach hang: ");
    fgets(o->customerName, sizeof(o->customerName), stdin);
    o->customerName[strcspn(o->customerName, "\n")] = '\0';
    printf("Nhap ngay dat hang (ngay thang nam): ");
    scanf("%d %d %d", &o->orderDate.day, &o->orderDate.month, &o->orderDate.year);
    getchar();
    printf("Nhap tong tien: ");
    scanf("%lf", &o->totalAmount);
    getchar();
    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    fgets(o->status, sizeof(o->status), stdin);
    o->status[strcspn(o->status, "\n")] = '\0';
}

void displayOrder(Order o) {
    printf("Ma don hang: %s\n", o.orderID);
    printf("Ten khach hang: %s\n", o.customerName);
    printf("Ngay dat hang: %02d/%02d/%04d\n", o.orderDate.day, o.orderDate.month, o.orderDate.year);
    printf("Tong tien: %.2lf\n", o.totalAmount);
    printf("Trang thai: %s\n", o.status);
}

int findOrder(Order list[], int count, char id[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].orderID, id) == 0)
            return i;
    }
    return -1;
}

void updateStatus(Order list[], int count, char id[]) {
    int index = findOrder(list, count, id);
    if (index == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }
    printf("Nhap trang thai moi: ");
    fgets(list[index].status, sizeof(list[index].status), stdin);
    list[index].status[strcspn(list[index].status, "\n")] = '\0';
    printf("Da cap nhat trang thai.\n");
}

void deleteOrder(Order list[], int *count, char id[]) {
    int index = findOrder(list, *count, id);
    if (index == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }
    for (int i = index; i < *count - 1; i++)
        list[i] = list[i + 1];
    (*count)--;
    printf("Da xoa don hang.\n");
}

void sortByTotalAmount(Order list[], int count, int ascending) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int condition = ascending ?
                (list[i].totalAmount > list[j].totalAmount) :
                (list[i].totalAmount < list[j].totalAmount);

            if (condition) {
                Order temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    if (ascending)
        printf("Da sap xep tang dan theo tong tien.\n");
    else
        printf("Da sap xep giam dan theo tong tien.\n");
}

int main() {
    Order list[MAX];
    int count = 0;
    int choice;
    char id[20];

    while (1) {
        printf("+-----------------------MENU----------------------+\n");
        printf("|1. Nhap don hang moi                             |\n");
        printf("|2. Hien thi tat ca don hang                      |\n");
        printf("|3. Cap nhat trang thai don hang                  |\n");
        printf("|4. Xoa don hang theo ma                          |\n");
        printf("|5. Sap xep don hang theo tong tien               |\n");
        printf("|6. Tim kiem don hang theo ma                     |\n");
        printf("|7. Thoat                                         |\n");
        printf("+-------------------------------------------------+\n");
        printf("Lua chon: ");

        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                if (count >= MAX) {
                    printf("Danh sach don hang da day!\n");
                    break;
                }
                inputOrder(&list[count]);
                count++;
                break;

            case 2:
                for (int i = 0; i < count; i++) {
                    printf("\nDon hang %d:\n", i + 1);
                    displayOrder(list[i]);
                }
                break;

            case 3:
                printf("Nhap ma don hang can cap nhat: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';
                updateStatus(list, count, id);
                break;

            case 4:
                printf("Nhap ma don hang can xoa: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';
                deleteOrder(list, &count, id);
                break;

            case 5:
                printf("Chon cach sap xep:\n1. Tang dan\n2. Giam dan\nLua chon: ");
                int opt;
                scanf("%d", &opt);
                getchar();
                sortByTotalAmount(list, count, opt == 1);
                break;

            case 6:
                printf("Nhap ma don hang can tim: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';
                {
                    int index = findOrder(list, count, id);
                    if (index == -1) {
                        printf("Khong tim thay don hang!\n");
                    }
                    else {
                        displayOrder(list[index]);
                    }
                }
                break;

            case 7:
            	printf ("Thoat chuong trinh");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

