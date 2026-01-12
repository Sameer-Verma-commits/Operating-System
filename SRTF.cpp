#include<stdio.h>
#include<limits.h>
int i, j, n;


struct table {
    int P_ID, AT, BT, CT, TAT, WT,remainingTime;
};

int get_next_process(struct table srtf[], int n, int current_time) 
{
   int min_burst_time = INT_MAX;
   int process_idx = -1;

   for (i = 0; i < n; i++) 
   {
      if (srtf[i].AT <= current_time && srtf[i].remainingTime > 0 && srtf[i].remainingTime < min_burst_time) 
      {
         min_burst_time = srtf[i].remainingTime;
         process_idx = i;
      }
   }

   return process_idx;
}

int main() 
{
   float wait = 0;
   printf("Enter Number of Processes: ");
   scanf("%d", &n);
    
   struct table srtf[n];
   for (i = 0; i < n; i++) 
   {
      srtf[i].P_ID = i + 1;
      printf("Enter details for Process %d \n", srtf[i].P_ID);
      printf("Arrival Time: ");
      scanf("%d", &srtf[i].AT);
      printf("Burst Time: ");
      scanf("%d", &srtf[i].BT);
      srtf[i].remainingTime=srtf[i].BT;
   }
   
   int current_time = 0;
   int completed_processes = 0;

   // Execute the processes one by one
   while (completed_processes < n) 
   {
      int idx = get_next_process(srtf, n, current_time);

      if (idx == -1) 
      {
         //skip time
         current_time++;
         continue;
      }

      // Run the selected process for 1 unit		
		srtf[idx].remainingTime--;
      	current_time++;
      	if (srtf[idx].remainingTime==0)
      	{
      		srtf[idx].CT = current_time;
			// Calculate Turnaround Time and Waiting Time for the process
	    	srtf[idx].TAT = srtf[idx].CT - srtf[idx].AT;
	    	srtf[idx].WT = srtf[idx].TAT - srtf[idx].BT;
	    	wait += srtf[idx].WT;
	    	// Mark this process as completed
	    	srtf[idx].remainingTime = 0;
	    	completed_processes++;
		}   
   }
   

   // Print the results
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
   printf("| P_ID | Arrival Time | Burst Time | Completion Time | Turnaround Time | Waiting Time |\n");
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");

   for (i = 0; i < n; i++) 
   {
      printf("| %4d | %12d | %10d | %15d | %15d | %12d |\n", srtf[i].P_ID, srtf[i].AT, srtf[i].BT, srtf[i].CT, srtf[i].TAT, srtf[i].WT);

   }
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
   printf("The Average Waiting Time [W.T.] is: %.2f\n", wait / n);

   return 0;
}
