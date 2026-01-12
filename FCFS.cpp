#include<stdio.h>
#include<stdlib.h>
int i, j, n;
struct table {
    int P_ID, AT, BT, CT, TAT, WT;
};

void bubble_sort(struct table fcfs[],int n)
{
	struct table temp;
    for (i = 0; i < n; i++) 
	{
        for (j = 0; j < n - i - 1; j++) 
		{
            if (fcfs[j].AT > fcfs[j + 1].AT) 
			{
                temp = fcfs[j];
                fcfs[j] = fcfs[j + 1];
                fcfs[j + 1] = temp;
            }
        }
    }
}
main()
{
	float wait=0;
	printf("Enter a Number of Process: ");
	scanf("%d",&n);
	struct table fcfs[n];
	for (i = 0; i < n; i++) 
	{
        fcfs[i].P_ID = i + 1;
        printf("Enter details for Process %d \n", fcfs[i].P_ID);
        printf("Arrival Time: ");
        scanf("%d", &fcfs[i].AT);
        printf("Burst Time: ");
        scanf("%d", &fcfs[i].BT);
    }
	bubble_sort(fcfs,n);
	//For first CT
	fcfs[0].CT = fcfs[0].AT + fcfs[0].BT;
	for(i=1;i<n;i++)
	{
		if (fcfs[i].AT<fcfs[i-1].CT)
		{
			fcfs[i].CT=fcfs[i].BT+fcfs[i-1].CT;
		}
		else
		{
			fcfs[i].CT=fcfs[i].AT+fcfs[i].BT;
		}
	}
	//Calculate TAT &WT
	for(i=0;i<n;i++)
	{
		fcfs[i].TAT = fcfs[i].CT - fcfs[i].AT;   
        fcfs[i].WT = fcfs[i].TAT - fcfs[i].BT;
        wait+=fcfs[i].WT;
	
	}
	printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
	printf("| P_ID | Arrival Time | Brust Time | Completion Time | Turn Around Time| Waiting Time |\n");
	printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");

	for (i = 0; i < n; i++) 
	{
    	printf("| %4d | %12d | %10d | %15d | %15d | %12d |\n", fcfs[i].P_ID, fcfs[i].AT, fcfs[i].BT, fcfs[i].CT, fcfs[i].TAT, fcfs[i].WT);
	}
	printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
	printf("The Average Waiting Time[W.T.] is : %.2f",wait/n);
	return 0;
}
