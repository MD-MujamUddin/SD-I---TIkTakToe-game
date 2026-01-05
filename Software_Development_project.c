#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

char arr[10];
char lastWinner[50]; // To store the most recent winner's name
void showBoard();
int checkForWin();
void saveWinnerData(char* playerName);
void showHistory();

// Driver Function
int main()
{
    system("color 06");
    for(int i = 0; i < 10; i++)   // This loop will update the char array every time we start or restart the game.
    {
        arr[i] = '0' + i;
    }
    int player = 1;
    int choice, i;
    char mark; // X or O
    char player1[50], player2[50];
    system("cls");
    printf("\tTIC TAC TOE\n");
    printf("* * * * * * * * * * * * * *\n\n");
    printf("Enter name for Player 1: ");
    scanf("%s", player1);
    printf("Enter name for Player 2: ");
    scanf("%s", player2);

    do
    {
        showBoard();
        player = (player % 2) ? 1 : 2;
        printf("Player %d turn (%s): ", player, (player == 1) ? player1 : player2);
        scanf("%d", &choice);
        mark = (player == 1) ? 'X' : 'O';

        if (choice == 1 && arr[1] == '1')
            arr[1] = mark;
        else if (choice == 2 && arr[2] == '2')
            arr[2] = mark;
        else if (choice == 3 && arr[3] == '3')
            arr[3] = mark;
        else if (choice == 4 && arr[4] == '4')
            arr[4] = mark;
        else if (choice == 5 && arr[5] == '5')
            arr[5] = mark;
        else if (choice == 6 && arr[6] == '6')
            arr[6] = mark;
        else if (choice == 7 && arr[7] == '7')
            arr[7] = mark;
        else if (choice == 8 && arr[8] == '8')
            arr[8] = mark;
        else if (choice == 9 && arr[9] == '9')
            arr[9] = mark;
        else
        {
            printf("Invalid value\n");
            player--;
            getch();
        }

        i = checkForWin(); // -1: ongoing, 0: draw, 1: win
        player++;
    } while (i == -1);

    showBoard();

    // Display the result
    if (i == 1)
    {
        player--;
        printf("Player %d (%s) Won!\n", player, (player == 1) ? player1 : player2);
        strcpy(lastWinner, (player == 1) ? player1 : player2);  // Save the last winner
        saveWinnerData(lastWinner);
    }
    else
    {
        printf("Game Draw\n");
        strcpy(lastWinner, "No winner (draw)");
    }

    // Show updated history after each game
    printf("\nUpdated History of Winners:\n");
    printf("* * * * * * * * * * * * * *\n");
    showHistory();

    // Replay option
    printf("\nDo you want to play again? (y/n): ");
    char ch;
    scanf(" %c", &ch);
    if (ch == 'y' || ch == 'Y')
    {
        main(); // Restart the game
    }
    else
    {
        return 0;
    }

    getch();
}

// Function to print the Tic Tac Toe board
void showBoard()
{
    system("cls");
    printf("\tTIC TAC TOE\n");
    printf("* * * * * * * * * * * * * *\n\n");
    printf("       |       |      \n");
    printf("   %c   |   %c   |   %c   \n", arr[1], arr[2], arr[3]);
    printf("-------|-------|-------\n");
    printf("   %c   |   %c   |   %c   \n", arr[4], arr[5], arr[6]);
    printf("-------|-------|-------\n");
    printf("   %c   |   %c   |   %c   \n", arr[7], arr[8], arr[9]);
    printf("       |       |      \n");
}

// Function to check if a player has won or not
int checkForWin()
{
    // Win Cases (Rows, Columns, Diagonals)
    if (arr[1] == arr[2] && arr[2] == arr[3])
        return 1;
    else if (arr[4] == arr[5] && arr[5] == arr[6])
        return 1;
    else if (arr[7] == arr[8] && arr[8] == arr[9])
        return 1;
    else if (arr[1] == arr[4] && arr[4] == arr[7])
        return 1;
    else if (arr[2] == arr[5] && arr[5] == arr[8])
        return 1;
    else if (arr[3] == arr[6] && arr[6] == arr[9])
        return 1;
    else if (arr[1] == arr[5] && arr[5] == arr[9])
        return 1;
    else if (arr[3] == arr[5] && arr[5] == arr[7])
        return 1;
    else if (arr[1] != '1' && arr[2] != '2' && arr[3] != '3' && arr[4] != '4' && arr[5] != '5' && arr[6] != '6' && arr[7] != '7' && arr[8] != '8' && arr[9] != '9')
        return 0;
    else
        return -1;
}

// Function to save the winning player's data
void saveWinnerData(char* playerName)
{
    FILE *file;
    char name[50];
    int wins;
    int found = 0;

    file = fopen("wins.txt", "r+");
    if (file == NULL)
    {
        file = fopen("wins.txt", "w");
    }

    FILE *tempFile = fopen("temp.txt", "w");

    while (fscanf(file, "%s %d", name, &wins) != EOF)
    {
        if (strcmp(name, playerName) == 0)
        {
            wins++;
            found = 1;
        }
        fprintf(tempFile, "%s %d\n", name, wins);
    }

    if (!found)
    {
        fprintf(tempFile, "%s 1\n", playerName);
    }

    fclose(file);
    fclose(tempFile);

    remove("wins.txt");
    rename("temp.txt", "wins.txt");
}

// Function to show the history of winners, including the most recent one
void showHistory()
{
    FILE *file;
    char name[50];
    int wins;

    file = fopen("wins.txt", "r");
    if (file == NULL)
    {
        printf("No history available.\n");
        return;
    }
    system("cls");
    printf("\nWinner of this macth: %s\n", lastWinner);

    printf("\nHistory of Winners:\n");
    printf("______________________\n\n");
    while (fscanf(file, "%s %d", name, &wins) != EOF)
    {
        printf("%s: %d wins\n", name, wins);
    }
    printf("______________________\n\n");
    fclose(file);
}
