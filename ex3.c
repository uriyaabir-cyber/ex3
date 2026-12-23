/*
 * Exercise 5 - Dungeon Explorer
 * Name:אוריה אביר
 * ID:217493568
 *
 * Use the four arrays declared in main as specified in the assignment.
 * Complete the TODOs and add your own helper functions.
 */
#include <stdio.h>

#define FLOORS 3
#define ROWS 7
#define COLS 9

#define EMPTY 0
#define WALL 1
#define KEY 2
#define TREASURE 3
#define EXIT 4
#define TREASURE_POINTS 10
#define MAX_RADIUS 14

void initialize(int discovered[FLOORS][ROWS][COLS],
                int dungeon[FLOORS][ROWS][COLS],
                int moves[FLOORS], int treasures[FLOORS]);
char getTileSymbol(int tile);
void revealArea(int discoveredFloor[ROWS][COLS],
                int playerRow, int playerCol);
int absolutevalue(int a);
int distance(int row1, int col1, int row2, int col2);
void Finished_Floor(int currentFloor, int moves[FLOORS], int treasures[FLOORS]);
int sumUpTo(int array[FLOORS], int lastFloor);
void Printstats(int discovered[FLOORS][ROWS][COLS],int moves[FLOORS], int treasures[FLOORS], int currentFloor);
int countdiscovered(int discovered[ROWS][COLS]);
int main(void)
{
    int hasKey = 0;
    int currentFloor = 0;
    int playerRow = 0;
    int playerCol = 0;
    int dungeon[FLOORS][ROWS][COLS];
    int discovered[FLOORS][ROWS][COLS];
    int moves[FLOORS];
    int treasures[FLOORS];
    printf("Enter dungeon maps (3 floors, 7 rows, 9 columns):\n");
    initialize(discovered, dungeon, moves, treasures);
    for (int floor = 0; floor < FLOORS; floor++)
    {
        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                if (scanf("%d", &dungeon[floor][row][col]) != 1) {
                    printf("Input ended.\n");
                    return 0; 
                }
            }
        }

    }
    revealArea(discovered[currentFloor], playerRow, playerCol);    
    
    while (1)
    {   
        int totalMoves = 0;
        int totalTreasures = 0;
        for (int floor = 0 ; floor <= currentFloor; floor++)
        {
            totalMoves += moves[floor];
            totalTreasures += treasures[floor];
        }
        printf("\n"
            "========== DUNGEON EXPLORER ==========\n");
            printf("Floor: %d/3\n", currentFloor + 1);
            if (hasKey == 1)
            {
                printf("Key: YES\n");
            }
            else
            {
                printf("Key: NO\n");
            }
            printf("Treasures: %d\n", totalTreasures);
            printf("Score: %d\n", totalTreasures * TREASURE_POINTS);
            printf("Moves: %d\n", totalMoves);
            printf("\n");
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (col > 0)
            {
                printf(" ");
            }
            if (row == playerRow && col == playerCol)
            {
                printf("@");
            }
            else if (discovered[currentFloor][row][col] == 0)
            {
                printf("?");
            }
            else
            {
                printf("%c", getTileSymbol(dungeon[currentFloor][row][col]));
            }
        }
        printf("\n");
    }
    printf(
               "\n"
               "W - Move up\n"
               "A - Move left\n"
               "S - Move down\n"
               "D - Move right\n"
               "I - Show statistics\n"
               "R - Dungeon scanner\n"
               "Q - Quit\n"
               "\n"
               "Your action:\n");
        char command;
        if (scanf(" %c", &command) != 1)
        {
            printf("Input ended.\n");
            Printstats(discovered,moves,treasures,currentFloor);
            break;
        }
        else if (command == 'W'|| command == 'w')
        {
            int newrow = playerRow - 1;
            if (newrow < 0)
            {
                printf("You cannot leave the map!\n");
            }
            else if (dungeon[currentFloor][newrow][playerCol] == EXIT)
            {
                if (hasKey == 1)
                {
                    playerRow = newrow;
                    moves[currentFloor]++;
                    revealArea(discovered[currentFloor], playerRow, playerCol);
                    Finished_Floor(currentFloor, moves, treasures);
                    if (currentFloor + 1 < FLOORS)
                    {
                        hasKey = 0;
                        currentFloor = currentFloor + 1;
                        playerRow = 0;
                        playerCol = 0;
                        revealArea(discovered[currentFloor], playerRow, playerCol);
                    }
                    else
                    {
                        printf("\n");
                        printf("You escaped the dungeon!\n");
                        Printstats(discovered,moves,treasures,currentFloor);
                        break;
                    }
                }
                else
                {
                    printf("The exit is locked. Find the key first!\n");
                }
            }
            else if (dungeon[currentFloor][newrow][playerCol] == WALL)
            {
                printf("You cannot walk through walls!\n");
            }
            else
            {
                if (dungeon[currentFloor][newrow][playerCol] == TREASURE)
                {
                    treasures[currentFloor]++;
                    dungeon[currentFloor][newrow][playerCol] = EMPTY;
                    printf("You found a treasure!\n");
                    printf("+10 points\n");
                    printf("Current score: %d\n",   sumUpTo(treasures, currentFloor) * TREASURE_POINTS);  
                }
                if (dungeon[currentFloor][newrow][playerCol] == KEY)
                {
                    hasKey = 1;
                    printf("You found the key!\n");
                    printf("The exit is now unlocked.\n");
                    dungeon[currentFloor][newrow][playerCol] = EMPTY;
                }
                playerRow = newrow;
                moves[currentFloor]++;
                revealArea(discovered[currentFloor], playerRow, playerCol);

            }
        }
        else if (command == 'A'|| command == 'a')
        {
            int newcol = playerCol - 1;
            if (newcol < 0)
            {
                printf("You cannot leave the map!\n");
            }
            else if (dungeon[currentFloor][playerRow][newcol] == EXIT)
            {
                if (hasKey == 1)
                {
                    playerCol = newcol;
                        moves[currentFloor]++;
                        revealArea(discovered[currentFloor], playerRow, playerCol);
                        Finished_Floor(currentFloor, moves, treasures);
                    if (currentFloor + 1 < FLOORS)
                    {
                        hasKey = 0;
                        currentFloor = currentFloor + 1;
                        playerRow = 0;
                        playerCol = 0;
                        revealArea(discovered[currentFloor], playerRow, playerCol);
                    }
                    else
                    {
                        printf("\n");
                        printf("You escaped the dungeon!\n");
                        Printstats(discovered,moves,treasures,currentFloor);
                        break;
                    }
                }
                else
                {
                    printf("The exit is locked. Find the key first!\n");
                }
            }
            else if (dungeon[currentFloor][playerRow][newcol] == WALL)
            {
                printf("You cannot walk through walls!\n");
            }
            else
            {
                if (dungeon[currentFloor][playerRow][newcol] == TREASURE)
                {
                    treasures[currentFloor]++;
                    dungeon[currentFloor][playerRow][newcol] = EMPTY;
                    printf("You found a treasure!\n");
                    printf("+10 points\n");
                    printf("Current score: %d\n",   sumUpTo(treasures, currentFloor) * TREASURE_POINTS);  
                }
                if (dungeon[currentFloor][playerRow][newcol] == KEY)
                {
                    hasKey = 1;
                    printf("You found the key!\n");
                    printf("The exit is now unlocked.\n");
                    dungeon[currentFloor][playerRow][newcol] = EMPTY;
                }
                playerCol = newcol;
                moves[currentFloor]++;
                revealArea(discovered[currentFloor], playerRow, playerCol);
            }
        }
        else if (command == 'S'|| command == 's')
        {
            int newrow = playerRow + 1;
            if (newrow >= ROWS)
            {
                printf("You cannot leave the map!\n");
            }
            else if (dungeon[currentFloor][newrow][playerCol] == EXIT)
            {
                if (hasKey == 1)
                {
                    playerRow = newrow;
                        moves[currentFloor]++;
                        revealArea(discovered[currentFloor], playerRow, playerCol);
                        Finished_Floor(currentFloor, moves, treasures);
                    if (currentFloor + 1 < FLOORS)
                    {
                        
                        hasKey = 0;
                        currentFloor = currentFloor + 1;
                        playerRow = 0;
                        playerCol = 0;
                        revealArea(discovered[currentFloor], playerRow, playerCol);
                    }
                    else
                    {
                        printf("\n");
                        printf("You escaped the dungeon!\n");
                        Printstats(discovered,moves,treasures,currentFloor);
                        break;
                    }
                }
                else
                {
                    printf("The exit is locked. Find the key first!\n");
                }
            }
            else if (dungeon[currentFloor][newrow][playerCol] == WALL)
            {
                printf("You cannot walk through walls!\n");
            }
            else
            {
                if (dungeon[currentFloor][newrow][playerCol] == TREASURE)
                {
                    treasures[currentFloor]++;
                    dungeon[currentFloor][newrow][playerCol] = EMPTY;
                    printf("You found a treasure!\n");
                    printf("+10 points\n");
                    printf("Current score: %d\n",   sumUpTo(treasures, currentFloor) * TREASURE_POINTS);  
                }
                if (dungeon[currentFloor][newrow][playerCol] == KEY)
                {
                    hasKey = 1;
                    printf("You found the key!\n");
                    printf("The exit is now unlocked.\n");
                    dungeon[currentFloor][newrow][playerCol] = EMPTY;
                }
                playerRow = newrow;
                moves[currentFloor]++;
                revealArea(discovered[currentFloor], playerRow, playerCol);
            }
        }
        else if (command == 'D'|| command == 'd')
        {
            int newcol = playerCol + 1;
            if (newcol >= COLS)
            {
                printf("You cannot leave the map!\n");
            }
            else if (dungeon[currentFloor][playerRow][newcol] == EXIT)
            {
                if (hasKey == 1)
                {
                    playerCol = newcol;
                    moves[currentFloor]++;
                    revealArea(discovered[currentFloor], playerRow, playerCol);
                    Finished_Floor(currentFloor, moves, treasures);
                    if (currentFloor + 1 < FLOORS)
                    {
                        hasKey = 0;
                        currentFloor = currentFloor + 1;
                        playerRow = 0;
                        playerCol = 0;
                        revealArea(discovered[currentFloor], playerRow, playerCol);
                    }
                    else
                    {

                        printf("\n");
                        printf("You escaped the dungeon!\n");
                        Printstats(discovered,moves,treasures,currentFloor);
                        break;
                    }
                    
                }
                else
                {
                    printf("The exit is locked. Find the key first!\n");
                }
            }
            else if (dungeon[currentFloor][playerRow][newcol] == WALL)
            {
                printf("You cannot walk through walls!\n");
            }
            else
            {
                if (dungeon[currentFloor][playerRow][newcol] == TREASURE)
                {
                    treasures[currentFloor]++;
                    dungeon[currentFloor][playerRow][newcol] = EMPTY;
                    printf("You found a treasure!\n");
                    printf("+10 points\n");
                    printf("Current score: %d\n",   sumUpTo(treasures, currentFloor) * TREASURE_POINTS);                    
                }
                if (dungeon[currentFloor][playerRow][newcol] == KEY)
                {
                    hasKey = 1;
                    printf("You found the key!\n");
                    printf("The exit is now unlocked.\n");
                    dungeon[currentFloor][playerRow][newcol] = EMPTY;
                }
                playerCol = newcol;
                moves[currentFloor]++;
                revealArea(discovered[currentFloor], playerRow, playerCol);
            }
        }
        else if (command == 'I' || command == 'i')
        {
            Printstats(discovered,moves,treasures,currentFloor);
        }
        else if (command == 'R' || command == 'r')
        {
            printf("\n");
            printf("========== DUNGEON SCANNER ==========\n");
            
            int SCANRADIUS;
            while (1){
                printf("Enter scan radius (0-14):\n");
                if (scanf(" %d", &SCANRADIUS) != 1)
                {
                    printf("Input ended.\n");
                    Printstats(discovered,moves,treasures,currentFloor);
                    return 0;
                }
                if (SCANRADIUS < 0 || SCANRADIUS > MAX_RADIUS)
                {
                    printf("Invalid radius.\n");
                }
                else
                {
                    int count = 0;
                    int neardistance = 100;
                    int nearRow = 0;
                    int nearCol = 0;
                    int keyfound = 0;
                    for (int row = 0; row < ROWS; row++)
                    {
                        for (int col = 0; col < COLS; col++)
                        {
                            if (distance(playerRow, playerCol, row, col) <= SCANRADIUS)
                            {
                                if (dungeon[currentFloor][row][col] == TREASURE)
                                {
                                    count++;
                                    int d = distance(playerRow, playerCol, row, col);
                                    if (d < neardistance)
                                    {
                                        neardistance = d;
                                        nearRow = row;
                                        nearCol = col;
                                    }
                                }
                                if (dungeon[currentFloor][row][col] == KEY)
                                {
                                    keyfound = 1;
                                }
                            }
                        }
                    }
                    printf("Treasures detected: %d\n", count);
                    if (count > 0)
                    {
                        printf("Nearest treasure distance: %d\n", neardistance);
                        printf("Row offset: %+d\n", nearRow - playerRow);
                        printf("Column offset: %+d\n", nearCol - playerCol);
                    }
                    else
                    {
                        printf("No treasures in range.\n");
                    }
                    if (keyfound == 1)
                    {
                        printf("Key detected: YES\n");
                    }
                    else
                    {
                        printf("Key detected: NO\n");
                    }
                    break;
                }
            }

            
            
        }
        else if (command == 'Q' || command == 'q')
        {
            printf("You left the dungeon.\n");
            Printstats(discovered,moves,treasures,currentFloor);
            break;
        }
        else
        {
            printf("Invalid action.\n");
            continue;
        }
    }
    /* TODO: Implement the program described in the assignment. */

    return 0;
}


