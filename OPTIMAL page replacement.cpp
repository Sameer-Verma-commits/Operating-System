#include <stdio.h>

int findOptimal(int pages[], int temp[], int n, int index, int frame) 
{
    int i, j, farthest = index, pos = -1, found;
    
    for (i = 0; i < frame; i++) 
	{
        found = 0;
        for (j = index; j < n; j++) 
		{
            if (temp[i] == pages[j]) 
			{
                if (j > farthest) 
				{
                    farthest = j;
                    pos = i;
                }
                found = 1;
                break;
            }
        }
        if (!found) 
		{
			return i;
		}
    }

    return (pos == -1) ? 0 : pos;
}

int main() 
{
    int i, j, n, frame;
    printf("Enter Number of Pages: ");
    scanf("%d", &n);
    int pages[n];
    printf("Enter Page Reference String: ");
    for(i = 0; i < n; i++) 
	{
        scanf("%d,", &pages[i]);
    }

    printf("Enter Number of Frames: ");
    scanf("%d", &frame);
    int temp[frame];
    for(i = 0; i < frame; i++) 
	{
        temp[i] = -1;
    }

    printf("\nPage Replacement Process (Optimal):\n");
    int fault = 0, count = 0;

    for(i = 0; i < n; i++) 
	{
        int hit = 0;

        for(j = 0; j < count; j++) 
		{
            if(temp[j] == pages[i]) 
			{
                hit = 1;
                printf("For %d : Hit\n", pages[i]);
                break;
            }
        }

        if(!hit) 
		{
            printf("For %d : Miss\n", pages[i]);
            fault++;
            if(count < frame) 
			{
                temp[count++] = pages[i];
            } 
			else 
			{
                int pos = findOptimal(pages, temp, n, i + 1, frame);
                temp[pos] = pages[i];
            }
        }
    }

    printf("The Total Number of Page Faults are: %d\n", fault);
    return 0;
}

