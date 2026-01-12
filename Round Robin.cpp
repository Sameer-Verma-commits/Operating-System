#include<stdio.h>
int i, j, n;
struct table {
    int P_ID, AT, BT, CT, TAT, WT,remainingTime;
};

main()
{
	int TQ;
	float wait=0;
	printf("Enter a Number of Process: ");
	scanf("%d",&n);
	printf("Enter Time Quantum: ");
	scanf("%d",&TQ);
	struct table RR[n];
	for (i = 0; i < n; i++) 
	{
        RR[i].P_ID = i + 1;
        printf("Enter details for Process %d \n", RR[i].P_ID);
        printf("Arrival Time: ");
        scanf("%d", &RR[i].AT);
        printf("Burst Time: ");
        scanf("%d", &RR[i].BT);
        RR[i].remainingTime=RR[i].BT;
    }
    
	int current_time = 0;
	int completed_processes = 0;
   
   	while(completed_processes<n)
   	{
   		int done=1;
   		for(i=0;i<n;i++)
   		{
   			if(RR[i].AT <= current_time && RR[i].remainingTime > 0)
   			{
   				done=0;
   				if(RR[i].remainingTime>TQ)
   				{	
				   	current_time+=TQ;
				   	RR[i].remainingTime-=TQ;
				}
				else
				{
					current_time+=RR[i].remainingTime;
					RR[i].remainingTime=0;
					RR[i].CT=current_time;
					//Calculate Turnaround Time and Waiting Time for the process
	    			RR[i].TAT = RR[i].CT - RR[i].AT;
	    			RR[i].WT = RR[i].TAT - RR[i].BT;
	    			wait += RR[i].WT;
					completed_processes++;	
				}
				
			}

		}
		if(done)
		{	
			//skip time
        	current_time++;
        }
   	}
   	
   // Print the results
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
   printf("| P_ID | Arrival Time | Burst Time | Completion Time | Turnaround Time | Waiting Time |\n");
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
   for (i = 0; i < n; i++) 
   {
      printf("| %4d | %12d | %10d | %15d | %15d | %12d |\n", RR[i].P_ID, RR[i].AT, RR[i].BT, RR[i].CT, RR[i].TAT, RR[i].WT);

   }
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
   printf("The Average Waiting Time [W.T.] is: %.2f\n", wait / n);

   return 0;
}

