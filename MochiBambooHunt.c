/******************************************************************************

                            Mochi Bamboo Hunt
                            By Seth McKenize
                            CPSC 355

*******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Function that creates forest grid
void makeGrid(int size, int arr[size][size])
{
    //Iterates through each index in the 2D array and fills each index with a random number between 0 and 9
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            arr[i][j] = rand() % 10; //Generate random number
        }
    }
}

//Function that shows forest grid
void showGrid(int size, int arr[size][size])
{
    printf("\nMochi's Forest Grid (%dx%d):\n", size, size);

    //Iterates through each index in the 2D array and prints the value at each index
    for (int i = 0; i < size; i++) 
    {
        for (int j = 0; j < size; j++) 
        {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

//Function that counts the amount of a specific bamboo type is in the forest
int count(int size, int arr[size][size], int target, int xcoor[], int ycoor[])
{
    int counter = 0;

    //Iterates through each index in the 2D array
    for (int i = 0; i < size; i++) 
    {
        for (int j = 0; j < size; j++) 
        {
            //Checks if current index value is equal to the target and increments the counter as well as adds the coordinates to the coordinate arrays
            if (arr[i][j] == target)
            {
                xcoor[counter] = i;
                ycoor[counter] = j;
                counter++;
            }
        }
    }
    return counter;
}

//Function that prints the search results
void printResults(int target, int counter, int xcoor[], int ycoor[], int size)
{
    //Checks if the target type was found at all
    if (counter > 0) 
    {
        //Prints how many times the target was found in the grid
        printf("Bamboo type %d found %d times:\n", target, counter);

        //Prints each value in the coordinate arrays 
        for (int i = 0; i < counter; i++) 
        {
            printf("%d. (%d,%d)\n", i+1, xcoor[i], ycoor[i]);
        }    

        //Prints the percentage of the forest grid covered by the target
        double percent = (double) counter / (size * size) * 100.0;
        printf("Percentage of forest covered: %.2f%%\n", percent);
    }
    else
    {
        printf("Sorry, Mochi could not find this bamboo type!");
    }
}


//Function to write to file log
void writeToFile(FILE *log, int size, int arr[size][size], int target, int counter, int xcoor[], int ycoor[], int isFirstSearch)
{
    //Checks if it is the first time searching
    if (isFirstSearch)
    {
        //Writes information to file
        fprintf(log, "Mochi's Bamboo Hunt Log\n\nForest Grid:\n");
        fprintf(log, "Forest Grid (%dx%d):\n", size, size);
        
        //Iterates through 2D array and prints grid to the file
        for (int i = 0; i < size; i++) 
        {
            for (int j = 0; j < size; j++) 
            {
                fprintf(log, "%d ", arr[i][j]);
            }
            fprintf(log, "\n");
        }
        fprintf(log, "Search Results:\n\n");
    }

    //Checks if target was found
    if (counter == 0)
    {
        fprintf(log, "Search for %d: not found\n\n", target);
    }
    else
    {
        //Prints how many times target was found to file
        fprintf(log, "Target %d appears %d times\nTarget appears at the following coordinates:\n", target, counter);        
        
        //Prints coordinates to file
        for (int i = 0; i < counter; i++) 
        {
            fprintf(log, "(%d,%d) ", xcoor[i], ycoor[i]);
        }   

        //Prints percentage to file
        double percent = (double) counter / (size * size) * 100.0;
        fprintf(log, "\nPercentage: %.2f%%\n\n", percent);
    }
}

//Main function
int main(int argc, char *argv[]) 
{
    //Checks for proper command line arguments
    if (argc != 2) 
    {
        printf("Usage: %s <grid_size>\n", argv[0]);
        return 1;
    }

    int size = atoi(argv[1]);

    //Makes sure grid is larger than 0*0
    if (size <= 0) 
    {
        printf("Grid size must be greater than 0.\n");
        return 1;
    }

    //Generates random seed based on time
    srand((unsigned int)time(NULL));

    //Initialize arrays
    int arr[size][size];
    int xcoor[size * size], ycoor[size * size];

    //Creates forest grid
    makeGrid(size, arr);

    //Initialize int variables
    int target, counter, search_count = 0;
    
    //Try to open log file
    FILE *log = fopen("MochiBambooHuntLog.txt", "w");
    if(!log)
    {
        perror("Error opening log file");
        return 1;
    }

    //Display forest grid
    showGrid(size, arr);

    //Initialize default choice
    char choice = 'y';

    //Loop to continue seaching until user quits
    while (choice == 'y' || choice == 'Y')
    {
        printf("Enter bamboo target type to search from 0-9: ");
        scanf("%d", &target);
            
        //Verifies target is between 0 and 9
        if (target < 0 || target > 9) 
        {
            printf("Please enter a number between 0 and 9.\n");
            continue;
        }

        //Counts how many times target appears
        counter = count(size, arr, target, xcoor, ycoor);

        //Prints results and percentage
        printResults(target, counter, xcoor, ycoor, size);

        //Writes information to log file
        writeToFile(log, size, arr, target, counter, xcoor, ycoor, (search_count == 0));

        //Increases search_count by 1
        search_count++;

        //Prompts to continue searching
        printf("\nSearch again? (y/n): ");
        scanf(" %c", &choice);
        printf("\n");

    }
    //Close file
    fclose(log);
    printf("Log saved to MochiBambooHuntLog.txt\n");

    return 0;
}