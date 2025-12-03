#include <stdio.h>

float calculateRepayment(float, float , int, float , int);
int main(){
  float totalrepay;
   totalrepay = calculateRepayment(100000,5,5,30000,1);
   printf("Total repayment in 5 years : %.2f", totalrepay );
   return 0;
}
float calculateRepayment(float loan, float interestRate, int years, float instalment, int year){
  float extra;
   float paidthisyear;
  if (loan <= 0 || years == 0) 
  {
    return 0;
  } else
  {
  printf("Enter any extra amount in year %d: ", year);
  scanf("%f", &extra);
  }
  
  if (loan > 30000)
  {
    paidthisyear = instalment + extra;
    loan -= paidthisyear; 
    loan = loan + (loan * (interestRate/100)); 
  }else
  {
    paidthisyear = loan;
    loan = 0;
  }
  

  if (loan > 0)
{
  printf("Year %d: Remaining Loan = %.2f\n", year , loan);
}else{
  printf("Year %d: Remaining Loan = 0\n", year);
}
  return paidthisyear + calculateRepayment(loan, interestRate, years -1 , instalment , year + 1);
}
