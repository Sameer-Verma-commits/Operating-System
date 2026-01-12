#include<stdio.h>
main()
{
	int i,j,n,frame;
	printf("Enter Number of Pages: ");
	scanf("%d",&n);
	int string[n];
	printf("Enter Page Reference String: ");
	for(i=0;i<n;i++)
	{
		scanf("%d,",&string[i]);
	}
	printf("Enter Number of Frames: ");
	scanf("%d",&frame);
	int temp[frame];
	for(i=0;i<frame;i++)
	{
		temp[i]=-1;
	}
	printf("\nPage Replacement Process (FIFO):\n");
	int fault=0,idx=0;
	for(i=0;i<n;i++)
	{
		int hit=1;
		for(j=0;j<frame;j++)
		{
			if(string[i]==temp[j])
			{
				hit=0;
				printf("For %d : Hit\n",string[i]);
				break;
			}	
		}
		if(hit)
		{
			fault++;
			printf("For %d : Miss\n",string[i]);
			temp[idx]=string[i];
			idx=(idx+1)%frame;
		}
	}
	printf("The Total Number of Page Fault are: %d",fault);
}