void initialize(int discovered[FLOORS][ROWS][COLS],
                int dungeon[FLOORS][ROWS][COLS],
                int moves[FLOORS], int treasures[FLOORS])
{   
    (void)dungeon; /* Avoid unused parameter warning. */
    /* TODO: Initialize the arrays as specified in the assignment. */
    for (int floor = 0; floor < FLOORS; floor++)
    {
        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                discovered[floor][row][col] = 0;
            }
        }
    }
    
    for (int floor = 0; floor < FLOORS; floor++)
    {
        moves[floor] = 0;
        treasures[floor] = 0;
    }
    
}
void Printstats(int discovered[FLOORS][ROWS][COLS],int moves[FLOORS], int treasures[FLOORS], int currentFloor)
{
    double totalmoves = 0;
    double bestvalue = 0;
    int bestpercent = 0;
    int best_treasures = -1;
    int bestfloortreasure = -1;
    

    printf("\n");
    printf("========== EXPLORER STATISTICS ==========\n");
    printf("Floor Moves Treasures Explored\n");
    for (int floor = 0; floor <= currentFloor; floor++)
    {
        totalmoves = sumUpTo(moves, currentFloor);
        int cells = countdiscovered(discovered[floor]);
        double percent = 100.0 * cells / (ROWS * COLS);
        if (treasures[floor] > best_treasures)
        {
            best_treasures = treasures[floor];
            bestfloortreasure = floor+1;
        }
        if (percent > bestvalue)
        {
            bestvalue = percent;
            bestpercent = floor+1;
        }
        printf("%d %d %d %.2f%%\n", floor+1, moves[floor] , treasures[floor] , percent);

    }
    printf("Total moves: %d\n", sumUpTo(moves, currentFloor));
    printf("Total treasures: %d\n", sumUpTo(treasures, currentFloor));
    printf("Total score: %d\n",sumUpTo(treasures, currentFloor) * TREASURE_POINTS);
    printf("Most explored floor: %d\n", bestpercent);
    printf("Floor with most treasures: %d\n", bestfloortreasure);
    printf("Average moves per visited floor: %.2f\n", totalmoves / (currentFloor + 1));
}
char getTileSymbol(int tile)
{
    /* TODO: Return the tile symbol specified in the assignment. */

    
    switch (tile)
    {
        case EMPTY:
            return '.';
        case WALL:
            return '#';
        case KEY:
            return 'K';
        case TREASURE:
            return 'T';
        case EXIT:
            return 'X';
        default:
            return '?'; /* Placeholder. */    
        }
    
}

