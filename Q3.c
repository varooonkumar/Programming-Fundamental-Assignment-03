#include<stdio.h>
#include<string.h>

struct employee {
    int emp_id;
    char name[30];
    char designation[30];
    float salary;
};
void displayEmployees(struct employee emp[], int n);
void findHighestSalary(struct employee emp[], int n);
void searchEmployee(struct employee emp[], int n);
void giveBonus(struct employee emp[], int n, float threshold);

int main() {
    int n=0,i,choice;
    struct employee emp[100]; 

	while(1){
		printf("\n===== WELCOME TO ABC TECHNOLOGIES SOFTWARE COMPANY ====\n");
	    printf("\n 1. Add Employees\n");
	    printf(" 2. Display Employees\n");
	    printf(" 3. Find the highest salary among employees\n");
	    printf(" 4. Search Employee\n");
	    printf(" 5. Give 10%% percent Bonus\n");
	    printf(" 6. Exit\n");
	    printf("\nEnter your choice: ");
	    scanf("%d", &choice);
	
	    switch(choice){
	        case 1:
	            printf("\nEnter number of employees you want to add: ");
	            scanf("%d", &n);
	            for(i=0; i<n; i++) {
	                printf("\n********************************\n");
	                printf("==========Employee %d============\n", i+1);
	                printf("Enter employee id: ");
	                scanf("%d", &emp[i].emp_id);
	                getchar(); // consume newline
	                printf("Enter employee name: ");
	                fgets(emp[i].name, sizeof(emp[i].name), stdin);
	                emp[i].name[strcspn(emp[i].name, "\n")] = '\0';
					printf("Enter employee designation: ");
	                fgets(emp[i].designation, sizeof(emp[i].designation), stdin);
	                emp[i].designation[strcspn(emp[i].designation, "\n")] = '\0';
	                printf("Enter employee salary: ");
	                scanf("%f", &emp[i].salary);
	                printf("********************************\n");
	            }
	            printf("\nData added successfully!\n\n");
	            break;
	
	        case 2:
	            displayEmployees(emp, n);
	            break;
	
	        case 3:
	            findHighestSalary(emp, n);
	            break;
	
	        case 4:
	            searchEmployee(emp, n);
	            break;
	        case 5:
	        	giveBonus(emp, n, 50000);
	        	break;
	        case 6:
	        	printf("Exiting program!\n");
	        	return;
	        default:
	            printf("Invalid choice! please enter number between 1 and 6!\n");
	    }
		}
    return ;
}


void displayEmployees(struct employee emp[], int n) {
    if(n == 0) {
        printf("No employees added yet!\n");
        return;
    }
	int i;
    printf("\n-------------------------------------------------------------\n");
    printf("| %-5s | %-20s | %-15s | %-10s |\n", "ID", "Name", "Designation", "Salary");
    printf("-------------------------------------------------------------\n");

    for(i=0; i<n; i++) {
        printf("| %-5d | %-20s | %-15s | %-10.2f |\n",
               emp[i].emp_id,
               emp[i].name,
               emp[i].designation,
               emp[i].salary);
    }

    printf("-------------------------------------------------------------\n");
}
void findHighestSalary(struct employee emp[], int n){
	if(n == 0) {
        printf("No employees added yet!\n");
        return;
    }

    int i;
    int maxIndex = 0; 

    for(i = 1; i < n; i++) {
        if(emp[i].salary > emp[maxIndex].salary) {
            maxIndex = i;
        }
    }

    printf("\nEmployee with Highest Salary:\n");
    printf("ID: %d\n", emp[maxIndex].emp_id);
    printf("Name: %s\n", emp[maxIndex].name);
    printf("Designation: %s\n", emp[maxIndex].designation);
    printf("Salary: %.2f\n", emp[maxIndex].salary);
}
void searchEmployee(struct employee emp[], int n){
	int choice;
	int id;
	int found=0;
	char name[30];
	printf("\n 1. Search by ID\n");
	printf(" 2. Search by name\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);
	switch(choice){
		case 1:
			printf("Enter ID: ");
			scanf("%d", &id);
			int i;
			for(i=0; i<n; i++){
				if(emp[i].emp_id==id){
					printf("ID: %d\n", emp[i].emp_id);
				    printf("Name: %s\n", emp[i].name);
				    printf("Designation: %s\n", emp[i].designation);
				    printf("Salary: %.2f\n", emp[i].salary);
				    found=1;
				    return;
				}
			}
			if(!found){
				printf("ID: %d not found!", id);
			}
			break;
		case 2:
			getchar();
			printf("Enter name to search: ");
			fgets(name, sizeof(name), stdin);
        	name[strcspn(name, "\n")] = '\0';
        	for(i=0; i<n; i++){
        		if(strcmp(name, emp[i].name)==0){
        			printf("ID: %d\n", emp[i].emp_id);
				    printf("Name: %s\n", emp[i].name);
				    printf("Designation: %s\n", emp[i].designation);
				    printf("Salary: %.2f\n", emp[i].salary);
				    found=1;
				    return;
				}
			}
			if(!found){
				printf("Name: %s not found!", name);
			}
			break;
		default:
			printf("Invalid choice\n");
	}
}
void giveBonus(struct employee emp[], int n, float threshold) {
	int i;
    for(i=0; i<n; i++) {
        if(emp[i].salary < threshold) {
            emp[i].salary *= 1.10; 
        }
    }
    printf("Bonus applied to employees earning below %.2f\n", threshold);
}


