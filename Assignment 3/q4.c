#include<stdio.h>
#include<stdlib.h>
 


typedef struct book{
	int ID;
	int popscore;
	int accessscore;
}book;

int count = 0;

int add(struct book *bookarray,int X,int Y,int size);
int Access(struct book *bookarray,int X,int size);


int main(){
	int choice;
	int x,y,counter;
	int capacity,result;
	int operation;
	printf("WELCOME TO THE LIBRAY SHELF\n");
	printf("Enter the shelf capacity : ");
	scanf("%d",&capacity);
	printf("Enter the number of operations : ");
	scanf("%d",&operation);
	
	
	struct book *bookarray;
	bookarray = (struct book*)malloc(capacity *sizeof(struct book));
	
	for(counter=1;counter<=operation;counter++){
		printf("Do you want to add or access ? Enter 1 for add and 0 for access : ");
		scanf("%d",&choice);
		if (choice==1){
			printf("Enter book ID: ");
			scanf("%d",&x);
			printf("Enter book popularity score : ");
			scanf("%d",&y);
			add(bookarray,x,y,capacity);
		}else{
			printf("Enter book ID: ");
			scanf("%d",&x);
			result = Access(bookarray,x,capacity);
			printf("%d\n",result);
		}
	}
	
	free(bookarray);
}


int add(book *bookarray,int X,int Y,int size){
	int bookid,i;
	int least , found;
	int accessscore;
	if (count == size){
		
		least = bookarray[0].accessscore;
		for(i=1;i<size;i++){
			if(bookarray[i].accessscore < least){
				found = i;
				least = bookarray[i].accessscore;	
			}
			bookarray[i].popscore = X;
			bookarray[i].popscore = Y;
			bookarray[i].accessscore = 0;
		}
		
		printf("\nLEAST ACCESS REMOVED AND THIS ONE ADDED !\n");
		return 0;

	}

	
	for(i=0;i<size;i++){
		if (bookarray[i].ID == X){
			bookarray[i].popscore = Y;
			return 0; 
		}
	}
	
	
	bookarray[count].ID = X;
	bookarray[count].popscore = Y;
	bookarray[count].accessscore = 0;
	count++;
}

int Access(struct book *bookarray,int X,int size){
	int i;
	for(i=0;i<size;i++){
		if (bookarray[i].ID == X){
			bookarray[i].accessscore++;
			return bookarray[i].popscore; 
		}
	}
	return -1;
}
