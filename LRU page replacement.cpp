#include<stdio.h>
void shift(int A[],int n)
{
	int i;
	for(i=0;i<n-1;i++)
	{
		A[i]=A[i+1];
	}
}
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
	printf("\nPage Replacement Process (LRU):\n");
	int fault=0,count=0;
	for(i=0;i<n;i++)
	{
		int hit=1;
		for(j=0;j<count;j++)
		{
			if(string[i]==temp[j])
			{
				hit=0;
				printf("For %d : Hit\n",string[i]);
				int page=temp[j];
				for (int k=j; k < count - 1; k++) 
				{
                    temp[k] = temp[k + 1];
                }
                temp[count - 1] = page;
                break;
			}	
		}
		if(hit)
		{
			fault++;
			printf("For %d : Miss\n",string[i]);
			if(count<frame)
			{
				temp[count]=string[i];
				count++;
			}
			else
			{
				shift(temp,frame);
				temp[frame-1]=string[i];
			}
		}
	}
	printf("The Total Number of Page Fault are: %d",fault);
}
