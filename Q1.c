#include <stdio.h>

float calculateRepayment(float loan, float interestRate, int years, int currentYear, float installment) {
    if (loan<=0 || years==0) {
        return 0;
    }
    float interest = loan*interestRate / 100;
    loan+=interest;
    loan-=installment;
    if (loan<0) loan = 0; 
    printf("Year %d: Remaining loan = %.2f\n", currentYear,loan);
    
    return installment+interest+calculateRepayment(loan,interestRate,years-1,currentYear+1,installment);
}
int main() {
    float loan = 100000;
    float interestRate = 5;
    int years = 3;
    float installment = loan/years; 

    float totalRepayment = calculateRepayment(loan,interestRate,years,1,installment);

    printf("\nTotal repayment over %d years = %.2f\n",years,totalRepayment);

    return 0;
}

