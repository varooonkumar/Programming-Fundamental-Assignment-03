#include<stdio.h>

void calculateFuel(int fuel,int consumption,int recharge,int solarBonus,int planet,int totalPlanets);
int main(){
	int fuel;
	int consumption;
	int recharge;
	int solarBonus;
	int planet;
	int totalPlanets;
	printf("Enter fuel: ");
	scanf("%d", &fuel);
	printf("Enter consumption: ");
	scanf("%d", &consumption);
	printf("Enter recharge: ");
	scanf("%d", &recharge);
	printf("Enter solarBonus: ");
	scanf("%d", &solarBonus);
	printf("Enter totalPlanets: ");
	scanf("%d", &totalPlanets);
	calculateFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);
	return 0;
}

void calculateFuel(int fuel,int consumption, int recharge,int solarBonus,int planet, int totalPlanets){
	if(fuel<=0){
		printf("Mission failed: Fuel exhausted at Planet\n");
		return;
	}
	if(planet>totalPlanets){
		printf("Mission successful: Journey completed!\n");
		return;
	}
	fuel-=consumption;
	fuel+=recharge;
	if(planet%4==0){
	fuel+=solarBonus;	
	}
	printf("Planet %d: Fuel Remaining= %d\n", planet, fuel);
	calculateFuel(fuel, consumption, recharge, solarBonus, planet+1, totalPlanets);
}
