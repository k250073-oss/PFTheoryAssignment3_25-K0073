#include<stdio.h>



int calculatefuel(int fuel, int consumption,int recharge, int solarbonus,int planet,int totalplanets);



int main(){
	int fuel, consumption, recharge, solarP, Totalplanets;
    
    printf("Enter fuel amount: ");
    scanf("%d", &fuel);
    
    printf("Enter fixed fuel consumption per planet: ");
    scanf("%d", &consumption);
    
    printf("Enter fuel recharge if any: ");
    scanf("%d", &recharge);
    
    printf("Enter solar bonus: ");
    scanf("%d", &solarP);
    
    printf("Enter total number of planets to visit: ");
    scanf("%d", &Totalplanets);
    
    
int status = calculatefuel(fuel, consumption, recharge, solarP, 1, Totalplanets);

if (status) {
    printf("Status: COMPLETED\n");
} else {
    printf("Status: FAILED\n");
}

return 0;

	
	
	
}

int calculatefuel(int fuel, int consumption,int recharge, int solarbonus,int planet,int totalplanets){
	
	int remainfuel,addfuel;
	
	if (planet > totalplanets){
		printf("All planets visited successfully");
		return 1;
	}	
	if (fuel<=0){
		printf("All fuel depleted");
		return 0;
	}
	
	remainfuel = fuel - consumption;
	addfuel = remainfuel + recharge;
	
	if (planet % 4 == 0){
		addfuel = addfuel + solarbonus;
		printf("Planet %d : Remaining fuel : %d \n",planet,addfuel);
	}else{
		printf("Planet %d : Remaining fuel : %d \n",planet,addfuel);
	}
	return calculatefuel(addfuel,consumption,recharge,solarbonus,planet+1,totalplanets);
	
}