int absolutevalue(int a)
{
    if (a < 0)
    {
        a = a * -1;
    }
    return a;
}
int distance(int row1, int col1, int row2, int col2)
{
    int rowDiff = absolutevalue(row1 - row2);
    int colDiff = absolutevalue(col1 - col2);
    return rowDiff + colDiff;
}
int countdiscovered(int discovered[ROWS][COLS])
{
    int count = 0;
    for (int row = 0; row <ROWS; row++)
    {
        for (int col = 0; col <COLS; col++)
        {
            if (discovered[row][col] != 0)
            {
                count++;
            }
        }
    }
    return count;
}
void revealArea(int discoveredFloor[ROWS][COLS],
                int playerRow, int playerCol)
{
    /* TODO: Update discovery as specified in the assignment. */
    const int radius = 1;
    for (int row = playerRow - radius; row <= playerRow + radius; row++)
    {
        for (int col = playerCol - radius; col <= playerCol + radius; col++)
        {
            if (row >= 0 && row < ROWS && col >= 0 && col < COLS)
            {
                discoveredFloor[row][col] = 1;
            }
        }
    }   
}
void Finished_Floor(int currentFloor, int moves[FLOORS], int treasures[FLOORS])
{
    printf("\n");
    printf("========== FLOOR COMPLETE ==========\n");
    printf("Floor: %d\n", currentFloor + 1);
    printf("Moves: %d\n", moves[currentFloor]);
    printf("Treasures collected: %d\n", treasures[currentFloor]);
    printf("Score earned: %d\n", treasures[currentFloor] * TREASURE_POINTS);
    if (currentFloor + 1 < FLOORS)
    {
        printf("Entering floor %d...\n", currentFloor + 2);
    }
}
int sumUpTo(int array[FLOORS], int lastFloor)
{
    int sum = 0;
    for (int floor = 0; floor <= lastFloor; floor++)
    {
        sum += array[floor];
    }
    return sum;
}
