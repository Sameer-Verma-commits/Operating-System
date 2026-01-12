#include<stdio.h>
#include<limits.h>
int i, j, n;


struct table {
    int P_ID, AT, BT,PRI, CT, TAT, WT,remainingTime,done;
};

int get_next_process(struct table prio[], int n, int current_time) 
{
   	int idx = -1;
	int highest_priority=INT_MAX;
   	// Check for processes that have arrived and are not completed yet
   	for (i = 0; i < n; i++) 
   	{  
      if (prio[i].AT <= current_time && prio[i].done == 0 && prio[i].remainingTime > 0 && prio[i].PRI < highest_priority) 
      {
        highest_priority =prio[i].PRI;
        idx = i;
      }
	}
   return idx;
}

int main()
{
	float wait=0;
	printf("Enter a Number of Process: ");
	scanf("%d",&n);
	struct table prio[n];
	for (i = 0; i < n; i++) 
	{
      prio[i].P_ID = i + 1;
      printf("Enter details for Process %d \n", prio[i].P_ID);
      printf("Arrival Time: ");
      scanf("%d", &prio[i].AT);
      printf("Burst Time: ");
      scanf("%d", &prio[i].BT);
      prio[i].remainingTime=prio[i].BT;
      printf("Priority: ");
      scanf("%d",&prio[i].PRI);
      prio[i].done = 0;
   }
   int current_time = 0;
   int completed_processes = 0;
   // Execute the processes one by one
   while (completed_processes < n) 
   {
    	int idx = get_next_process(prio, n,current_time);

      	if (idx == -1) 
      	{
        	// skip time
         	current_time++;
         	continue;
      	}
		// Run the selected process for 1 unit		
		prio[idx].remainingTime--;
      	current_time++;
      	if (prio[idx].remainingTime==0)
      	{
      		prio[idx].CT = current_time;
			// Calculate Turnaround Time and Waiting Time for the process
	    	prio[idx].TAT = prio[idx].CT - prio[idx].AT;
	    	prio[idx].WT = prio[idx].TAT - prio[idx].BT;
	    	wait += prio[idx].WT;
	    	// Mark this process as completed
	    	prio[idx].done = 1;
	    	completed_processes++;
		}   
   }
   
	printf("+------+--------------+------------+----------+-----------------+-----------------+--------------+\n");
	printf("| P_ID | Arrival Time | Brust Time | Priority | Completion Time | Turn Around Time| Waiting Time |\n");
	printf("+------+--------------+------------+----------+-----------------+-----------------+--------------+\n");

	for (i = 0; i < n; i++) 
	{
    	printf("| %4d | %12d | %10d | %8d | %15d | %15d | %12d |\n", prio[i].P_ID, prio[i].AT, prio[i].BT, prio[i].PRI, prio[i].CT, prio[i].TAT, prio[i].WT);
	}
	printf("+------+--------------+------------+----------+-----------------+-----------------+--------------+\n");
	printf("The Average Waiting Time[W.T.] is : %.2f",wait/n);
	return 0;
}
