#include<stdio.h>
#include<stdlib.h>

int i, j, n;

struct table {
    int P_ID, AT, BT, CT, TAT, WT;
};

void sortby_arrival(struct table sjf[], int BT[], int n) 
{
   struct table temp;
   int temp1;
   for (i = 0; i < n; i++) 
   {
      for (j = 0; j < n - i - 1; j++) 
      {
         if (sjf[j].AT > sjf[j + 1].AT) 
         {
            temp = sjf[j];
            sjf[j] = sjf[j + 1];
            sjf[j + 1] = temp;
         
            temp1 = BT[j];
            BT[j] = BT[j + 1];
            BT[j + 1] = temp1;
         }
      }
   }
}

// Function to find the process with the shortest burst time that has arrived
int get_next_process(struct table sjf[], int BT[], int n, int current_time) 
{
   int min_burst_time = 10000;
   int process_idx = -1;

   // Check for processes that have arrived and are not completed yet
   for (i = 0; i < n; i++) 
   {
      if (sjf[i].AT <= current_time && BT[i] > 0 && BT[i] < min_burst_time) 
      {
         min_burst_time = BT[i];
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
    
   struct table sjf[n];
   int BT[n];
   for (i = 0; i < n; i++) 
   {
      sjf[i].P_ID = i + 1;
      printf("Enter details for Process %d \n", sjf[i].P_ID);
      printf("Arrival Time: ");
      scanf("%d", &sjf[i].AT);
      printf("Burst Time: ");
      scanf("%d", &sjf[i].BT);
      BT[i] = sjf[i].BT; // Set burst time for BT array
   }

   // Sort by Arrival Time
   sortby_arrival(sjf, BT, n);

   int current_time = 0;
   int completed_processes = 0;

   // Execute the processes one by one
   while (completed_processes < n) 
   {
      // Find the next process to execute
      int idx = get_next_process(sjf, BT, n, current_time);

      if (idx == -1) 
      {
         // No process is ready to execute, so we can skip time forward
         current_time++;
         continue;
      }

      // Execute the process (since it's non-preemptive, we just run the process to completion)
      sjf[idx].CT = current_time + sjf[idx].BT;
      current_time = sjf[idx].CT;

      // Calculate Turnaround Time and Waiting Time for the process
      sjf[idx].TAT = sjf[idx].CT - sjf[idx].AT;
      sjf[idx].WT = sjf[idx].TAT - sjf[idx].BT;
      wait += sjf[idx].WT;

      // Mark this process as completed
      BT[idx] = 0;  // Set burst time to 0 to indicate completion
      completed_processes++;
   }

   // Print the results
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");
   printf("| P_ID | Arrival Time | Burst Time | Completion Time | Turnaround Time | Waiting Time |\n");
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");

   for (i = 0; i < n; i++) 
   {
      printf("| %4d | %12d | %10d | %15d | %15d | %12d |\n", sjf[i].P_ID, sjf[i].AT, sjf[i].BT, sjf[i].CT, sjf[i].TAT, sjf[i].WT);

   }
   printf("+------+--------------+------------+-----------------+-----------------+--------------+\n");

   // Print Average Waiting Time
   printf("The Average Waiting Time [W.T.] is: %.2f\n", wait / n);

   return 0;
}

