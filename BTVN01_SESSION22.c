#include <stdio.h>
#include <string.h>

struct Student {
	char name[50];
	int age;
	float grade;
};
struct Student student[0];
void intputStudent (int n) {
	int i;
	for (i = 0; i < n; i++) {
		getchar();
		printf ("Ten hoc sinh: ");
		fgets (student[i].name, sizeof(student[i].name),stdin);
		student[i].name[strcspn(student[i].name, "\n")] = '\0';
		printf ("Tuoi hoc sinh: ");
		scanf ("%d",&student[i].age);
		printf ("Diem cua hoc sinh: ");
		scanf ("%f",&student[i].grade);
	}
}

void inputStudent (int n) {
	for (int i = 0; i < n; i++) {
		printf ("Ten hoc sinh: %s\n",student[i].name);
		printf ("Tuoi hoc sinh: %d\n",student[i].age);
		printf ("Diem cua hoc sinh: %.2f\n",student[i].grade);
	}
}

void avgStudent (int n) {
	float result = 0;
	for (int i = 0; i < n; i++) {
		result = (result + student[i].grade);
	}
	result = (float) result / n;
	printf ("Diem trung binh cua tat ca hoc sinh: %.2f\n",result);
}

int main () {
	
	int choice, n;
	do {
		printf ("+--------------------MENU--------------------+\n");
		printf ("|1. Nhap thong tin hoc sinh                  |\n");
		printf ("|2. Hien thi thong tin hoc sinh              |\n");
		printf ("|3. Tinh diem trung binh cua tat ca hoc sinh |\n");
		printf ("|4. Thoat                                    |\n");
		printf ("+--------------------------------------------+\n");
		printf ("Lua chon chuc nang: ");
		scanf ("%d",&choice);
		switch (choice) {
			case 1:
				printf ("Nhap so luong hoc sinh: ");
				scanf ("%d",&n);
				getchar();
				intputStudent (n);
				break;
			case 2:
				inputStudent (n);
				break;
			case 3:
				avgStudent (n);
				break;
			case 4:
				printf ("Thoat chuong trinh");
		}
	} while (choice != 4);
	
	return 0;
}
