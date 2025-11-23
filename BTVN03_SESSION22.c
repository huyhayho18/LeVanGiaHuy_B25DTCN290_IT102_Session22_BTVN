#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char studentID[20];
    char fullName[50];
    Date birthDate;
    char address[100];
    char phoneNumber[20];
} Student;

void inputStudent(Student *st) {
    printf("Nhap ma sinh vien: ");
    fgets(st->studentID, sizeof(st->studentID), stdin);
    st->studentID[strcspn(st->studentID, "\n")] = '\0';

    printf("Nhap ho ten: ");
    fgets(st->fullName, sizeof(st->fullName), stdin);
    st->fullName[strcspn(st->fullName, "\n")] = '\0';

    printf("Nhap ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &st->birthDate.day, &st->birthDate.month, &st->birthDate.year);
    getchar();

    printf("Nhap dia chi: ");
    fgets(st->address, sizeof(st->address), stdin);
    st->address[strcspn(st->address, "\n")] = '\0';

    printf("Nhap dien thoai: ");
    fgets(st->phoneNumber, sizeof(st->phoneNumber), stdin);
    st->phoneNumber[strcspn(st->phoneNumber, "\n")] = '\0';
}

void displayStudent(Student st) {
    printf("Ma SV: %s\n", st.studentID);
    printf("Ho ten: %s\n", st.fullName);
    printf("Ngay sinh: %02d/%02d/%04d\n", st.birthDate.day, st.birthDate.month, st.birthDate.year);
    printf("Dia chi: %s\n", st.address);
    printf("Dien thoai: %s\n", st.phoneNumber);
}

void addStudent(Student list[], int *count) {
    if (*count >= MAX) {
        printf("Danh sach day!\n");
        return;
    }
    printf("Nhap thong tin sinh vien moi:\n");
    inputStudent(&list[*count]);
    (*count)++;
}

int findStudentByID(Student list[], int count, char id[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].studentID, id) == 0)
            return i;
    }
    return -1;
}

void deleteStudent(Student list[], int *count, char id[]) {
    int index = findStudentByID(list, *count, id);
    if (index == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;

    printf("Da xoa sinh vien!\n");
}

void updateStudent(Student list[], int count, char id[]) {
    int index = findStudentByID(list, count, id);
    if (index == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("Nhap thong tin moi cho sinh vien:\n");
    inputStudent(&list[index]);
}

void sortByName(Student list[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(list[i].fullName, list[j].fullName) > 0) {
                Student temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
    printf("Da sap xep theo ho ten (A-Z).\n");
}

int main() {
    Student list[MAX];
    int count = 0;
    int choice;
    char id[20];

    while (1) {
        printf("+-----------------------MENU----------------------+\n");
        printf("|1. Nhap thong tin sinh vien                      |\n");
        printf("|2. Hien thi thong tin sinh vien                  |\n");
        printf("|3. Them sinh vien vao cuoi danh sach             |\n");
        printf("|4. Xoa sinh vien theo ma sinh vien               |\n");
        printf("|5. Cap nhat thong tin sinh vien theo ma sinh vien|\n");
        printf("|6. Sap xep sinh vien theo ho ten (A-Z)           |\n");
        printf("|7. Tim kiem sinh vien theo ma sinh vien          |\n");
        printf("|8. Thoat                                         |\n");
        printf("+-------------------------------------------------+\n");
        printf("Lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Nhap so luong sinh vien: ");
                scanf("%d", &count);
                getchar();
                for (int i = 0; i < count; i++) {
                    printf("\nSinh vien %d:\n", i + 1);
                    inputStudent(&list[i]);
                }
                break;

            case 2:
                for (int i = 0; i < count; i++) {
                    printf("\nSinh vien %d:\n", i + 1);
                    displayStudent(list[i]);
                }
                break;

            case 3:
                addStudent(list, &count);
                break;

            case 4:
                printf("Nhap ma sinh vien can xoa: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';
                deleteStudent(list, &count, id);
                break;

            case 5:
                printf("Nhap ma sinh vien can cap nhat: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';
                updateStudent(list, count, id);
                break;

            case 6:
                sortByName(list, count);
                break;

            case 7:
                printf("Nhap ma sinh vien can tim: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';
                {
                    int index = findStudentByID(list, count, id);
                    if (index == -1)
                        printf("Khong tim thay sinh vien!\n");
                    else
                        displayStudent(list[index]);
                }
                break;

            case 8:
            	printf ("Thoat chuong trinh");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}

