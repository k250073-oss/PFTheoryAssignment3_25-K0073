#include<stdio.h>
#include<string.h>

typedef struct employee{
	int employeeID;
	char name[50];
	char designation[30];
	float salary;
}emp;


void DisplayEmployee(emp *emparray,int size);
void highestsalary(emp *emparray,int size);
void searchemployee(emp *emparray,int size);


int main(){
	int size;
	int i;

	printf("Enter the number of employee to add : ");
	scanf("%d",&size);
	
	struct employee *emparray;
	emparray = ( emp*)malloc(size*sizeof(emp));
	
	for(i=0;i<size;i++){
		printf("Enter Employee ID for the %d employee : ",i+1);
		scanf(" %d",&emparray[i].employeeID);
		printf("Enter name for the %d employee : ",i+1);
		scanf(" %[^\n]",emparray[i].name);
		printf("Enter Designation for the %d employee : ",i+1);
		scanf(" %[^\n]",emparray[i].designation);
		printf("Enter Salary for the %d employee : ",i+1);
		scanf("%f",&emparray[i].salary);
	}
	
	DisplayEmployee(emparray,size);
	highestsalary(emparray,size);
	searchemployee(emparray,size);
	
		
}

void DisplayEmployee(emp *emparray,int size){
	int i;
	printf("\nThe data for the current employee is as follows \n");
	
	printf("EmployeeID\tName\t\tDesignation\t\tSalary\t\n");
	
	for(i=0;i<size;i++){
		printf("%i\t\t%s\t\t%s\t\t\t%.2f\n",emparray[i].employeeID,emparray[i].name,emparray[i].designation,emparray[i].salary);
		}
		
}

void highestsalary(emp *emparray,int size){
	float max = emparray[0].salary;
	int i;
	int found = 0;
	
	for(i=1;i<size;i++){
		if (emparray[i].salary > max){
			max = emparray[i].salary;
			found = i;
			
		}
	}
	printf("\nEmployee detail with the highest salary\n");
	
	printf("EmployeeID\tName\t\tDesignation\t\tSalary\t\n");
	
	printf("%i\t\t%s\t\t%s\t\t\t%.2f\n",emparray[found].employeeID,emparray[found].name,emparray[found].designation,emparray[found].salary);
	}


void searchemployee(emp *emparray,int size){
	int choice;
	int found = 0;
	int id , i;
	char names[50];
	printf("\nDo You want to search by ID or by name : Enter 1 for ID 0 for name : ");
	scanf("%d",&choice);
	if (choice == 1){
		printf("Enter Employee ID : ");
		scanf("%d",&id);
		for(i=0;i<size;i++){
			if(id==emparray[i].employeeID){
				printf("RECORD FOUND");
				found = 1;
			}
		}
		if(found == 0){
			printf("RECORD NOT FOUND");
		}


	}else{
		printf("Enter name of the employee to search : ");
		getchar(); 
		fgets(names, sizeof(names), stdin);
		names[strcspn(names, "\n")] = '\0';	
			
		for(i=0;i<size;i++){
			if(strcmp(names,emparray[i].name)==0){
				printf("RECORD FOUND");
				found = 1;
			}
		}
		if(found == 0){
			printf("RECORD NOT FOUND");
		}	
	}
}
	
	
	
	
	
	


		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		

